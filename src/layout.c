/* AURA Aprende Usando Respuesta y Acierto 
Fichero: layout.c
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

#include "layout.h"
#include <ncurses.h>

Layout calcular_layout(int filas, int columnas)
{
  Layout L;
  int max_tablero_x;

  L.mostrar_instrucciones = 0;

  if (filas >= 40) {
    L.celda_ancho = 6; L.celda_alto = 3; L.modo = 2;
  }
  else if (filas >= 28) {
    L.celda_ancho = 6; L.celda_alto = 2; L.modo = 1;
  }
  else {
    L.celda_ancho = 5; L.celda_alto = 2; L.modo = 0;
  }

  L.tablero_ancho = 10 * L.celda_ancho;
  L.tablero_alto  = 10 * L.celda_alto;
  
  /* XY del tablero central */
  L.tablero_y = 2 + (filas - L.tablero_alto - 4) / 2;
  if (L.tablero_y < 2) L.tablero_y = 2;

  L.tablero_x = (columnas - L.tablero_ancho) / 2;
  if (L.tablero_x < 0) L.tablero_x = 0;

  /* ventana instrucciones se muestra si entra */
  if (columnas >= 140 && filas >= 35) {
    L.mostrar_instrucciones = 1;
    L.instrucciones_ancho = 38;
    L.instrucciones_alto = 33;
    L.instrucciones_x = columnas - L.instrucciones_ancho - 2;
    L.instrucciones_y = L.tablero_y;

    max_tablero_x = L.instrucciones_x - L.tablero_ancho - 18;
    if (L.tablero_x > max_tablero_x) {
      L.tablero_x = max_tablero_x;
      if (L.tablero_x < 0) L.tablero_x = 0;
    }
  }

  /* XY ventana valores  */
  L.valores_x = L.tablero_x + L.tablero_ancho + 1;
  L.valores_y = L.tablero_y - L.celda_alto - 1;
  L.instrucciones_y = L.tablero_y - L.celda_alto;

  return L;
}

/* Dibuja el tablero */
void dibujar_panel_central(WINDOW *casilleros_panel[10][10], Layout *L)
{
  int i, k;
  int y, x;

  for (i = 0; i < 10; i++) {
    for (k = 0; k < 10; k++) {
      y = L->tablero_y + i * L->celda_alto;
      x = L->tablero_x + k * L->celda_ancho;

      casilleros_panel[i][k] = subwin(stdscr, L->celda_alto, L->celda_ancho, y, x);
      if (!casilleros_panel[i][k]) continue;
      box(casilleros_panel[i][k], 0, 0);
      wnoutrefresh(casilleros_panel[i][k]);
    }
  }
  doupdate();
}

/* la X de la esquina */
void dibujar_X(Layout *L)
{
  int x = L->tablero_x - L->celda_ancho;
  int y = L->tablero_y - L->celda_alto;

  WINDOW *casilleroX = subwin(stdscr, L->celda_alto, L->celda_ancho, y, x);
  box(casilleroX, 0, 0);
  wbkgd(casilleroX, COLOR_PAIR(3) | A_BOLD);       /* fondo blanco letras negras */
  mvwprintw(casilleroX, 1, 2, "X");
  wnoutrefresh(casilleroX);
  doupdate();
}