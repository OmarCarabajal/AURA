/* AURA Aprende Usando Respuesta y Acierto 
Fichero: stdin_jugador.c
Autor: Omar Carabajal (c) 
Fecha: 2018
Última modificación : 12/12/26 00:01

Este programa es software libre: puedes redistribuirlo y/o modificarlo 
bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
o (a tu elección) cualquier versión posterior publicada por la 
Free Software Foundation.
Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
consulta el archivo LICENSE incluido en la raíz del proyecto o visita
<https://gnu.org>. */

#include "jugador_inputs.h"
#include "jugador.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>

/* donde se ingresa el resultado */
WINDOW *ventana_valores(Layout *L)
{
  WINDOW *win_vals = subwin(stdscr, 3, 14, L->valores_y + 2, L->valores_x);
  wnoutrefresh(win_vals);
  doupdate();
  return win_vals;
}

int ing_resp(WINDOW *win_vals, int v1, int v2)
{
  char buf[16] = {0};
  int len = 0;
  int c;

  werase(win_vals);
  mvwprintw(win_vals, 1, 1, "%d x %d = ", v1, v2);
  wrefresh(win_vals);

  curs_set(1);
  keypad(win_vals, TRUE);

  while (1) {
    c = wgetch(win_vals);

    if (c == 27) {
      endwin();
      exit(0);
    }
    if (c == 10 || c == KEY_ENTER) {
      break;
    }
    if (c == KEY_BACKSPACE || c == 127 || c == 8) {
      if (len > 0) {
        len--;
        buf[len] = 0;
        mvwprintw(win_vals, 1, 1, "%d x %d = %s ", v1, v2, buf);
        wrefresh(win_vals);
      }
      continue;
    }
    if (c >= '0' && c <= '9' && len < 3) {
      buf[len++] = c;
      buf[len] = 0;
      mvwprintw(win_vals, 1, 1, "%d x %d = %s", v1, v2, buf);
      wrefresh(win_vals);
      continue;
    }
  }

  curs_set(0);
  return atoi(buf);
}

void registrarse(Jugador *actual)
{
  int filas, columnas;
  char nombre[32] = {0};
  getmaxyx(stdscr, filas, columnas);

  int ancho = 40;
  int alto = 5;
  int y = filas / 2 - alto / 2;
  int x = columnas / 2 - ancho / 2;

  WINDOW *win = newwin(alto, ancho, y, x);
  box(win, 0, 0);
  mvwprintw(win, 1, 2, "Como te llamas?");
  mvwprintw(win, 2, 2, "> ");
  wrefresh(win);

  curs_set(1);
  echo();
  keypad(win, TRUE);
  wgetnstr(win, nombre, 10);
  curs_set(0);
  noecho();

  if (strlen(nombre) == 0)
    strcpy(nombre, "Jugador");

  strcpy(actual->nombre, nombre);

  werase(win);
  wrefresh(win);
  delwin(win);
  clear();
  refresh();
}
