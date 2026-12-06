# Organización de GitHub

Crear un repositorio vacío llamado `FoodConnect` desde https://github.com/new (sin README ni licencia automática). Subir desde la carpeta FoodConnect que contiene `teo/`.

```bash
git init -b main
git add README.md teo/lab10/.gitignore teo/lab10/LICENSE
git commit -m "chore: iniciar proyecto FoodConnect"
git switch -c feature/model
git add teo/lab10/include/model teo/lab10/src/model
git commit -m "feat: implementar entidades inventario y asignacion FIFO"
git add teo/lab10/include/controller teo/lab10/src/controller
git commit -m "feat: implementar controladores de registro y distribucion"
git switch main
git merge --no-ff feature/model -m "merge: integrar modelo y controladores"
git switch -c feature/mvc
git add teo/lab10/include/view teo/lab10/src/view teo/lab10/src/main.cpp
git commit -m "feat: incorporar interfaz grafica Qt y flujo MVC"
git add teo/lab10/CMakeLists.txt teo/lab10/tests
git commit -m "build: configurar CMake y pruebas del incremento"
git switch main
git merge --no-ff feature/mvc -m "merge: integrar prototipo MVC"
git switch -c docs/lab10
git add teo/lab10/README.md teo/lab10/docs teo/lab10/data
git commit -m "docs: documentar diseno pruebas y escenario de demostracion"
git switch main
git merge --no-ff docs/lab10 -m "merge: completar documentacion del laboratorio 10"
```

Los comandos organizan los componentes entregados por tema; no representan fechas pasadas ni sustituyen el trabajo de revisar, probar y comprender el código. No publicar hasta revisar la licencia y las contribuciones con ambos integrantes.

Agregar remoto usando la URL real que muestra GitHub, por ejemplo `git remote add origin https://github.com/TU_USUARIO/FoodConnect.git` (reemplazar TU_USUARIO). Luego:

```bash
git push -u origin main
git push -u origin feature/model
git push -u origin feature/mvc
git push -u origin docs/lab10
git log --oneline --graph --all
git rev-parse HEAD
```

La URL del commit evaluado se obtiene pulsando el commit en GitHub. El repositorio no se ha creado remotamente desde este entorno.
