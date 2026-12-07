#include "model/Inventario.hpp"
#include "patterns/Patrones.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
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

}
Inventario::Inventario(std::string fecha, int capacidadDiariaKg): fecha_(std::move(fecha)), capacidadDiaria_(capacidadDiariaKg), restanteKg_(capacidadDiariaKg) {
    if (!fechaValida(fecha_)) throw std::invalid_argument("Fecha de evaluación inválida.");
    validarKg(capacidadDiariaKg);
}
int Inventario::registrarDonante(std::string nombre,double x,double y) {
    if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>10000||std::abs(y)>10000) throw std::invalid_argument("Ubicación inválida.");
    int id=static_cast<int>(donantes_.size())+1;
    donantes_.push_back({id,limpiar(std::move(nombre)),x,y}); ++revision_; return id;
}
int Inventario::registrarBeneficiario(std::string nombre,int kg,double x,double y,int prioridad) {
    if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>10000||std::abs(y)>10000||prioridad<0||prioridad>2) throw std::invalid_argument("Ubicación o prioridad inválida.");
    validarKg(kg); int id=static_cast<int>(beneficiarios_.size())+1;
    auto n=limpiar(std::move(nombre)); usadosHoy_.reserve(usadosHoy_.size()+1);
    beneficiarios_.push_back({id,std::move(n),kg,x,y,prioridad}); usadosHoy_.push_back(0); ++revision_; return id;
}
int Inventario::registrarDonacion(int donanteId,std::string producto,int kg,std::string vencimiento,bool aprobado,TipoAlimento tipo,bool conservacion) {
    porId(donantes_,donanteId); validarKg(kg); (void)crearAlimento(tipo);
    if (!fechaValida(vencimiento)) throw std::invalid_argument("Fecha de vencimiento inválida.");
    int id=static_cast<int>(donaciones_.size())+1;
    donaciones_.push_back({id,donanteId,productoNormalizado(std::move(producto)),kg,std::move(vencimiento),aprobado,tipo,conservacion,kg,fecha_}); ++revision_; return id;
}
int Inventario::registrarSolicitud(int beneficiarioId,std::string producto,int kg) {
    porId(beneficiarios_,beneficiarioId); validarKg(kg); int id=static_cast<int>(solicitudes_.size())+1;
    solicitudes_.push_back({id,beneficiarioId,productoNormalizado(std::move(producto)),kg,kg}); ++revision_; return id;
}
bool Inventario::apta(const Donacion& d) const {return d.disponibleKg>0 && d.vencimiento>=fecha_ && crearAlimento(d.tipo)->aptitud(d.aprobado,d.conservacion);}
double Inventario::distancia(const Donacion& d,const Beneficiario& b) const {const auto& o=porId(donantes_,d.donanteId);return std::hypot(o.x-b.x,o.y-b.y);}
Propuesta Inventario::proponerFIFO() const {return proponer(Metodo::FIFO);}
Propuesta Inventario::proponer(Metodo m) const {
    std::unique_ptr<EstrategiaAsignacion> estrategia;
    if(m==Metodo::FIFO) estrategia=std::make_unique<AsignacionFIFO>();
    else if(m==Metodo::Multicriterio) estrategia=std::make_unique<AsignacionMulticriterio>();
    else throw std::invalid_argument("Método inválido.");
    return estrategia->asignar(*this);
}
std::string sumarDias(const std::string& f,int dias){
    if(!fechaValida(f)) throw std::invalid_argument("Fecha inválida.");
    using namespace std::chrono;
    auto ymd=year_month_day{year{std::stoi(f.substr(0,4))},month{static_cast<unsigned>(std::stoi(f.substr(5,2)))},day{static_cast<unsigned>(std::stoi(f.substr(8,2)))}};
    auto fin=year_month_day{sys_days{ymd}+days{dias}};
    if(int(fin.year())<1||int(fin.year())>9999) throw std::invalid_argument("Fecha fuera de rango.");
    char buf[16]; std::snprintf(buf,sizeof buf,"%04d-%02u-%02u",int(fin.year()),unsigned(fin.month()),unsigned(fin.day())); return buf;
}
void Inventario::avanzarDia(){ fecha_=sumarDias(fecha_,1); restanteKg_=capacidadDiaria_; std::fill(usadosHoy_.begin(),usadosHoy_.end(),0); ++revision_; }
void Inventario::confirmar(const Propuesta& p) {
    if (p.revision!=revision_ || p.filas.empty() || p.filas!=proponer(p.metodo).filas)
        throw std::invalid_argument("Propuesta vacía, modificada o desactualizada. Genere otra.");
    // Reservar antes de modificar cantidades para evitar una actualización parcial por falta de memoria.
    historial_.reserve(historial_.size()+p.filas.size());
    for(const auto& a:p.filas) {
        donaciones_.at(a.donacionId-1).disponibleKg-=a.cantidadKg;
        solicitudes_.at(a.solicitudId-1).pendienteKg-=a.cantidadKg;
        restanteKg_-=a.cantidadKg;
        usadosHoy_.at(a.beneficiarioId-1)+=a.cantidadKg;
        historial_.push_back(a);
    }
    ++revision_;
}
}
