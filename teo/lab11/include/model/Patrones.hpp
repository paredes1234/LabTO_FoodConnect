#pragma once
#include "Entidades.hpp"
#include <cmath>
#include <map>
#include <numeric>

namespace foodconnect {

// ==========================================
// PATRÓN 1 (CREACIONAL): FACTORY METHOD
// ==========================================
class CreadorDonacion {
public:
    virtual ~CreadorDonacion() = default;
    virtual std::unique_ptr<Donacion> crear(
        int id, int donanteId, const std::string& producto,
        double cantidad, int diasVenc, bool aprobado) const = 0;
};

class CreadorPerecedero : public CreadorDonacion {
public:
    std::unique_ptr<Donacion> crear(
        int id, int donanteId, const std::string& producto,
        double cantidad, int diasVenc, bool aprobado) const override {
        return std::make_unique<DonacionPerecedera>(id, donanteId, producto, cantidad, diasVenc, aprobado);
    }
};

class CreadorNoPerecedero : public CreadorDonacion {
public:
    std::unique_ptr<Donacion> crear(
        int id, int donanteId, const std::string& producto,
        double cantidad, int diasVenc, bool aprobado) const override {
        return std::make_unique<DonacionNoPerecedera>(id, donanteId, producto, cantidad, diasVenc, aprobado);
    }
};

// ==========================================
// PATRÓN 2 (COMPORTAMIENTO): STRATEGY
// ==========================================
class EstrategiaAsignacion {
public:
    virtual ~EstrategiaAsignacion() = default;
    virtual std::string nombre() const = 0;
    virtual std::vector<Asignacion> asignar(
        const std::vector<std::unique_ptr<Donacion>>& donaciones,
        const std::vector<Solicitud>& solicitudes,
        const Repositorio<Beneficiario>& beneficiarios,
        double capacidadDiariaGlobal) const = 0;
};

class AsignacionFIFO : public EstrategiaAsignacion {
public:
    std::string nombre() const override { return "FIFO"; }

    std::vector<Asignacion> asignar(
        const std::vector<std::unique_ptr<Donacion>>& donaciones,
        const std::vector<Solicitud>& solicitudes,
        const Repositorio<Beneficiario>& beneficiarios,
        double capacidadDiariaGlobal) const override {

        std::vector<Asignacion> propuestas;
        std::map<int, double> dispLote, pendSol, capBenef;
        for (const auto& d : donaciones) if (d->esApta()) dispLote[d->id()] = d->cantidadDisponible();
        for (const auto& s : solicitudes) if (s.cantidadPendiente > 1e-9) pendSol[s.id] = s.cantidadPendiente;
        for (const auto& b : beneficiarios.todos()) capBenef[b.id] = b.capacidadDiaria;

        double capRestante = capacidadDiariaGlobal;
        int nextId = 1;

        for (const auto& d : donaciones) {
            if (!d->esApta() || capRestante <= 1e-9) continue;
            for (const auto& s : solicitudes) {
                if (capRestante <= 1e-9 || dispLote[d->id()] <= 1e-9) break;
                if (s.producto != d->producto() || pendSol[s.id] <= 1e-9) continue;
                const auto* b = beneficiarios.buscarPorId(s.beneficiarioId);
                if (!b || capBenef[b->id] <= 1e-9) continue;

                double q = std::min({dispLote[d->id()], pendSol[s.id], capBenef[b->id], capRestante});
                if (q > 1e-9) {
                    propuestas.push_back({nextId++, d->id(), s.id, b->id, d->producto(), q, b->distanciaKm, false});
                    dispLote[d->id()] -= q;
                    pendSol[s.id] -= q;
                    capBenef[b->id] -= q;
                    capRestante -= q;
                }
            }
        }
        return propuestas;
    }
};

class AsignacionMulticriterio : public EstrategiaAsignacion {
public:
    std::string nombre() const override { return "Multicriterio (FEFO)"; }

