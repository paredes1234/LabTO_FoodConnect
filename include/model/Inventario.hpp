#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace food {
struct Donante { int id; std::string nombre; };
struct Beneficiario { int id; std::string nombre; int capacidadKg; };
struct Donacion { int id, donanteId; std::string producto; int disponibleKg; std::string vencimiento; bool aprobado; };
struct Solicitud { int id, beneficiarioId; std::string producto; int pendienteKg; };
struct Asignacion { int donacionId, solicitudId, beneficiarioId, cantidadKg; bool operator==(const Asignacion&) const = default; };
struct Propuesta { std::uint64_t revision; std::vector<Asignacion> filas; };

class Inventario {
public:
    explicit Inventario(std::string fecha, int capacidadDiariaKg = 100);
    int registrarDonante(std::string nombre);
    int registrarBeneficiario(std::string nombre, int capacidadKg);
    int registrarDonacion(int donanteId, std::string producto, int kg, std::string vencimiento, bool aprobado);
    int registrarSolicitud(int beneficiarioId, std::string producto, int kg);
    [[nodiscard]] Propuesta proponerFIFO() const;
    void confirmar(const Propuesta& propuesta);
    [[nodiscard]] const auto& donantes() const { return donantes_; }
    [[nodiscard]] const auto& beneficiarios() const { return beneficiarios_; }
    [[nodiscard]] const auto& donaciones() const { return donaciones_; }
    [[nodiscard]] const auto& solicitudes() const { return solicitudes_; }
    [[nodiscard]] const auto& historial() const { return historial_; }
    [[nodiscard]] const auto& fecha() const { return fecha_; }
    [[nodiscard]] int capacidadRestante() const { return restanteKg_; }
    [[nodiscard]] bool apta(const Donacion& d) const;
private:
    std::string fecha_;
    int restanteKg_;
    std::uint64_t revision_ = 0;
    std::vector<Donante> donantes_;
    std::vector<Beneficiario> beneficiarios_;
    std::vector<Donacion> donaciones_;
    std::vector<Solicitud> solicitudes_;
    std::vector<Asignacion> historial_;
};
}
