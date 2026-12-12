#ifndef _MENU_H
#define _MENU_H
#include "layout.h"
#include "jugador.h"

int menu(Layout *L, WINDOW *win_vals, int *valx, int *valy, int *v1, int *v2, int *o1,
  int *o2, int *sonido_on, Jugador *mayor, Jugador *actual, int columnas);

#endif