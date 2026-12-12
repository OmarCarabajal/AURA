/* AURA Aprende Usando Respuesta y Acierto 
Fichero: farmeo.c
Autor: Omar Carabajal (c) 
Fecha: 2018
Última modificación : 12/12/26 00:58

Este programa es software libre: puedes redistribuirlo y/o modificarlo 
bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
o (a tu elección) cualquier versión posterior publicada por la 
Free Software Foundation.
Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
consulta el archivo LICENSE incluido en la raíz del proyecto o visita
<https://gnu.org>. */

#include "farmeo.h"
#include <ncurses.h>
#include <stdio.h>
#include <string.h>

/* dibuja la ventana instrucciones */
WINDOW *ventana_instrucciones(Layout *L)
{
  if (!L->mostrar_instrucciones) return NULL;

  WINDOW *instrucciones = subwin(stdscr, L->instrucciones_alto, L->instrucciones_ancho,
                                  L->instrucciones_y, L->instrucciones_x);
  box(instrucciones, 0, 0);

  wmove(instrucciones, 3,2);
  wprintw(instrucciones, "%s", "¿ C O M O   J U G A R ?");

  wmove(instrucciones, 7,2);
  wprintw(instrucciones, "%s", "> Presione s para activar");
  wmove(instrucciones, 8,4);
  wprintw(instrucciones, "%s", "desactivar el sonido");

  wmove(instrucciones, 11,2);
  wprintw(instrucciones, "%s", "> Use las flechas o números");
  wmove(instrucciones, 12,4);
  wprintw(instrucciones, "%s", "para elegir");

  wmove(instrucciones, 15, 2);
  wprintw(instrucciones, "%s", "> presione Enter para confirmar");

  wmove(instrucciones, 18, 2);
  wprintw(instrucciones, "%s", "> Introduzca el resultado");
  wmove(instrucciones, 19, 4);
  wprintw(instrucciones, "%s", "presione Enter");

  wmove(instrucciones, 22, 2);
  wprintw(instrucciones, "%s", "> Pulse Esc para salir");
  
  wmove(instrucciones, 28, (L->instrucciones_ancho - strlen("A   U   R   A")) / 2);
  wattron(instrucciones, A_BOLD);
  wprintw(instrucciones, "%s", "A   U   R   A");
  wattroff(instrucciones, A_BOLD);

  wnoutrefresh(instrucciones);
  return instrucciones;
}

/* pinta la casilla de iuntersección */
void pintar_casilla(Layout *L, WINDOW *casilleros_panel[10][10], int v1, int v2, int bien)
{
  (void)L;
  int fila = v2 - 1;
  int col  = v1 - 1;
  WINDOW *cas = casilleros_panel[fila][col];
  int resultado = v1 * v2;

  werase(cas);
  box(cas, 0, 0);

  if (bien) {
    wbkgd(cas, COLOR_PAIR(1) | A_BOLD);               /* correcto = verde */

    if (resultado == 100)
      mvwprintw(cas, 1, 1, "%2d", resultado);
    else if (resultado >= 10)
      mvwprintw(cas, 1, 2, "%2d", resultado);
    else
      mvwprintw(cas, 1, 1, "%2d", resultado);
  }
  else {
    wbkgd(cas, COLOR_PAIR(2) | A_BOLD);               /* mal = rojo */

    if (resultado == 100)
      mvwprintw(cas, 1, 1, "%2d", resultado);
    if (resultado >= 10)
      mvwprintw(cas, 1, 2, "%2d", resultado);
    else
      mvwprintw(cas, 1, 1, "%2d", resultado);
  }

  wnoutrefresh(cas);
  doupdate();
}

void barra_mostrar_aura(Layout *L, int columnas, Jugador *mayor, Jugador *actual, int sonido_on)
{
  (void)columnas;
  int porc = 0;
  char tmp[128];

  if (actual->intentos > 0)
    porc = actual->aciertos * 100 / actual->intentos;

  move(1, 0);
  clrtoeol();

  int x = L->tablero_x - L->celda_ancho - 1;
  if (x < 0) x = 0;  

  snprintf(tmp, sizeof(tmp), "Mayor Aura: ");
  mvprintw(1, x, "%s", tmp);
  x += strlen(tmp);

  attron(A_BOLD | COLOR_PAIR(5));
  snprintf(tmp, sizeof(tmp), "%s  ", mayor->nombre);
  mvprintw(1, x, "%s", tmp);
  x += strlen(tmp);
  attroff(A_BOLD | COLOR_PAIR(5));

  snprintf(tmp, sizeof(tmp), "Participante: ");
  mvprintw(1, x, "%s", tmp);
  x += strlen(tmp);

  attron(A_BOLD | COLOR_PAIR(6));
  snprintf(tmp, sizeof(tmp), "%s  ", actual->nombre);
  mvprintw(1, x, "%s", tmp);
  x += strlen(tmp);
  attroff(A_BOLD | COLOR_PAIR(6));

  snprintf(tmp, sizeof(tmp), "||  Intentos: %d  Aciertos: %d  Fallidos: %d  %% Aciertos: %d  ||  ", 
           actual->intentos, actual->aciertos, actual->fallidos, porc);
  mvprintw(1, x, "%s", tmp);
  x += strlen(tmp);

  if (sonido_on)
    attron(A_BOLD | COLOR_PAIR(6));
  else
    attron(A_BOLD | COLOR_PAIR(8));
  snprintf(tmp, sizeof(tmp), "Sonido %s", sonido_on ? "Si" : "No");
  mvprintw(1, x, "%s", tmp);
  if (sonido_on)
    attroff(A_BOLD | COLOR_PAIR(6));
  else
    attroff(A_BOLD | COLOR_PAIR(8));

  wnoutrefresh(stdscr);
}

void dibujar_mayor_aura(WINDOW *win, Jugador *mayor)
{
  werase(win);
  int valor_x = 14;
  int porc;
  int y = 0;

  mvwprintw(win, y, 2, "Mayor Aura:");
  wattron(win, A_BOLD | COLOR_PAIR(5));
  mvwprintw(win, y, valor_x, "%s", mayor->nombre);
  wattroff(win, A_BOLD | COLOR_PAIR(5));
  y += 2;

  mvwprintw(win, y, 2, "Puntos:");
  mvwprintw(win, y, valor_x, "%d", mayor->puntos);
  y += 2;

  mvwprintw(win, y, 2, "Intentos:");
  mvwprintw(win, y, valor_x, "%d", mayor->intentos);
  y += 2;

  mvwprintw(win, y, 2, "Aciertos:");
  mvwprintw(win, y, valor_x, "%d", mayor->aciertos);
  y += 2;

  mvwprintw(win, y, 2, "Fallidos:");
  mvwprintw(win, y, valor_x, "%d", mayor->fallidos);
  y += 2;

  mvwprintw(win, y, 2, "Repetidos:");
  mvwprintw(win, y, valor_x, "%d", mayor->repetidos);
  y += 2;

  porc = 0;
  if (mayor->intentos > 0)
    porc = mayor->aciertos * 100 / mayor->intentos;
  mvwprintw(win, y, 2, "Aciertos %%:");
  mvwprintw(win, y, valor_x, "%d", porc);

  wnoutrefresh(win);
}

WINDOW *ventana_mayor_aura(Layout *L, Jugador *mayor)
{
  WINDOW *win = subwin(stdscr, 16, 24, L->tablero_alto, 2);
  dibujar_mayor_aura(win, mayor);
  return win;
}