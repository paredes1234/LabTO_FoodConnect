#include "controller/Controladores.hpp"
#include <stdexcept>
namespace food {
int DonacionController::registrarDonante(const std::string& n) { return modelo_.registrarDonante(n); }
int DonacionController::registrarBeneficiario(const std::string& n,int c) { return modelo_.registrarBeneficiario(n,c); }
int DonacionController::registrarDonacion(int d,const std::string& p,int k,const std::string& f,bool a) { return modelo_.registrarDonacion(d,p,k,f,a); }
int DonacionController::registrarSolicitud(int b,const std::string& p,int k) { return modelo_.registrarSolicitud(b,p,k); }
const std::vector<Asignacion>& DistribucionController::generar() { propuesta_=modelo_.proponerFIFO(); return propuesta_->filas; }
void DistribucionController::confirmar() {
    if(!propuesta_) throw std::invalid_argument("Genere una propuesta primero.");
    modelo_.confirmar(*propuesta_); propuesta_.reset();
}
}
