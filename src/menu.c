/* AURA Aprende Usando Respuesta y Acierto 
Fichero: menu.c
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

#include "menu.h"
#include "farmeo.h"
#include "sonido_colores.h"
#include <ncurses.h>
#include <stdlib.h>

int menu(Layout *L, WINDOW *win_vals, int *valx, int *valy, int *v1, int *v2, int *o1,
  int *o2, int *sonido_on, Jugador *mayor, Jugador *actual, int columnas)
{
  WINDOW *cas_h[10];
  WINDOW *cas_v[10];
  int i, op;
  int X, Y;
  int elegido;
  int enter = 0;
  int ultimo_eje = 0;
  int v1_eje = -1;
  int v2_eje = -1;
  int tmp1 = 0;
  int tmp2 = 0;
  int xh, yh, xv, yv;

  for (i = 0; i < 10; i++) {
    /* menu X */
    xh = L->tablero_x + i * L->celda_ancho;
    yh = L->tablero_y - L->celda_alto;
    cas_h[i] = newwin(L->celda_alto, L->celda_ancho, yh, xh);
    if (cas_h[i]) box(cas_h[i], 0, 0);

    /* menu Y */
    xv = L->tablero_x - L->celda_ancho;
    yv = L->tablero_y + i * L->celda_alto;
    cas_v[i] = newwin(L->celda_alto, L->celda_ancho, yv, xv);
    if (cas_v[i]) box(cas_v[i], 0, 0);
  }

  while (1) {
    for (i = 0; i < 10; i++) {
      /* cursor horizontal */
      if (i + 1 == *valx) {
        wbkgd(cas_h[i], COLOR_PAIR(4) | A_BOLD);
      }
      else {
        wbkgd(cas_h[i], COLOR_PAIR(3));
      }
      werase(cas_h[i]);
      box(cas_h[i], 0, 0);
      mvwprintw(cas_h[i], 1, 2, "%d", i + 1);
      wnoutrefresh(cas_h[i]);
    
      /* cursor vertical */
      if (i + 1 == *valy) {
        wbkgd(cas_v[i], COLOR_PAIR(4) | A_BOLD);
      }
      else {
        wbkgd(cas_v[i], COLOR_PAIR(3));
      }
      werase(cas_v[i]);
      box(cas_v[i], 0, 0);
      mvwprintw(cas_v[i], 1, 2, "%d", i + 1);
      wnoutrefresh(cas_v[i]);
    }

    doupdate();
    op = getch();

    if (op == 27) {
      endwin();
      exit(0);
    }

    if (op == 's' || op == 'S') {
      *sonido_on = 1 - *sonido_on;
    
      if (*sonido_on)
        reproducir_sonido("assets/sonidos/numero.ogg", *sonido_on);
    
      barra_mostrar_aura(L, columnas, mayor, actual, *sonido_on);
      doupdate();
    
      continue;
    }

    if (op == KEY_LEFT) {
      reproducir_sonido("assets/sonidos/flechas.ogg", *sonido_on);
      (*valx)--;
      if (*valx < 1) *valx = 10;
      ultimo_eje = 0;
      continue;
    }

    if (op == KEY_RIGHT) {
      reproducir_sonido("assets/sonidos/flechas.ogg", *sonido_on);
      (*valx)++;
      if (*valx > 10) *valx = 1;
      ultimo_eje = 0;
      continue;
    }

    if (op == KEY_UP) {
      reproducir_sonido("assets/sonidos/flechas.ogg", *sonido_on);
      (*valy)--;
      if (*valy < 1) *valy = 10;
      ultimo_eje = 1;
      continue;
    }

    if (op == KEY_DOWN) {
      reproducir_sonido("assets/sonidos/flechas.ogg", *sonido_on);
      (*valy)++;
      if (*valy > 10) *valy = 1;
      ultimo_eje = 1;
      continue;
    }

    if (op >= '1' && op <= '9') {
      reproducir_sonido("assets/sonidos/numero.ogg", *sonido_on);
      if (ultimo_eje == 0) *valx = op - '0';
      else *valy = op - '0';
      continue;
    }
    
    if (op == '0') {
      reproducir_sonido("assets/sonidos/numero.ogg", *sonido_on);
      if (ultimo_eje == 0) *valx = 10;
      else *valy = 10;
      continue;
    }

    if (op == 10) {
      reproducir_sonido("assets/sonidos/enter.ogg", *sonido_on);
      elegido = (ultimo_eje == 0) ? *valx : *valy;

      if (enter == 0) {
        tmp1 = elegido;
        v1_eje = ultimo_eje;
        enter = 1;
        werase(win_vals);
        mvwprintw(win_vals, 1, 1, "%d x ", tmp1);
        wrefresh(win_vals);
        ultimo_eje = 1 - ultimo_eje;
        continue;
      }
      else {
        tmp2 = elegido;
        v2_eje = ultimo_eje;

        if (v1_eje != v2_eje) {
          if (v1_eje == 0) { X = tmp1; Y = tmp2; }
          else { X = tmp2; Y = tmp1; }
        }
        else {
          if (v1_eje == 0) {
            Y = tmp1;
            X = tmp2;
          }
          else {
            X = tmp1;
            Y = tmp2;
          }
        }

        *v1 = X;
        *v2 = Y;
        *o1 = tmp1;
        *o2 = tmp2;
        
        werase(win_vals);
        mvwprintw(win_vals, 1, 1, "%d x %d = ?", *o1, *o2);
        wrefresh(win_vals);
        break;
      }
    }
  }

  for (i = 0; i < 10; i++) {
    if (cas_h[i]) delwin(cas_h[i]);
    if (cas_v[i]) delwin(cas_v[i]);
  }
  return 1;
}
