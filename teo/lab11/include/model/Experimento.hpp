#pragma once
#include "model/Inventario.hpp"
#include <vector>
#include <string>
namespace food {
struct Indicadores { int donados=0, solicitados=0, entregados=0, vencidos=0, pendientes=0; double aprovechamiento=0, desperdicio=0, cobertura=0, distancia=0, jain=0, tiempoMs=0; };
struct Resultado {int escenario; unsigned semilla; std::string demanda; Metodo metodo; Indicadores indicadores;};
Indicadores medir(const Inventario& i);
std::vector<Resultado> experimentar(unsigned hilos=1);
void exportarCSV(const std::vector<Resultado>& resultados,const std::string& ruta);
void exportarEntradas(const std::string& ruta);
}
