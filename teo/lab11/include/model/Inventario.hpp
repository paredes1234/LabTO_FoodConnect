#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <stdexcept>
namespace food {
enum class TipoAlimento { NoPerecedero, Perecedero };
enum class Metodo { FIFO, Multicriterio };
struct Donante { int id; std::string nombre; double x=0,y=0; };
struct Beneficiario { int id; std::string nombre; int capacidadKg; double x=0,y=0; int prioridad=1; };
struct Donacion { int id, donanteId; std::string producto; int disponibleKg; std::string vencimiento; bool aprobado; TipoAlimento tipo=TipoAlimento::NoPerecedero; bool conservacion=true; int inicialKg=0; std::string ingreso; };
struct Solicitud { int id, beneficiarioId; std::string producto; int pendienteKg; int inicialKg; };
struct Asignacion { int donacionId, solicitudId, beneficiarioId, cantidadKg; bool operator==(const Asignacion&) const = default; };
struct Propuesta { std::uint64_t revision; std::vector<Asignacion> filas; Metodo metodo=Metodo::FIFO; };
// IDs consecutivos, sin borrado en este prototipo. Acceso reutilizable y validado.
template<class T> const T& porId(const std::vector<T>& v, int id) {
    if(id<=0 || static_cast<std::size_t>(id)>v.size()) throw std::invalid_argument("Identificador no registrado.");
    return v.at(static_cast<std::size_t>(id-1));
}
class Inventario {
public:
    explicit Inventario(std::string fecha, int capacidadDiariaKg=100);
    int registrarDonante(std::string nombre,double x=0,double y=0);
    int registrarBeneficiario(std::string nombre,int capacidadKg,double x=0,double y=0,int prioridad=1);
    int registrarDonacion(int donanteId,std::string producto,int kg,std::string vencimiento,bool aprobado,TipoAlimento tipo=TipoAlimento::NoPerecedero,bool conservacion=true);
    int registrarSolicitud(int beneficiarioId,std::string producto,int kg);
    [[nodiscard]] Propuesta proponerFIFO() const;
    [[nodiscard]] Propuesta proponer(Metodo metodo) const;
    void confirmar(const Propuesta& propuesta);
    void avanzarDia();
    [[nodiscard]] const auto& donantes() const { return donantes_; }
    [[nodiscard]] const auto& beneficiarios() const { return beneficiarios_; }
    [[nodiscard]] const auto& donaciones() const { return donaciones_; }
    [[nodiscard]] const auto& solicitudes() const { return solicitudes_; }
    [[nodiscard]] const auto& historial() const { return historial_; }
    [[nodiscard]] const auto& fecha() const { return fecha_; }
    [[nodiscard]] const auto& usadosHoy() const { return usadosHoy_; }
    [[nodiscard]] int capacidadRestante() const { return restanteKg_; }
    [[nodiscard]] std::uint64_t revision() const { return revision_; }
    [[nodiscard]] bool apta(const Donacion& d) const;
    [[nodiscard]] double distancia(const Donacion& d,const Beneficiario& b) const;
private:
    std::string fecha_;
    int capacidadDiaria_, restanteKg_;
    std::uint64_t revision_=0;
    std::vector<Donante> donantes_;
    std::vector<Beneficiario> beneficiarios_;
    std::vector<Donacion> donaciones_;
    std::vector<Solicitud> solicitudes_;
    std::vector<Asignacion> historial_;
    std::vector<int> usadosHoy_;
};
std::string sumarDias(const std::string& fecha,int dias);
}
