#pragma once
#include "model/Inventario.hpp"
#include <optional>
namespace food {
class DonacionController {
    Inventario& modelo_;
public:
    explicit DonacionController(Inventario& modelo): modelo_(modelo) {}
    int registrarDonante(const std::string& nombre);
    int registrarBeneficiario(const std::string& nombre,int capacidad);
    int registrarDonacion(int donante,const std::string& producto,int kg,const std::string& fecha,bool aprobado);
    int registrarSolicitud(int beneficiario,const std::string& producto,int kg);
};
class DistribucionController {
    Inventario& modelo_;
    std::optional<Propuesta> propuesta_;
public:
    explicit DistribucionController(Inventario& modelo): modelo_(modelo) {}
    const std::vector<Asignacion>& generar();
    void confirmar();
    void invalidar() { propuesta_.reset(); }
};
}
