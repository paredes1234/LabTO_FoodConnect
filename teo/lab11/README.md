# FoodConnect 1.0 — Laboratorio 11

Sistema de gestión y distribución de donaciones de alimentos. Tecnología de Objetos, UNSA, 2026B.
Integrantes: Flores Nuñez Rodrigo Francisco y Jimenez Paredes Fabricio Gabriel.

Esta versión amplía el incremento FIFO de `teo/lab10/`, sin reemplazarlo. C++20, Qt 6 Widgets y CMake. Datos ficticios, almacenamiento operativo en memoria y resultados CSV. Las confirmaciones representan asignaciones/entregas simuladas, no distribución física ni certificación sanitaria.

## Compilación (Linux / CachyOS)

Desde la raíz del repositorio:

```sh
sudo pacman -S --needed base-devel cmake qt6-base python
cmake -S teo/lab11 -B teo/lab11/build -DCMAKE_BUILD_TYPE=Release
cmake --build teo/lab11/build --parallel
ctest --test-dir teo/lab11/build --output-on-failure
./teo/lab11/build/FoodConnect
```

Alternativa sin Qt (modelo, pruebas y experimentación): agregar `-DBUILD_GUI=OFF` en una carpeta nueva, por ejemplo `build_core`. En Windows se requiere un kit Qt 6 compatible con el compilador; `cmake -S . -B build -DCMAKE_PREFIX_PATH=C:/Qt/<version>/<kit>` desde `teo/lab11`, `cmake --build build --config Release`, `ctest --test-dir build -C Release --output-on-failure`. Ajustar rutas según generador.

## Demostración

1. Cargar datos de ejemplo: donante en (0,0), comedores A/B/C con distancias 2/8/3 km, demanda 40/60/60 kg, prioridad alta/media/alta. Inventario de 100 kg.
2. En Distribución, generar FIFO. Vista previa A=40 y B=60. Sin confirmar, seleccionar Multicriterio y generar: A=40 y C=60. Cambiar de método invalida la propuesta. Confirmar solo una estrategia por sesión.
3. Consultar inventario, solicitudes y capacidad. Siguiente día restablece capacidades y excluye lotes vencidos.
4. Registrar alimentos de ambos tipos. El perecedero exige aprobación y conservación revisada; el no perecedero exige aprobación. No es una certificación sanitaria.
5. Evaluación ejecuta 30 escenarios independientes, con 1–30 hilos, muestra 60 filas y permite exportarlas. No altera la sesión.

## Experimento reproducible

```sh
./teo/lab11/build/food_experimento 4 teo/lab11/resultados
python teo/lab11/scripts/analizar.py teo/lab11/resultados
```

El ejecutable genera `escenarios.csv` (entradas), `resultados.csv` (60 observaciones), `concurrencia.csv` (7 pares de mediciones). El script genera `resumen.csv` y muestra promedios y speedup. Las semillas, condiciones y criterios se describen en `docs/experimento.md`. La carpeta `data/resultados_referencia/` contiene una ejecución real del motor en el entorno de preparación, no mediciones de CachyOS. Repetir en el equipo de exposición.

## Documentación

- `docs/diseno.md`: MVC, Factory Method, Facade, Strategy, POO avanzada y mejoras.
- `docs/experimento.md`: procedimiento, métricas, concurrencia y limitaciones.
- `docs/pruebas.md`: pruebas y trazabilidad.
- `docs/manual_usuario.md`: instrucciones de uso.
- `docs/validacion.txt`: salida real de pruebas y experimento de referencia.
- `docs/git.md`: integración con el repositorio del equipo y versión.

## Estado y límites

Motor C++ probado con GCC 14.2.0 y CTest (8/8). La interfaz Qt fue ampliada a partir del prototipo del Lab 10; falta compilarla y comprobarla en CachyOS porque el entorno de preparación no dispone de Qt 6. No incluye SQLite, cuentas, GPS, ni entregas reales. CSV conserva resultados experimentales; los registros interactivos no persisten al cerrar. Licencia MIT del código propio (según licencia incluida); respetar las condiciones de Qt y demás dependencias.
