#ifndef _FARMEO_H_
#define _FARMEO_H_
#include "layout.h"
#include "jugador.h"
#include <ncurses.h>

WINDOW *ventana_instrucciones(Layout *L);
void pintar_casilla(Layout *L, WINDOW *casilleros_panel[10][10], int v1, int v2, int bien);
void barra_mostrar_aura(Layout *L, int columnas, Jugador *mayor, Jugador *actual, int sonido_on);
void dibujar_mayor_aura(WINDOW *win, Jugador *mayor);
WINDOW *ventana_mayor_aura(Layout *L, Jugador *mayor);

#endif