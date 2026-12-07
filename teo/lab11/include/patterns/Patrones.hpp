#pragma once
#include "model/Inventario.hpp"
#include <memory>
namespace food {
// Factory Method: cada creador concreto decide qué producto polimórfico construir.
class Alimento { public: virtual ~Alimento()=default; virtual bool aptitud(bool aprobado,bool conservacion) const=0; };
class AlimentoPerecedero final: public Alimento { public: bool aptitud(bool a,bool c) const override {return a&&c;} };
class AlimentoNoPerecedero final: public Alimento { public: bool aptitud(bool a,bool) const override {return a;} };
class CreadorAlimento { public: virtual ~CreadorAlimento()=default; virtual std::unique_ptr<Alimento> crear() const=0; };
class CreadorPerecedero final: public CreadorAlimento { public: std::unique_ptr<Alimento> crear() const override; };
class CreadorNoPerecedero final: public CreadorAlimento { public: std::unique_ptr<Alimento> crear() const override; };
std::unique_ptr<Alimento> crearAlimento(TipoAlimento tipo);
// Strategy: dos políticas con la misma interfaz y restricciones comunes.
class EstrategiaAsignacion { public: virtual ~EstrategiaAsignacion()=default; virtual Propuesta asignar(const Inventario& i) const=0; };
class AsignacionFIFO final: public EstrategiaAsignacion { public: Propuesta asignar(const Inventario&) const override; };
class AsignacionMulticriterio final: public EstrategiaAsignacion { public: Propuesta asignar(const Inventario&) const override; };
// Facade: punto de acceso al modelo desde controlador y simulación.
class DistribucionFacade {
    Inventario& modelo_;
public:
    explicit DistribucionFacade(Inventario& m):modelo_(m){}
    Propuesta generar(Metodo m) const {return modelo_.proponer(m);}
    void confirmar(const Propuesta& p) {modelo_.confirmar(p);}
    void avanzarDia(){modelo_.avanzarDia();}
};
}
