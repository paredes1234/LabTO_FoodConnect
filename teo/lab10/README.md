# FoodConnect — Laboratorio 10

Sistema de gestión y distribución de donaciones de alimentos.

Proyecto de investigación formativa I · Tecnología de Objetos · UNSA · 2026B.

Integrantes: Flores Nuñez Rodrigo Francisco y Jimenez Paredes Fabricio Gabriel.

## Alcance del avance 0.1.0

Prototipo MVC en C++20 y Qt 6 Widgets, para una jornada simulada. Un administrador registra donantes, beneficiarios, donaciones y solicitudes. El inventario identifica lotes vencidos, no aprobados y agotados. La distribución FIFO genera una vista previa y actualiza inventario, necesidades y capacidad al confirmarla. No se realizan entregas reales.

- Modelo: `include/model/Inventario.hpp` y `src/model/Inventario.cpp`.
- Controladores: `DonacionController` y `DistribucionController` en `controller/`.
- Vista: `MainWindow` en `view/`.
- Datos temporales en memoria, cantidades enteras en kg; fecha de evaluación del inicio de sesión y capacidad de distribución diaria de 100 kg.
- La aprobación de aptitud es un dato ingresado por el operador (simulado), no una certificación sanitaria.
- FIFO considera el orden de registro de los lotes y solicitudes. No asigna productos vencidos, no aprobados, incompatibles o sin capacidad restante. La fecha de vencimiento se considera inclusiva en esta simulación. La comparación de productos ignora mayúsculas ASCII y espacios externos; escribir el mismo nombre del producto en ambos formularios.
- Pendientes: algoritmo FEFO/multicriterio, Factory Method/Facade/Strategy completos, simulación de varios días, SQLite, concurrencia, reportes, evaluación experimental (Laboratorio 11).

## Dependencias

Compilador con C++20 y soporte de calendario de `std::chrono`, CMake >= 3.21, Qt 6 Widgets y Git. En CachyOS/Arch:

```bash
sudo pacman -S --needed base-devel cmake qt6-base git
```

En Debian/Ubuntu (versiones con compilador y CMake compatibles):

```bash
sudo apt install build-essential cmake qt6-base-dev git
```

En Windows: instalar Qt 6 Desktop con MinGW de 64 bits (o MSVC compatible), CMake y Git. Abrir la terminal del kit correspondiente. Si CMake no encuentra Qt, indicar el directorio del kit con `-DCMAKE_PREFIX_PATH="C:/Qt/<version>/<kit>"` (reemplazar ambos valores). No mezclar compiladores.

## Compilar y ejecutar

Desde la raíz del repositorio:

```bash
cd teo/lab10
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/FoodConnect
```

En Windows con MinGW de configuración única, ejecutar `./build/FoodConnect.exe`; con generador Visual Studio, compilar con `cmake --build build --config Debug` y ejecutar `./build/Debug/FoodConnect.exe`.

Pruebas del modelo sin instalar Qt:

```bash
cmake -S . -B build-core -DBUILD_GUI=OFF
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Demostración del incremento

1. Iniciar el programa y pulsar **Cargar datos de ejemplo** (en una sesión nueva).
2. Revisar las organizaciones ficticias: supermercado A y comedores A, B y C.
3. Revisar el lote de 100 kg de arroz y las solicitudes de 40, 60 y 60 kg.
4. En Distribución, pulsar **Generar propuesta FIFO**. El modelo propone 40 kg para A y 60 kg para B; el inventario todavía muestra 100 kg.
5. Pulsar **Confirmar asignaciones**. El inventario queda en 0 kg, A y B sin demanda pendiente y C con 60 kg pendientes. La capacidad diaria restante queda en cero.
6. Volver a generar: no hay asignaciones elegibles. Una nueva sesión inicia sin registros.

Estos valores son el ejemplo determinista previsto por el algoritmo. No constituyen una evaluación experimental. Para evidencias, capturar la ejecución real en el equipo de entrega.

## Verificación

Las pruebas CP01–CP07 del modelo/controladores se ejecutaron en el entorno de preparación sin Qt. Ver `docs/validacion.txt`. La compilación y ejecución de la interfaz Qt y las capturas quedan pendientes de verificar en el equipo de entrega.

## Versiones y documentación

```bash
g++ --version
cmake --version
pkg-config --modversion Qt6Widgets
git --version
git rev-parse HEAD
```

Registrar las versiones reales y la URL del commit evaluado en el informe. Consultar `docs/diseno.md`, `docs/pruebas.md` y `docs/git.md`.

## Licencia

MIT propuesta para el código propio, a ratificar por ambos integrantes antes de publicarlo. Qt 6 se distribuye bajo sus propios términos; esta licencia no modifica los de Qt. Los datos son ficticios.
