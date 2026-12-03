# ProyectoFinalGC_Utrera_Castillo_Carlos
Juego 2D hecho en C con raylib (proyecto "Dead Space").
## Como clonar el repositorio ##
Para clonar el repositorio, escribe en consola, realiza lo siguiente:
```bash
git clone https://github.com/utrerac232-Carlos/ProyectoFinalGC_Utrera_Castillo_Carlos/
```
## Actualizar el repositorio local ##
Para poder descargar y aplicar los cambios nuevos, realiza lo siguiente:
```bash
git pull
```
Para descargar la versión más reciente del repositorio remoto sin alterar los archivos locales, haz esto:
```bash
git fetch origin
```
## Descartar cambios locales ##
Sobrescribe los archivos locales y descarta cualquier modificación o commit local para que queden iguales a los del repositorio remoto. OJO: Esto borra todos los cambios hechos localmente.
```bash
git reset --hard origin/main
```
-----------------------------------------------------------------
## Dependencias ##

Compilador de C (GCC / MinGW-w64)
[raylib](https://www.raylib.com/) (biblioteca gráfica)
Git

La forma más sencilla de instalarlo en Windows es instalar raylib es usando su instalador oficial, que ya incluye el compilador (w64devkit) y VS Code configurado.

## Compilación
Desde la carpeta raíz del proyecto debes hacer lo siguiente:
**Windows (MinGW):**
```bash
gcc Proyecto_Dead_Space.c -o Dead_Space.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```
**Linux:**
```bash
gcc Digimon.c -o Digimon  -lraylib && ./Digimon
```
Para ejecutar:
```bash
./bin/Dead_Space.exe
```
## Controles
-Flecha izquierda y flecha derecha para mover la nave espacial 
-Q para poder disparar
-E para poder activar el escudo
