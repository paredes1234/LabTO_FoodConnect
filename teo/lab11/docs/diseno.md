# Memoria descriptiva — diseño del Lab 11

## MVC

```mermaid
flowchart LR
 U[Administrador] --> V[MainWindow / Qt Widgets]
 V --> C[DonacionController]
 V --> D[DistribucionController]
 V --> X[ExperimentoController]
 C --> I[Inventario]
 D --> F[DistribucionFacade]
 F --> I
 I --> S[EstrategiaAsignacion]
 I --> A[CreadorAlimento / Alimento]
 X --> E[Experimento / CSV]
 E --> F
```

MainWindow recoge entradas y presenta datos; los controladores gestionan operaciones y propuestas; Inventario protege reglas de negocio. La simulación usa instancias propias del modelo, nunca modifica la sesión de la GUI. El núcleo no depende de Qt.

## Factory Method (creacional)

Problema: la aptitud registrada depende del tipo de alimento. Participantes: CreadorAlimento, CreadorPerecedero, CreadorNoPerecedero, Alimento y productos concretos. Código: `include/patterns/Patrones.hpp`, `src/patterns/Patrones.cpp`, `Inventario::apta`. Los creadores concretos sobreescriben `crear()`; `std::unique_ptr<Alimento>` libera automáticamente el producto; `aptitud()` usa despacho virtual. Beneficio: reglas de conservación independientes; costo: clases y asignaciones dinámicas adicionales. La prueba `patrones` y `validaciones` verifica diferencias. Se mantienen registros por valor, sin punteros propietarios crudos.

```mermaid
classDiagram
 CreadorAlimento <|-- CreadorPerecedero
 CreadorAlimento <|-- CreadorNoPerecedero
 Alimento <|-- AlimentoPerecedero
 Alimento <|-- AlimentoNoPerecedero
 CreadorAlimento ..> Alimento : crear()
 CreadorPerecedero ..> AlimentoPerecedero
 CreadorNoPerecedero ..> AlimentoNoPerecedero
```

## Facade (estructural)

Problema: controlador y simulador requieren una interfaz uniforme para generar, validar/confirmar y avanzar una jornada. DistribucionFacade encapsula ese acceso a Inventario, que valida revisión, recomputa la propuesta, aplica deducciones y mantiene el historial. Código: `Patrones.hpp`, `Controladores.cpp`, `Experimento.cpp`. Beneficio: ambos clientes usan las mismas operaciones; costo: capa delgada adicional, no almacena ni duplica reglas. Pruebas `patrones`, `dias`, `validaciones`.

```mermaid
classDiagram
 DistribucionController --> DistribucionFacade
 DistribucionFacade --> Inventario
 Inventario --> EstrategiaAsignacion
 Inventario --> Asignacion
```

## Strategy (comportamiento)

Problema: comparar dos algoritmos sin acoplar la vista a su lógica. EstrategiaAsignacion define `asignar(const Inventario&)`; AsignacionFIFO y AsignacionMulticriterio implementan la interfaz. Inventario::proponer selecciona una estrategia; el motor compartido concentra restricciones. Beneficio: políticas intercambiables y pruebas sobre estados idénticos; costo: interfaz virtual y selección de estrategia. Pruebas `fefo`, `multicriterio`, `experimento`.

```mermaid
classDiagram
 EstrategiaAsignacion <|-- AsignacionFIFO
 EstrategiaAsignacion <|-- AsignacionMulticriterio
 Inventario --> EstrategiaAsignacion
```

## POO avanzada y mejoras

- Herencia y polimorfismo: alimentos y estrategias; destructores virtuales y `unique_ptr`.
- Template: `porId<T>` valida acceso por identificador en colecciones de distintas entidades.
- Lambdas: orden estable por vencimiento, puntuación y tareas paralelas.
- Operador `==` de Asignacion: igualdad natural por campos, permite rechazar una propuesta alterada.
- Mejora 1: extracción de las políticas del antiguo `proponerFIFO()` a estrategias y motor compartido. Reduce duplicación de restricciones; la prueba original sigue pasando y las nuevas verifican ambos órdenes.
- Mejora 2: extracción de la generación de escenarios, métricas y exportación a Experimento.cpp. La vista no contiene cálculos de investigación; pruebas verifican balance, entradas iguales y equivalencia secuencial/paralela sin Qt.
- Mejora 3: capacidad diaria por beneficiario separada del historial acumulado, permite jornadas múltiples. La prueba `dias` verifica reinicio y expiración; revision invalida propuestas antiguas.

Limitaciones: la fachada es deliberadamente pequeña; añadir nuevas estrategias aún requiere extender la selección de método. El costo de cada patrón se analiza cualitativamente; no se atribuye una mejora temporal a un patrón sin medirla de forma aislada. Sin persistencia de sesión; no hay rutas reales ni entregas físicas.
