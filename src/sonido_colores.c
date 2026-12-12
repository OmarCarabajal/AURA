/* AURA Aprende Usando Respuesta y Acierto 
Fichero: sonido_colores.c
Autor: Omar Carabajal (c) 
Fecha: 2018
Última modificación : 12/12/26 01:01

Este programa es software libre: puedes redistribuirlo y/o modificarlo 
bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
o (a tu elección) cualquier versión posterior publicada por la 
Free Software Foundation.
Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
consulta el archivo LICENSE incluido en la raíz del proyecto o visita
<https://gnu.org>. */

#include "sonido_colores.h"
#include <ncurses.h>
#include <unistd.h>
#include <fcntl.h>

/* definir colores */
void init_colors()
{
  if (has_colors()) {
    start_color();
    init_color(COLOR_GREEN, 300, 600, 200);
    init_color(COLOR_YELLOW, 1000, 500, 350);     /* naranja                           */
    init_color(COLOR_BLACK, 0, 0, 0);
    init_pair(1, COLOR_BLACK,  COLOR_GREEN);      /* bien, verde                       */
    init_pair(2, COLOR_WHITE,  COLOR_RED);        /* mal, rojo                         */
    init_pair(3, COLOR_BLACK,  COLOR_WHITE);      /* menú, fondo blanco, letras negras */
    init_pair(4, COLOR_BLACK,  COLOR_YELLOW);     /* letras negras, fondo naranja      */
    init_pair(5, COLOR_YELLOW, COLOR_BLACK);      /* letras naranjas, fondo negro      */
    init_pair(6, COLOR_GREEN,  COLOR_BLACK);      /* letras verdes, fondo negro        */
    init_pair(7, COLOR_BLUE,   COLOR_BLACK);      /* letras verdes, fondo negro        */
    init_pair(8, COLOR_RED,    COLOR_BLACK);      /* mal, rojo                         */
  }
}

void reproducir_sonido(const char *archivo, int sonido_on)
{
  int devnull;
  pid_t pid;

  if (!sonido_on) return;

  pid = fork();
  if (pid == 0) {
    devnull = open("/dev/null", O_RDWR);

    if (devnull >= 0) {
      dup2(devnull, 0);
      dup2(devnull, 1);
      dup2(devnull, 2);
      if (devnull > 2) close(devnull);
    }

    execlp("ffplay", "ffplay", "-nodisp", "-autoexit", "-loglevel", "quiet", archivo, NULL);
    _exit(0);
  }
}