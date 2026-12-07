#include "controller/Controladores.hpp"
#include <iostream>
#include <stdexcept>
#include <functional>
using namespace food;
void check(bool ok,const char* msg){ if(!ok) throw std::runtime_error(msg); }
void rejects(const std::function<void()>& f){ try{f();}catch(const std::invalid_argument&){return;} throw std::runtime_error("Se esperaba rechazo"); }
int main(){
 try{
    Inventario m("2026-12-06",100); DonacionController c(m); DistribucionController dc(m);
    auto d=c.registrarDonante("Mercado A"); auto a=c.registrarBeneficiario("Comedor A",20); auto b=c.registrarBeneficiario("Comedor B",80);
    check(d==1 && a==1 && b==2,"IDs"); rejects([&]{c.registrarDonante("  ");}); rejects([&]{c.registrarBeneficiario("X",0);});
    std::cout<<"CP01 OK: organizaciones y validaciones\n";
    c.registrarDonacion(d,"Arroz",50,"2026-12-08",true); rejects([&]{c.registrarDonacion(d,"arroz",-10,"2026-12-08",true);}); rejects([&]{c.registrarDonacion(d,"arroz",5,"2026-02-30",true);}); rejects([&]{c.registrarDonacion(99,"arroz",5,"2026-12-08",true);});
    std::cout<<"CP02 OK: registro y rechazo de entradas inválidas\n";
    c.registrarSolicitud(a,"ARROZ",40); c.registrarSolicitud(b,"arroz",40); rejects([&]{c.registrarSolicitud(99,"arroz",10);});
    check(m.solicitudes().at(0).pendienteKg==40,"Solicitud"); std::cout<<"CP03 OK: solicitudes\n";
    check(m.donaciones().at(0).disponibleKg==50 && m.donaciones().at(0).vencimiento=="2026-12-08","Inventario"); std::cout<<"CP04 OK: inventario\n";
    c.registrarDonacion(d,"arroz",90,"2026-12-05",true); c.registrarDonacion(d,"arroz",90,"2026-12-08",false); c.registrarDonacion(d,"leche",90,"2026-12-08",true);
    auto p=m.proponerFIFO(); check(p.filas.size()==2 && p.filas[0].donacionId==1 && p.filas[1].donacionId==1,"Excluir no elegibles"); std::cout<<"CP05 OK: vencidos, no aprobados e incompatibles excluidos\n";
    check(p.filas[0].cantidadKg==20 && p.filas[1].cantidadKg==30,"Capacidad FIFO"); check(m.donaciones().at(0).disponibleKg==50,"Previsualización no modifica"); std::cout<<"CP06 OK: límites y vista previa\n";
    auto alterada=p; alterada.filas[0].cantidadKg=21; rejects([&]{m.confirmar(alterada);});
    dc.generar(); dc.confirmar(); check(m.donaciones().at(0).disponibleKg==0 && m.solicitudes().at(0).pendienteKg==20 && m.solicitudes().at(1).pendienteKg==10,"Actualización"); rejects([&]{dc.confirmar();}); rejects([&]{m.confirmar(p);});
    std::cout<<"CP07 OK: confirmación única y actualización\n";
    c.registrarDonacion(d,"arroz",100,"2026-12-08",true); auto antigua=m.proponerFIFO(); c.registrarSolicitud(b,"arroz",100); rejects([&]{m.confirmar(antigua);}); auto nueva=m.proponerFIFO(); check(nueva.filas.size()==2 && nueva.filas[0].beneficiarioId==b && nueva.filas[0].cantidadKg+nueva.filas[1].cantidadKg==50,"Capacidad acumulada"); m.confirmar(nueva); check(m.capacidadRestante()==0 && m.proponerFIFO().filas.empty(),"Límite diario");
    std::cout<<"Extra OK: propuestas desactualizadas y capacidad diaria\n";
    return 0;
 }catch(const std::exception& e){std::cerr<<"FALLO: "<<e.what()<<'\n';return 1;}
}