    std::vector<Asignacion> asignar(
        const std::vector<std::unique_ptr<Donacion>>& donaciones,
        const std::vector<Solicitud>& solicitudes,
        const Repositorio<Beneficiario>& beneficiarios,
        double capacidadDiariaGlobal) const override {

        std::vector<const Donacion*> lotes;
        for (const auto& d : donaciones) if (d->esApta()) lotes.push_back(d.get());

        // Lambda + operator< para ordenamiento FEFO
        std::sort(lotes.begin(), lotes.end(),
                  [](const Donacion* a, const Donacion* b) { return *a < *b; });

        std::vector<Asignacion> propuestas;
        std::map<int, double> dispLote, pendSol, capBenef;
        for (const auto* d : lotes) dispLote[d->id()] = d->cantidadDisponible();
        for (const auto& s : solicitudes) if (s.cantidadPendiente > 1e-9) pendSol[s.id] = s.cantidadPendiente;
        for (const auto& b : beneficiarios.todos()) capBenef[b.id] = b.capacidadDiaria;

        double capRestante = capacidadDiariaGlobal;
        int nextId = 1;

        for (const auto* d : lotes) {
            while (dispLote[d->id()] > 1e-9 && capRestante > 1e-9) {
                std::vector<const Solicitud*> elegibles;
                double distMax = 0.0;
                for (const auto& s : solicitudes) {
                    if (s.producto != d->producto() || pendSol[s.id] <= 1e-9) continue;
                    const auto* b = beneficiarios.buscarPorId(s.beneficiarioId);
                    if (!b || capBenef[b->id] <= 1e-9) continue;
                    elegibles.push_back(&s);
                    distMax = std::max(distMax, b->distanciaKm);
                }
                if (elegibles.empty()) break;

                auto puntuacion = [&](const Solicitud* s) {
                    const auto* b = beneficiarios.buscarPorId(s->beneficiarioId);
                    double N = pendSol[s->id] / std::max(1e-9, s->cantidadSolicitada);
                    double D = (distMax <= 1e-9) ? 1.0 : (1.0 - b->distanciaKm / distMax);
                    double V = static_cast<double>(b->prioridad) / 2.0; // 0, 0.5, 1.0
                    return 0.50 * N + 0.30 * D + 0.20 * V;
                };

                // Lambda para ordenar elegibles por P = 0.50N + 0.30D + 0.20V
                std::sort(elegibles.begin(), elegibles.end(), [&](const Solicitud* a, const Solicitud* b) {
                    double pa = puntuacion(a), pb = puntuacion(b);
                    if (std::abs(pa - pb) > 1e-9) return pa > pb;
                    return a->id < b->id;
                });

                const Solicitud* mejor = elegibles.front();
                const auto* b = beneficiarios.buscarPorId(mejor->beneficiarioId);
                double q = std::min({dispLote[d->id()], pendSol[mejor->id], capBenef[b->id], capRestante});
                if (q <= 1e-9) break;

                propuestas.push_back({nextId++, d->id(), mejor->id, b->id, d->producto(), q, b->distanciaKm, false});
                dispLote[d->id()] -= q;
                pendSol[mejor->id] -= q;
                capBenef[b->id] -= q;
                capRestante -= q;
            }
        }
        return propuestas;
    }
};

struct Indicadores {
    double aprovechamiento = 0.0; // %
    double desperdicio = 0.0;     // %
    double cobertura = 0.0;       // %
    double distanciaTotal = 0.0;  // km
    double equidadJain = 0.0;     // 0-1
    double tiempoMs = 0.0;        // ms
};

// ==========================================
// Mejora 1 (cohesion): calculo de indicadores fuera de la fachada
// ==========================================
class CalculadorIndicadores {
public:
    static Indicadores calcular(const std::vector<std::unique_ptr<Donacion>>& donaciones,
                                const std::vector<Solicitud>& solicitudes,
                                const std::vector<Asignacion>& historial) {
        Indicadores ind;
        double kgDonadosAptos = 0.0, kgVencidos = 0.0, kgEntregados = 0.0, kgSolicitados = 0.0;
        for (const auto& d : donaciones) {
            if (d->aprobado()) {
                kgDonadosAptos += d->cantidadInicial();
                if (d->estaVencida()) kgVencidos += d->cantidadDisponible();
            }
        }
        for (const auto& a : historial) {
            kgEntregados += a.cantidad;
            ind.distanciaTotal += a.distanciaKm;
        }
        std::map<int, double> solPorBenef, entPorBenef;
        for (const auto& s : solicitudes) {
            kgSolicitados += s.cantidadSolicitada;
            solPorBenef[s.beneficiarioId] += s.cantidadSolicitada;
            entPorBenef[s.beneficiarioId] += (s.cantidadSolicitada - s.cantidadPendiente);
        }
        if (kgDonadosAptos > 1e-9) {
            ind.aprovechamiento = 100.0 * kgEntregados / kgDonadosAptos;
            ind.desperdicio = 100.0 * kgVencidos / kgDonadosAptos;
        }
        if (kgSolicitados > 1e-9) ind.cobertura = 100.0 * kgEntregados / kgSolicitados;

        double sumX = 0.0, sumX2 = 0.0;
        int n = 0;
        for (const auto& [bid, sol] : solPorBenef) {
            if (sol > 1e-9) {
                double xi = entPorBenef[bid] / sol;
                sumX += xi;
                sumX2 += xi * xi;
                n++;
            }
        }
        if (n > 0 && sumX2 > 1e-9) ind.equidadJain = (sumX * sumX) / (n * sumX2);
        return ind;
    }
};

// ==========================================
// PATRÓN 3 (ESTRUCTURAL): FACADE
// ==========================================
class DistribucionFacade {
    Repositorio<Donante> donantes_;
    Repositorio<Beneficiario> beneficiarios_;
    Repositorio<Solicitud> solicitudes_;
    std::vector<std::unique_ptr<Donacion>> donaciones_;
    std::vector<Asignacion> propuestaActual_;
    std::vector<Asignacion> historialConfirmado_;
    std::unique_ptr<EstrategiaAsignacion> estrategia_;
    double capacidadDiaria_ = 100.0;
    double capacidadRestante_ = 100.0;

public:
    DistribucionFacade() : estrategia_(std::make_unique<AsignacionFIFO>()) {}

