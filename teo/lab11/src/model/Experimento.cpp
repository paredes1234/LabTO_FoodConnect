#include "model/Experimento.hpp"
#include "patterns/Patrones.hpp"
#include <random>
#include <thread>
#include <atomic>
#include <mutex>
#include <exception>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <algorithm>
namespace food {
Indicadores medir(const Inventario& i){
    Indicadores m; double suma=0,cuad=0;int n=0;
    std::vector<int> demanda(i.beneficiarios().size()),atendido(demanda.size());
    for(const auto& d:i.donaciones()) if(d.vencimiento>=d.ingreso && crearAlimento(d.tipo)->aptitud(d.aprobado,d.conservacion)){m.donados+=d.inicialKg; if(d.vencimiento<i.fecha())m.vencidos+=d.disponibleKg;else m.pendientes+=d.disponibleKg;}
    for(const auto& s:i.solicitudes()){m.solicitados+=s.inicialKg;demanda.at(s.beneficiarioId-1)+=s.inicialKg;atendido.at(s.beneficiarioId-1)+=s.inicialKg-s.pendienteKg;}
    for(const auto& a:i.historial()){m.entregados+=a.cantidadKg;m.distancia+=i.distancia(porId(i.donaciones(),a.donacionId),porId(i.beneficiarios(),a.beneficiarioId));}
    for(std::size_t j=0;j<demanda.size();++j) if(demanda[j]>0){double x=static_cast<double>(atendido[j])/demanda[j];suma+=x;cuad+=x*x;++n;}
    auto ratio=[](int a,int b){return b?100.0*a/b:std::numeric_limits<double>::quiet_NaN();};
    m.aprovechamiento=ratio(m.entregados,m.donados);m.desperdicio=ratio(m.vencidos,m.donados);m.cobertura=ratio(m.entregados,m.solicitados);m.jain=cuad>0?suma*suma/(n*cuad):std::numeric_limits<double>::quiet_NaN();return m;
}
namespace {
struct Lote {int dia,donante,producto,kg,vida;};
struct Pedido {int dia,beneficiario,producto,kg;};
struct Escenario {Inventario base{"2026-12-06",100}; std::vector<Lote> lotes;std::vector<Pedido> pedidos;};
const char* productos[]={"arroz","verduras"};
const char* niveles[]={"baja","media","alta"};
Escenario generar(int id){
    Escenario e;std::mt19937 rng(20261206u+static_cast<unsigned>(id));
    // Modulo de motor mt19937: secuencia reproducible sin depender de uniform_int_distribution.
    auto r=[&](int a,int b){return a+static_cast<int>(rng()%static_cast<unsigned>(b-a+1));};
    for(int j=1;j<=5;++j){double x=r(0,10),y=r(0,10);e.base.registrarDonante("Donante "+std::to_string(j),x,y);}
    for(int j=1;j<=10;++j){int cap=r(15,35),x=r(0,10),y=r(0,10),p=r(0,2);e.base.registrarBeneficiario("Comedor "+std::to_string(j),cap,x,y,p);}
    int nivel=(id-1)/10;
    for(int dia=0;dia<7;++dia){
        for(int j=1;j<=5;++j){int p=r(0,1),kg=r(18,26),vida=p?r(0,2):r(3,8);e.lotes.push_back({dia,j,p,kg,vida});}
        for(int j=1;j<=10;++j){int p=r(0,1),kg=nivel==0?r(4,8):nivel==1?r(9,13):r(16,22);e.pedidos.push_back({dia,j,p,kg});}
    }return e;
}
Resultado ejecutar(const Escenario& e,int id,Metodo metodo){
    auto i=e.base;DistribucionFacade f(i);double ms=0;
    for(int dia=0;dia<7;++dia){
        for(const auto& l:e.lotes)if(l.dia==dia)i.registrarDonacion(l.donante,productos[l.producto],l.kg,sumarDias(i.fecha(),l.vida),true,l.producto?TipoAlimento::Perecedero:TipoAlimento::NoPerecedero,true);
        for(const auto& p:e.pedidos)if(p.dia==dia)i.registrarSolicitud(p.beneficiario,productos[p.producto],p.kg);
        auto t=std::chrono::steady_clock::now();auto propuesta=f.generar(metodo);ms+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
        if(!propuesta.filas.empty())f.confirmar(propuesta);
        if(dia<6)f.avanzarDia();
    }
    auto m=medir(i);m.tiempoMs=ms;return {id,20261206u+static_cast<unsigned>(id),niveles[(id-1)/10],metodo,m};
}
}
std::vector<Resultado> experimentar(unsigned hilos){
    if(hilos==0||hilos>30)throw std::invalid_argument("Hilos: 1 a 30.");
    std::vector<Resultado> salida(60);std::atomic<int> siguiente{1};std::exception_ptr error;std::mutex mutex;
    auto tarea=[&]{try{for(;;){int id=siguiente.fetch_add(1);if(id>30)break;auto e=generar(id);salida[(id-1)*2]=ejecutar(e,id,Metodo::FIFO);salida[(id-1)*2+1]=ejecutar(e,id,Metodo::Multicriterio);}}catch(...){std::lock_guard lock(mutex);if(!error)error=std::current_exception();}};
    if(hilos==1)tarea();else {std::vector<std::jthread> trabajadores;for(unsigned j=0;j<hilos;++j)trabajadores.emplace_back(tarea);}
    if(error)std::rethrow_exception(error);return salida;
}
void exportarCSV(const std::vector<Resultado>& r,const std::string& ruta){
    std::ofstream o(ruta);o.imbue(std::locale::classic());o<<std::setprecision(12);
    o<<"escenario,semilla,demanda,metodo,donados_kg,solicitados_kg,entregados_kg,vencidos_kg,inventario_kg,aprovechamiento_pct,desperdicio_pct,cobertura_pct,distancia_km,jain,tiempo_ms\n";
    for(const auto& x:r){auto m=x.indicadores;o<<x.escenario<<','<<x.semilla<<','<<x.demanda<<','<<(x.metodo==Metodo::FIFO?"FIFO":"Multicriterio")<<','<<m.donados<<','<<m.solicitados<<','<<m.entregados<<','<<m.vencidos<<','<<m.pendientes<<','<<m.aprovechamiento<<','<<m.desperdicio<<','<<m.cobertura<<','<<m.distancia<<','<<m.jain<<','<<m.tiempoMs<<'\n';}o.close();if(!o)throw std::runtime_error("No se pudo escribir el CSV.");
}
void exportarEntradas(const std::string& ruta){
    std::ofstream o(ruta);o.imbue(std::locale::classic());o<<"escenario,semilla,tipo,dia,id,producto,kg,vida_dias,x_km,y_km,prioridad\n";
    for(int id=1;id<=30;++id){auto e=generar(id);auto pref=[&]{o<<id<<','<<20261206u+id<<',';};for(auto& d:e.base.donantes()){pref();o<<"donante,0,"<<d.id<<",,,,"<<d.x<<','<<d.y<<",\n";}for(auto& b:e.base.beneficiarios()){pref();o<<"beneficiario,0,"<<b.id<<",,"<<b.capacidadKg<<",,"<<b.x<<','<<b.y<<','<<b.prioridad<<'\n';}for(auto& l:e.lotes){pref();o<<"lote,"<<l.dia<<','<<l.donante<<','<<productos[l.producto]<<','<<l.kg<<','<<l.vida<<",,,\n";}for(auto& p:e.pedidos){pref();o<<"solicitud,"<<p.dia<<','<<p.beneficiario<<','<<productos[p.producto]<<','<<p.kg<<",,,,\n";}}o.close();if(!o)throw std::runtime_error("No se pudo escribir las entradas.");
}
}
