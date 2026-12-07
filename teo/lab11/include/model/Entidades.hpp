#pragma once
#include <algorithm>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace foodconnect {

struct Donante {
    int id;
    std::string nombre;
    std::string ubicacion;
};

struct Beneficiario {
    int id;
    std::string nombre;
    double capacidadDiaria; // kg
    double distanciaKm;     // km estimados
    int prioridad;          // 0=Baja, 1=Media, 2=Alta
};

struct Solicitud {
    int id;
    int beneficiarioId;
    std::string producto;
    double cantidadSolicitada;
    double cantidadPendiente;

    void reducir(double q) {
        if (q < 0.0 || q > cantidadPendiente + 1e-9)
            throw std::invalid_argument("Cantidad invalida al reducir solicitud");
        cantidadPendiente = std::max(0.0, cantidadPendiente - q);
    }
};

// Jerarquía polimórfica de Donación (POO Avanzada)
class Donacion {
protected:
    int id_;
    int donanteId_;
    std::string producto_;
    double cantidadInicial_;
    double cantidadDisponible_;
    int diasParaVencer_; // <= 0 significa vencido
    bool aprobado_;

public:
    Donacion(int id, int donanteId, std::string producto, double cantidad, int diasVenc, bool aprobado)
        : id_(id), donanteId_(donanteId), producto_(std::move(producto)),
          cantidadInicial_(cantidad), cantidadDisponible_(cantidad),
          diasParaVencer_(diasVenc), aprobado_(aprobado) {
        if (cantidad <= 0.0) throw std::invalid_argument("La cantidad debe ser positiva");
    }

    virtual ~Donacion() = default;
    virtual std::string tipo() const = 0;
    virtual double calcularUrgencia() const = 0;
    virtual std::unique_ptr<Donacion> clonar() const = 0;

    bool esApta() const { return aprobado_ && diasParaVencer_ > 0 && cantidadDisponible_ > 1e-9; }
    bool estaVencida() const { return diasParaVencer_ <= 0; }

    void descontar(double q) {
        if (q < 0.0 || q > cantidadDisponible_ + 1e-9)
            throw std::invalid_argument("Descuento excede disponibilidad");
        cantidadDisponible_ = std::max(0.0, cantidadDisponible_ - q);
    }

    void avanzarDia() { diasParaVencer_--; }

    // Sobrecarga natural de operador para ordenamiento FEFO
    bool operator<(const Donacion& otra) const {
        if (diasParaVencer_ != otra.diasParaVencer_)
            return diasParaVencer_ < otra.diasParaVencer_;
        return id_ < otra.id_;
    }

    int id() const { return id_; }
    int donanteId() const { return donanteId_; }
    const std::string& producto() const { return producto_; }
    double cantidadInicial() const { return cantidadInicial_; }
    double cantidadDisponible() const { return cantidadDisponible_; }
    int diasParaVencer() const { return diasParaVencer_; }
    bool aprobado() const { return aprobado_; }
};

class DonacionPerecedera : public Donacion {
public:
    using Donacion::Donacion;
    std::string tipo() const override { return "Perecedero"; }
    double calcularUrgencia() const override {
        return (diasParaVencer_ <= 0) ? 0.0 : 1.0 / static_cast<double>(diasParaVencer_);
    }
    std::unique_ptr<Donacion> clonar() const override {
        return std::make_unique<DonacionPerecedera>(*this);
    }
};

class DonacionNoPerecedera : public Donacion {
public:
    using Donacion::Donacion;
    std::string tipo() const override { return "NoPerecedero"; }
    double calcularUrgencia() const override {
        return (diasParaVencer_ <= 0) ? 0.0 : 0.2 / static_cast<double>(diasParaVencer_);
    }
    std::unique_ptr<Donacion> clonar() const override {
        return std::make_unique<DonacionNoPerecedera>(*this);
    }
};

struct Asignacion {
    int id;
    int donacionId;
    int solicitudId;
    int beneficiarioId;
    std::string producto;
    double cantidad;
    double distanciaKm;
    bool confirmada = false;
};

// Template genérico (POO Avanzada)
template <typename T>
class Repositorio {
    std::vector<T> elementos_;
public:
    void agregar(const T& item) {
        auto it = std::find_if(elementos_.begin(), elementos_.end(),
                               [&](const T& e) { return e.id == item.id; });
        if (it != elementos_.end()) throw std::invalid_argument("ID duplicado en repositorio");
        elementos_.push_back(item);
    }
    T* buscarPorId(int id) {
        auto it = std::find_if(elementos_.begin(), elementos_.end(),
                               [id](const T& e) { return e.id == id; });
        return (it != elementos_.end()) ? &(*it) : nullptr;
    }
    const T* buscarPorId(int id) const {
        auto it = std::find_if(elementos_.begin(), elementos_.end(),
                               [id](const T& e) { return e.id == id; });
        return (it != elementos_.end()) ? &(*it) : nullptr;
    }
    std::vector<T>& todos() { return elementos_; }
    const std::vector<T>& todos() const { return elementos_; }
    void limpiar() { elementos_.clear(); }
};

} // namespace foodconnect