    void setEstrategia(std::unique_ptr<EstrategiaAsignacion> est) { estrategia_ = std::move(est); }
    std::string nombreEstrategia() const { return estrategia_ ? estrategia_->nombre() : "Ninguna"; }
    void setCapacidadDiaria(double cap) { capacidadDiaria_ = cap; capacidadRestante_ = cap; }
    double capacidadRestante() const { return capacidadRestante_; }

    void registrarDonante(const Donante& d) { donantes_.agregar(d); }
    void registrarBeneficiario(const Beneficiario& b) {
        if (b.capacidadDiaria <= 0.0) throw std::invalid_argument("Capacidad debe ser positiva");
        beneficiarios_.agregar(b);
    }
    void registrarDonacion(const CreadorDonacion& creador, int id, int donanteId,
                           const std::string& prod, double cant, int diasVenc, bool aprobado) {
        if (!donantes_.buscarPorId(donanteId)) throw std::invalid_argument("Donante no existe");
        for (const auto& d : donaciones_)
            if (d->id() == id) throw std::invalid_argument("ID de donacion duplicado");
        donaciones_.push_back(creador.crear(id, donanteId, prod, cant, diasVenc, aprobado));
    }
    void registrarSolicitud(const Solicitud& s) {
        if (!beneficiarios_.buscarPorId(s.beneficiarioId)) throw std::invalid_argument("Beneficiario no existe");
        if (s.cantidadSolicitada <= 0.0) throw std::invalid_argument("Cantidad solicitada debe ser positiva");
        solicitudes_.agregar(s);
    }

    const std::vector<Asignacion>& generarPropuesta() {
        propuestaActual_ = estrategia_->asignar(donaciones_, solicitudes_.todos(), beneficiarios_, capacidadRestante_);
        return propuestaActual_;
    }

    bool confirmarPropuesta() {
        if (propuestaActual_.empty()) return false;
        for (auto& asig : propuestaActual_) {
            if (asig.confirmada) return false;
            auto itD = std::find_if(donaciones_.begin(), donaciones_.end(),
                                    [&](const auto& d) { return d->id() == asig.donacionId; });
            auto* sol = solicitudes_.buscarPorId(asig.solicitudId);
            if (itD == donaciones_.end() || !sol) continue;
            (*itD)->descontar(asig.cantidad);
            sol->reducir(asig.cantidad);
            capacidadRestante_ = std::max(0.0, capacidadRestante_ - asig.cantidad);
            asig.confirmada = true;
            historialConfirmado_.push_back(asig);
        }
        propuestaActual_.clear();
        return true;
    }

    void avanzarDia() {
        for (auto& d : donaciones_) d->avanzarDia();
        capacidadRestante_ = capacidadDiaria_;
    }

    Indicadores calcularIndicadores() const {
        return CalculadorIndicadores::calcular(donaciones_, solicitudes_.todos(), historialConfirmado_);
    }

    const Repositorio<Donante>& donantes() const { return donantes_; }
    const Repositorio<Beneficiario>& beneficiarios() const { return beneficiarios_; }
    const Repositorio<Solicitud>& solicitudes() const { return solicitudes_; }
    const std::vector<std::unique_ptr<Donacion>>& donaciones() const { return donaciones_; }
    const std::vector<Asignacion>& historial() const { return historialConfirmado_; }
};

} // namespace foodconnect