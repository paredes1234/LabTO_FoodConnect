#pragma once
#include "patterns/Patrones.hpp"
#include <optional>
#include "model/Experimento.hpp"
namespace food {
class DonacionController {
    Inventario& modelo_;
public:
    explicit DonacionController(Inventario& modelo): modelo_(modelo) {}
    int registrarDonante(const std::string& n,double x=0,double y=0){return modelo_.registrarDonante(n,x,y);}
    int registrarBeneficiario(const std::string& n,int c,double x=0,double y=0,int p=1){return modelo_.registrarBeneficiario(n,c,x,y,p);}
    int registrarDonacion(int d,const std::string& p,int k,const std::string& f,bool a,TipoAlimento t=TipoAlimento::NoPerecedero,bool c=true){return modelo_.registrarDonacion(d,p,k,f,a,t,c);}
    int registrarSolicitud(int b,const std::string& p,int k){return modelo_.registrarSolicitud(b,p,k);}
};
class DistribucionController {
    DistribucionFacade fachada_;
    std::optional<Propuesta> propuesta_;
public:
    explicit DistribucionController(Inventario& modelo): fachada_(modelo) {}
    const std::vector<Asignacion>& generar(Metodo m=Metodo::FIFO);
    void confirmar();
    void invalidar(){propuesta_.reset();}
    void avanzarDia(){fachada_.avanzarDia(); invalidar();}
};
class ExperimentoController {
public:
    std::vector<Resultado> ejecutar(unsigned hilos) const {return experimentar(hilos);}
    void exportar(const std::vector<Resultado>& r,const std::string& ruta) const {exportarCSV(r,ruta);}
};
}
