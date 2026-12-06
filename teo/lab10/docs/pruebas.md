# Plan inicial de pruebas y trazabilidad

| ID | Prueba | Requerimiento | Estado |
|---|---|---|---|
| CP01 | Registro de organizaciones, rechazo de nombre vacío o capacidad cero | RF01 | Ejecutada en modelo/controlador |
| CP02 | Registro válido; rechazo de kg negativos, fecha inválida y donante inexistente | RF02 | Ejecutada en modelo/controlador |
| CP03 | Registrar solicitud; rechazo de beneficiario inexistente | RF03 | Ejecutada en modelo/controlador |
| CP04 | Consultar lote, cantidad y vencimiento | RF04 | Ejecutada en modelo/controlador |
| CP05 | Excluir vencidos, no aprobados e incompatibles | RF05 | Ejecutada en modelo/controlador |
| CP06 | Limitar oferta, necesidad, capacidad de recepción y distribución | RF05 | Ejecutada en modelo/controlador |
| CP07 | Confirmar una sola vez y descontar cantidades | RF06 / RNF04 | Ejecutada en modelo/controlador |
| CP08 | Comparar FIFO y multicriterio con iguales entradas | RF07 | Pendiente: Lab 11 |
| CP09 | Exportar indicadores CSV | RF08 | Pendiente: Lab 11 |
| CP10 | Medir rendimiento 100 donaciones / 50 beneficiarios | RNF01 | Pendiente: Lab 11 |
| CP11 | Revisar separación MVC y README | RNF03 / RNF06 | Revisión estática; verificar GUI en equipo |

También se probaron propuestas alteradas o desactualizadas y límites acumulados de capacidad diaria.

## Prueba manual GUI (pendiente)

- Registrar manualmente organizaciones, una donación válida y una solicitud.
- Comprobar que las tablas muestran los nuevos registros y que no se aceptan nombres vacíos.
- Generar vista previa y comprobar que no modifica el inventario.
- Confirmar y comprobar las nuevas cantidades y el historial.
- Verificar que los lotes vencidos y no aprobados aparecen identificados y quedan excluidos.
- Capturar pantalla de compilación, registro, propuesta, confirmación e historial Git.
