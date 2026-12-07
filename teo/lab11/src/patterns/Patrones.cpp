#include "patterns/Patrones.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>
namespace food {
std::unique_ptr<Alimento> CreadorPerecedero::crear() const {return std::make_unique<AlimentoPerecedero>();}
std::unique_ptr<Alimento> CreadorNoPerecedero::crear() const {return std::make_unique<AlimentoNoPerecedero>();}
std::unique_ptr<Alimento> crearAlimento(TipoAlimento t){
    if(t==TipoAlimento::Perecedero) return CreadorPerecedero{}.crear();
    if(t==TipoAlimento::NoPerecedero) return CreadorNoPerecedero{}.crear();
    throw std::invalid_argument("Tipo de alimento inválido.");
}
namespace {
// Motor compartido: las dos políticas solo cambian el orden, no los límites.
Propuesta calcular(const Inventario& i,Metodo metodo){
    Propuesta p{i.revision(),{},metodo};
    auto solicitudes=i.solicitudes();
    auto cap=i.usadosHoy();
    for(std::size_t j=0;j<cap.size();++j) cap[j]=i.beneficiarios()[j].capacidadKg-cap[j];
    int diaria=i.capacidadRestante();
    std::vector<const Donacion*> lotes;
    for(const auto& d:i.donaciones()) if(i.apta(d)) lotes.push_back(&d);
    if(metodo==Metodo::Multicriterio) std::stable_sort(lotes.begin(),lotes.end(),[](auto a,auto b){return a->vencimiento<b->vencimiento;});
    for(const auto* d:lotes){
        int oferta=d->disponibleKg;
        while(oferta>0&&diaria>0){
            std::vector<Solicitud*> elegibles;
            double dmax=0;
            for(auto& s:solicitudes){
                if(s.producto!=d->producto || s.pendienteKg<=0 || cap.at(s.beneficiarioId-1)<=0) continue;
                elegibles.push_back(&s);
                dmax=std::max(dmax,i.distancia(*d,porId(i.beneficiarios(),s.beneficiarioId)));
            }
            if(elegibles.empty()) break;
            auto* s=elegibles.front();
            if(metodo==Metodo::Multicriterio){
                auto puntuacion=[&](const Solicitud* z){
                    const auto& b=porId(i.beneficiarios(),z->beneficiarioId);
                    double n=static_cast<double>(z->pendienteKg)/z->inicialKg;
                    double proximidad=dmax==0?1:1-i.distancia(*d,b)/dmax;
                    return .50*n+.30*proximidad+.20*(b.prioridad/2.0);
                };
                // Orden de registro (id de solicitud) resuelve empates.
                for(auto* candidato:elegibles) if(puntuacion(candidato)>puntuacion(s)+1e-12) s=candidato;
            }
            int& c=cap.at(s->beneficiarioId-1);
            int kg=std::min({oferta,s->pendienteKg,c,diaria});
            p.filas.push_back({d->id,s->id,s->beneficiarioId,kg});
            oferta-=kg; s->pendienteKg-=kg; c-=kg; diaria-=kg;
        }
        if(diaria==0) break;
    }
    return p;
}
}
Propuesta AsignacionFIFO::asignar(const Inventario& i) const {return calcular(i,Metodo::FIFO);}
Propuesta AsignacionMulticriterio::asignar(const Inventario& i) const {return calcular(i,Metodo::Multicriterio);}
}
