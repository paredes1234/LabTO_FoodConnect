# Trazabilidad y pruebas del Lab 11

| Requisito del Lab 10 | Componente final | Evidencia |
|---|---|---|
| RF01 organizaciones | Inventario / DonacionController | ModeloYControladores CP01 |
| RF02 donaciones | Inventario / Factory Method | CP02, patrones, validaciones |
| RF03 solicitudes | Inventario | CP03 |
| RF04 inventario | Inventario / MainWindow | CP04, verificación GUI pendiente |
| RF05 asignación | Strategy / Facade | CP05–06, fefo, multicriterio, dias |
| RF06 confirmación | Inventario / DistribucionController | CP07, validaciones |
| RF07 comparar | Experimento | experimento; 60 filas CSV |
| RF08 indicadores y CSV | medir / exportarCSV | experimento, CLI y analizar.py |
| RNF01 rendimiento | EstrategiaAsignacion | rendimiento (100 lotes, 50 beneficiarios; meta 2 s) |
| RNF02 usabilidad | MainWindow | prueba manual pendiente |
| RNF03 mantenibilidad | MVC / núcleo sin Qt | diseño y pruebas sin GUI |
| RNF04 integridad | revisión, límites, confirmación | CP02, CP05–07, validaciones, experimento |
| RNF05 privacidad | escenarios sintéticos | escenarios.csv |
| RNF06 reproducibilidad | CMake, README, scripts | compilación core, prueba GUI pendiente |

CTest registra 8 pruebas independientes; ModeloYControladores agrupa CP01–CP07 y casos extra del Lab 10. Resultados de referencia: docs/validacion.txt. No equivalen a pruebas de interfaz. Verificar manualmente en CachyOS: carga demo, registro válido/inválido, elección de estrategia, vista previa sin cambios, confirmación única, inventario y solicitudes, avance de día, evaluación y exportación. No publicar resultados de la GUI antes de ejecutarla.
