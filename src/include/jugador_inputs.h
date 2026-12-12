#ifndef _JUGADOR_INPUTS_H
#define _JUGADOR_INPUTS_H
#include "layout.h"
#include "jugador.h"
#include <ncurses.h>

WINDOW *ventana_valores(Layout *L);
int ing_resp(WINDOW *win_vals, int v1, int v2);
void registrarse(Jugador *actual);

#endif