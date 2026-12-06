# FoodConnect

Sistema de gestión y distribución de donaciones de alimentos mediante programación orientada a objetos y arquitectura MVC.

## Información académica

- Universidad Nacional de San Agustín de Arequipa
- Escuela Profesional de Ingeniería de Sistemas
- Curso: Tecnología de Objetos
- Semestre: 2026B

## Integrantes

- Flores Nuñez Rodrigo Francisco
- Jimenez Paredes Fabricio Gabriel

## Laboratorios

| Laboratorio | Descripción | Directorio |
|---|---|---|
| Laboratorio 10 | Formulación, diseño y prototipo MVC | [teo/lab10](teo/lab10/) |
| Laboratorio 11 | Implementación, experimentación y validación | Pendiente |

## Tecnologías

- C++20
- Qt 6
- CMake
- Git y GitHub

## Compilación del Laboratorio 10

```bash
cd teo/lab10
cmake -S . -B build
cmake --build build --parallel
./build/FoodConnect
```

## Pruebas

```bash
ctest --test-dir build --output-on-failure
```
