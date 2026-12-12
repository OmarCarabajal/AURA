#ifndef _DIBUJAR_PANEL_H_
#define _DIBUJAR_PANEL_H_
#include <ncurses.h>

typedef struct {
  int tablero_x, tablero_y;
  int tablero_ancho, tablero_alto;
  int celda_ancho, celda_alto;
  int valores_x, valores_y;
  int mostrar_instrucciones;
  int instrucciones_x, instrucciones_y;
  int instrucciones_ancho, instrucciones_alto;
  int modo;
} Layout;

Layout calcular_layout(int filas, int columnas);
void dibujar_panel_central(WINDOW *casilleros_panel[10][10], Layout *L);
void dibujar_X(Layout *L);

#endif