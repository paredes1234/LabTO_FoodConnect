#include "controller/Controladores.hpp"
namespace food {
const std::vector<Asignacion>& DistribucionController::generar(Metodo m){propuesta_=fachada_.generar(m);return propuesta_->filas;}
void DistribucionController::confirmar(){if(!propuesta_) throw std::invalid_argument("Genere una propuesta primero."); fachada_.confirmar(*propuesta_); propuesta_.reset();}
}
