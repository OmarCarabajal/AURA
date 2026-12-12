## 📜 Historia del proyecto
Este juego fue desarrollado originalmente entre 2017 y 2018. En 2026, quise sacarlo del baúl, pulir los detalles de la interfaz visual en ncurses y liberarlo de forma pública para que pueda ser utilizado como una herramienta educativa.

# 🧮 Aura 1.0 (Aprende usando respuesta y acierto) - Juego educativo tipo arcade en C

Un videojuego educativo desarrollado para la terminal de Linux utilizando la biblioteca **ncurses**. Está diseñado especialmente para que niños de escuela primaria practiquen las tablas de multiplicar de una manera divertida, visual e interactiva, emulando la experiencia de una máquina arcade retro.

---

## 🕹️ ¿Cómo se juega?

El objetivo es resolver las multiplicaciones interactuando con la famosa Tabla de Pitágoras en pantalla:

* **Controles flexibles:** Puedes desplazarte por las barras de la grilla usando las **flechas del teclado** o presionar los **números directamente** para seleccionar los operandos.
* **Ingreso de respuestas:** Una vez seleccionada la casilla, presionás `Enter`, introducís el resultado matemático y volvés a presionar `Enter`.
* **Sistema de feedback:** 
  * Acierto, la casilla se marca en **verde** y sumás puntos.
  * Error, la casilla se marca en **rojo** mostrando el resultado correcto.
* **Reglas Arcade:** El juego tiene un límite estricto de hasta **100 intentos**. Las casillas usadas no se pueden repetir: sumarán intentos pero no aciertos, penalizando el juego repetitivo y obligando a explorar toda la tabla.
* **Efectos de sonido:** Incluye ruidos de victoria/error integrados que se pueden activar o desactivar en tiempo real presionando la tecla `s`.
* **Salir:** Presiona `Esc` para salir.
* **Jugar de nuevo:** Podés elegir jugar de nuevo una vez terminado los 100 intentos.

---

## 📊 Características Técnicas y Estadísticas

El juego cuenta con un panel lateral y superior que registra el progreso en tiempo real para motivar la superación del participante:
* Registro del **Mayor Puntaje (mayor aura)** guardado de forma persistente con el nombre del participante.
* Para estar en las mejores estadísticas hay que acertar al menos 13 respuestas.
* Contador de Intentos Totales, Aciertos, Fallidos y Casillas Repetidas.
* Cálculo dinámico del porcentaje de efectividad.
* Interfaz responsiva adaptada a las coordenadas de la terminal.
* Fontsize recomendada 10

---

## 🛠️ Requisitos e Instalación

Para compilar y correr este juego necesitas tener instalado un sistema Linux y las herramientas básicas de compilación junto con la librería de desarrollo de `ncurses` y ffmpeg.

### Dependencias (en sistemas basados en Arch/Debian):
```bash
# En Debian/Ubuntu y derivados:
sudo apt install build-essential libncurses5-dev libncursesw5-dev ffmpeg

# En Arch Linux y derivados:
sudo pacman -S base-devel ncurses ffmpeg
```

### Compilación y Ejecución:
1. Clona el repositorio o descarga el archivo `aura.c`.
2. Compila el archivo en tu terminal enlazando la librería ncurses:
   ```bash
   make clean
   make
   ```
3. Ejecuta el juego:
   ```bash
   ./aura
   ```
## Capturas

### 01
![AURA](imagenes/scrshot.png)

---

*Omar Carabajal · 12 Dic 2026 · Daireaux, Buenos Aires, Argentina*