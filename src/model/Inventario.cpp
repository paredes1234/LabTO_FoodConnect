#include "model/Inventario.hpp"
#include <algorithm>
#include <chrono>
#include <cctype>
#include <stdexcept>
#include <utility>

namespace food {
namespace {
std::string limpiar(std::string s) {
    auto a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    if (a == std::string::npos) throw std::invalid_argument("El texto no puede estar vacío.");
    return s.substr(a, b-a+1);
}
std::string productoNormalizado(std::string s) {
    s = limpiar(std::move(s));
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c-'A'+'a');
    return s;
}
void validarKg(int kg) { if (kg <= 0 || kg > 1000000) throw std::invalid_argument("Cantidad fuera del rango permitido (1 a 1000000 kg)."); }
bool fechaValida(const std::string& s) {
    if (s.size()!=10 || s[4]!='-' || s[7]!='-') return false;
    for (std::size_t i=0; i<s.size(); ++i) if(i!=4 && i!=7 && (s[i]<'0'||s[i]>'9')) return false;
    using namespace std::chrono;
    return year_month_day{year{std::stoi(s.substr(0,4))},month{static_cast<unsigned>(std::stoi(s.substr(5,2)))},day{static_cast<unsigned>(std::stoi(s.substr(8,2)))}}.ok();
}
template<class T> const T& porId(const std::vector<T>& v, int id) {
    if (id <= 0 || static_cast<std::size_t>(id)>v.size()) throw std::invalid_argument("Identificador no registrado.");
    return v.at(static_cast<std::size_t>(id-1));
}
}
Inventario::Inventario(std::string fecha, int capacidadDiariaKg): fecha_(std::move(fecha)), restanteKg_(capacidadDiariaKg) {
    if (!fechaValida(fecha_)) throw std::invalid_argument("Fecha de evaluación inválida.");
    validarKg(capacidadDiariaKg);
}
int Inventario::registrarDonante(std::string nombre) {
    int id=static_cast<int>(donantes_.size())+1;
    donantes_.push_back({id,limpiar(std::move(nombre))}); ++revision_; return id;
}
int Inventario::registrarBeneficiario(std::string nombre,int kg) {
    validarKg(kg); int id=static_cast<int>(beneficiarios_.size())+1;
    beneficiarios_.push_back({id,limpiar(std::move(nombre)),kg}); ++revision_; return id;
}
int Inventario::registrarDonacion(int donanteId,std::string producto,int kg,std::string vencimiento,bool aprobado) {
    porId(donantes_,donanteId); validarKg(kg);
    if (!fechaValida(vencimiento)) throw std::invalid_argument("Fecha de vencimiento inválida.");
    int id=static_cast<int>(donaciones_.size())+1;
    donaciones_.push_back({id,donanteId,productoNormalizado(std::move(producto)),kg,std::move(vencimiento),aprobado}); ++revision_; return id;
}
int Inventario::registrarSolicitud(int beneficiarioId,std::string producto,int kg) {
    porId(beneficiarios_,beneficiarioId); validarKg(kg); int id=static_cast<int>(solicitudes_.size())+1;
    solicitudes_.push_back({id,beneficiarioId,productoNormalizado(std::move(producto)),kg}); ++revision_; return id;
}
bool Inventario::apta(const Donacion& d) const { return d.aprobado && d.vencimiento>=fecha_ && d.disponibleKg>0; }
Propuesta Inventario::proponerFIFO() const {
    Propuesta p{revision_,{}};
    auto solicitudes=solicitudes_;
    std::vector<int> capacidad;
    for (const auto& b:beneficiarios_) capacidad.push_back(b.capacidadKg);
    for (const auto& a:historial_) capacidad.at(a.beneficiarioId-1)-=a.cantidadKg;
    int diaria=restanteKg_;
    for (const auto& d:donaciones_) {
        if (!apta(d) || diaria==0) continue;
        int oferta=d.disponibleKg;
        for (auto& s:solicitudes) {
            if (oferta==0 || diaria==0) break;
            if (s.producto!=d.producto) continue;
            int& cap=capacidad.at(s.beneficiarioId-1);
            int kg=std::min({oferta,s.pendienteKg,cap,diaria});
            if (kg<=0) continue;
            p.filas.push_back({d.id,s.id,s.beneficiarioId,kg});
            oferta-=kg; s.pendienteKg-=kg; cap-=kg; diaria-=kg;
        }
    }
    return p;
}
void Inventario::confirmar(const Propuesta& p) {
    if (p.revision!=revision_ || p.filas.empty() || p.filas!=proponerFIFO().filas)
        throw std::invalid_argument("Propuesta vacía, modificada o desactualizada. Genere otra.");
    // Reservar antes de modificar cantidades para evitar una actualización parcial por falta de memoria.
    historial_.reserve(historial_.size()+p.filas.size());
    for(const auto& a:p.filas) {
        donaciones_.at(a.donacionId-1).disponibleKg-=a.cantidadKg;
        solicitudes_.at(a.solicitudId-1).pendienteKg-=a.cantidadKg;
        restanteKg_-=a.cantidadKg;
        historial_.push_back(a);
    }
    ++revision_;
}
}
