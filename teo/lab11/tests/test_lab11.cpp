#include "model/Experimento.hpp"
#include "patterns/Patrones.hpp"
#include "controller/Controladores.hpp"
#include <iostream>
#include <chrono>
#include <cmath>
#include <functional>
using namespace food;
void check(bool b,const char* msg){if(!b)throw std::runtime_error(msg);}
void reject(const std::function<void()>& f){try{f();}catch(const std::invalid_argument&){return;}throw std::runtime_error("No rechazo");}
int main(int argc,char** argv){try{
    std::string c=argc>1?argv[1]:"";
    Inventario i("2026-12-06",100); auto d=i.registrarDonante("D",0,0);auto a=i.registrarBeneficiario("A",40,2,0,2);auto b=i.registrarBeneficiario("B",60,8,0,1);auto z=i.registrarBeneficiario("C",60,3,0,2);
    if(c=="patrones"){
        auto p=CreadorPerecedero{}.crear(),n=CreadorNoPerecedero{}.crear();check(!p->aptitud(true,false)&&n->aptitud(true,false)&&!n->aptitud(false,true),"Factory Method");
        i.registrarDonacion(d,"arroz",100,"2026-12-09",true);i.registrarSolicitud(a,"arroz",40); DistribucionFacade f(i);auto r=f.generar(Metodo::FIFO);check(r.filas==AsignacionFIFO{}.asignar(i).filas,"Strategy/Facade");f.confirmar(r);check(i.historial().size()==1,"Facade confirmar");
    }else if(c=="fefo"){
        i.registrarDonacion(d,"arroz",100,"2026-12-10",true);i.registrarDonacion(d,"arroz",100,"2026-12-06",true);i.registrarSolicitud(a,"arroz",40); check(i.proponerFIFO().filas.front().donacionId==1,"FIFO");check(i.proponer(Metodo::Multicriterio).filas.front().donacionId==2,"FEFO");
    }else if(c=="multicriterio"){
        i.registrarDonacion(d,"arroz",100,"2026-12-09",true);i.registrarSolicitud(a,"arroz",40);i.registrarSolicitud(b,"arroz",60);i.registrarSolicitud(z,"arroz",60);auto f=i.proponerFIFO(),m=i.proponer(Metodo::Multicriterio);check(f.filas.size()==2&&f.filas[1].beneficiarioId==b,"FIFO demo");check(m.filas.size()==2&&m.filas[0].beneficiarioId==a&&m.filas[1].beneficiarioId==z,"Multicriterio demo");i.confirmar(m);check(medir(i).cobertura==62.5&&i.capacidadRestante()==0,"Cobertura");
    }else if(c=="dias"){
        i.registrarDonacion(d,"arroz",100,"2026-12-08",true);i.registrarSolicitud(a,"arroz",100);i.confirmar(i.proponerFIFO());check(i.proponerFIFO().filas.empty(),"Capacidad diaria");i.avanzarDia();check(i.fecha()=="2026-12-07"&&i.proponerFIFO().filas.front().cantidadKg==40,"Reinicio capacidad");i.avanzarDia();i.avanzarDia();check(i.proponerFIFO().filas.empty(),"Vencimiento");
    }else if(c=="validaciones"){
        reject([&]{i.registrarBeneficiario("X",1,0,0,3);});i.registrarDonacion(d,"leche",50,"2026-12-07",true,TipoAlimento::Perecedero,false);i.registrarSolicitud(a,"leche",40);check(i.proponerFIFO().filas.empty()&&i.proponer(Metodo::Multicriterio).filas.empty(),"Conservación");i.registrarDonacion(d,"leche",40,"2026-12-07",true,TipoAlimento::Perecedero,true);auto p=i.proponer(Metodo::Multicriterio);i.avanzarDia();reject([&]{i.confirmar(p);});p=i.proponer(Metodo::Multicriterio);p.filas[0].cantidadKg=41;reject([&]{i.confirmar(p);});
    }else if(c=="experimento"){
        auto r=experimentar(1),s=experimentar(4);check(r.size()==60&&s.size()==60,"30 pares");for(size_t k=0;k<r.size();++k){auto m=r[k].indicadores,n=s[k].indicadores;check(m.donados==m.entregados+m.vencidos+m.pendientes,"Balance");check(m.entregados<=m.solicitados&&m.entregados<=700,"Límites");check(m.entregados==n.entregados&&m.vencidos==n.vencidos&&m.jain==n.jain&&m.distancia==n.distancia,"Equivalencia");if(k%2==0)check(m.donados==r[k+1].indicadores.donados&&m.solicitados==r[k+1].indicadores.solicitados,"Entradas iguales");}
    }else if(c=="rendimiento"){
        Inventario grande("2026-12-06",100000);auto d2=grande.registrarDonante("D");for(int j=0;j<50;++j){auto b2=grande.registrarBeneficiario("B",200,j,0,j%3);grande.registrarSolicitud(b2,"arroz",200);}for(int j=0;j<100;++j)grande.registrarDonacion(d2,"arroz",100,"2026-12-10",true);auto t=std::chrono::steady_clock::now();auto p=grande.proponer(Metodo::Multicriterio);double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();check(!p.filas.empty(),"Escenario grande");std::cout<<"100 donaciones / 50 beneficiarios: "<<ms<<" ms (meta 2000 ms)\n";check(ms<2000,"Meta rendimiento");
    }else throw std::runtime_error("Caso desconocido");std::cout<<c<<" OK\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
