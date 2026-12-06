# Diseño y decisiones — Laboratorio 10

## Arquitectura implementada

```mermaid
flowchart LR
    U[Administrador] --> V[MainWindow / Qt Widgets]
    V --> C1[DonacionController]
    V --> C2[DistribucionController]
    C1 --> M[Inventario]
    C2 --> M
    M --> E[Donante / Beneficiario / Donacion / Solicitud / Asignacion]
    M -. consultas de solo lectura .-> V
```

La vista recoge entradas y presenta resultados. Los controladores delegan las operaciones al modelo; el de distribución conserva temporalmente una propuesta. El modelo almacena registros y concentra las validaciones y la asignación FIFO. No depende de Qt. La vista consulta el estado mediante referencias constantes.

```mermaid
classDiagram
    class MainWindow
    class DonacionController
    class DistribucionController
    class Inventario
    class Donante
    class Beneficiario
    class Donacion
    class Solicitud
    class Asignacion
    class Propuesta
    MainWindow --> DonacionController
    MainWindow --> DistribucionController
    MainWindow --> Inventario : consulta
    DonacionController --> Inventario
    DistribucionController --> Inventario
    DistribucionController o-- Propuesta
    Inventario *-- Donante
    Inventario *-- Beneficiario
    Inventario *-- Donacion
    Inventario *-- Solicitud
    Inventario *-- Asignacion
    Donante "1" -- "0..*" Donacion
    Beneficiario "1" -- "0..*" Solicitud
    Donacion "1" -- "0..*" Asignacion
    Solicitud "1" -- "0..*" Asignacion
    Propuesta *-- Asignacion
```

Las entidades se representan como estructuras de datos y sus colecciones se encapsulan dentro de Inventario. El diagrama muestra las relaciones lógicas mediante identificadores, no punteros de propiedad entre entidades.

## Decisiones iniciales

- C++20 y Qt 6: tecnologías sugeridas por la guía.
- Inventario en memoria: limita el alcance del primer incremento; no se conserva al cerrar.
- FIFO: línea base para la futura evaluación. Selecciona lotes y solicitudes por orden de registro. La asignación se limita al mínimo de oferta, demanda, capacidad de recepción restante y capacidad diaria restante.
- Vista previa: el cálculo usa copias de las necesidades. La confirmación valida la revisión del modelo y el contenido de la propuesta antes de descontar cantidades. No se permiten confirmaciones repetidas.
- Datos sintéticos: sin información personal ni entregas reales.
- El modelo distingue fecha de vencimiento y aprobación humana. La fecha de evaluación permanece fija por sesión.

## Patrones candidatos (diseño, no implementaciones completas)

| Patrón | Tipo | Uso posterior |
|---|---|---|
| Factory Method | Creacional | Creadores de alimentos con diferentes reglas de conservación, si existen comportamientos distintos. |
| Facade | Estructural | Coordinar inventario, solicitudes, estrategias y registro de asignaciones sin exponer subsistemas al controlador. |
| Strategy | Comportamiento | Intercambiar FIFO y FEFO/multicriterio en la evaluación. |

La investigación futura comparará FIFO con FEFO y la puntuación P = 0.50 N + 0.30 D + 0.20 V, según el protocolo. No se presentan resultados de esa comparación en este avance.

## Riesgos y cronograma

- Vencimiento: filtrar lotes y requerir aprobación previa.
- Inventario inconsistente: límites de asignación y revisión de propuestas.
- Pérdida de datos: advertir almacenamiento temporal; persistencia futura.
- Equidad: medir cobertura individual e índice de Jain en la siguiente etapa.
- Privacidad: datos ficticios y criterios transparentes.
- Compatibilidad: documentar el kit Qt y realizar pruebas en el equipo de entrega.

Semana 1: formulación, antecedentes, requerimientos y diseño. Semana 2: incremento MVC, pruebas iniciales y documentación de evidencias. Laboratorio 11: completar solución y evaluación controlada.
