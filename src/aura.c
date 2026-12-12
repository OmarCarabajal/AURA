/* AURA Aprende Usando Respuesta y Acierto 
Fichero: aura.c
Autor: Omar Carabajal (c) 
Fecha: 26/06/2018
Última modificación : 12/12/26 00:01

Este programa es software libre: puedes redistribuirlo y/o modificarlo 
bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
o (a tu elección) cualquier versión posterior publicada por la 
Free Software Foundation.
Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
consulta el archivo LICENSE incluido en la raíz del proyecto o visita
<https://gnu.org>. */

#include "farmeo.h"
#include "jugador.h"
#include "layout.h"
#include "menu.h"
#include "mayor_aura.h"
#include "sonido_colores.h"
#include "jugador_inputs.h"
#include <stdlib.h>
#include <locale.h>
#include <signal.h>

int main()
{
  WINDOW *casilleros_panel[10][10];
  WINDOW *win_vals, *win_inst, *win_mayorp;
  int c, i, k, filas, columnas;
  int valx = 1, valy = 1;
  int v1 = 0, v2 = 0;
  int o1, o2;
  int bien;
  int porc_actual = 0;
  int porc_mayor = 0;
  int y_msg, x_msg;
  int hay_lugar;
  int respuesta;
  int es_xterm;
  int casilla_usada[10][10] = {0};
  int sonido_on = 0;

  setlocale(LC_ALL, "");
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  init_colors();

  Jugador actual = {0};
  registrarse(&actual);
  actual.puntos    = 0;
  actual.intentos  = 0;
  actual.aciertos  = 0;
  actual.fallidos  = 0;
  actual.repetidos = 0;

  Jugador mayor = {0};
  cargar_mayor_aura(&mayor);
  es_xterm = (getenv("XTERM_VERSION") != NULL);

  getmaxyx(stdscr, filas, columnas);
  Layout L = calcular_layout(filas, columnas);

  /* si el tablero empieza muy a la izquierda, no hay lugar para la ventana */
  hay_lugar = (L.tablero_x >= 28);

  dibujar_panel_central(casilleros_panel, &L);
  dibujar_X(&L);

  win_vals   = ventana_valores(&L);
  win_inst   = ventana_instrucciones(&L);
  win_mayorp = NULL;
  
  if (!es_xterm && hay_lugar) {
    win_mayorp = ventana_mayor_aura(&L, &mayor);
  }

  wnoutrefresh(stdscr);
  wnoutrefresh(win_vals);
  if (win_inst) wnoutrefresh(win_inst);
  if (win_mayorp) wnoutrefresh(win_mayorp);
  doupdate();

  signal(SIGCHLD, SIG_IGN); 

  while (1) {         /* jugar de nuevo */
    /* resetea el juego, sin pedir el nombre de nuevo */
    actual.puntos    = 0;
    actual.intentos  = 0;
    actual.aciertos  = 0;
    actual.fallidos  = 0;
    actual.repetidos = 0;
  
    for (i = 0; i < 10; i++) {
      for (k = 0; k < 10; k++) {
        casilla_usada[i][k] = 0;
        WINDOW *cas = casilleros_panel[i][k];
        wbkgd(cas, COLOR_PAIR(0));
        werase(cas);
        box(cas, 0, 0);
        wnoutrefresh(cas);
      }
    }

    doupdate();
  
    dibujar_panel_central(casilleros_panel, &L);
    dibujar_X(&L);

    /* loop del juego, ahora sí */
    while (actual.intentos < 101) {
      barra_mostrar_aura(&L, columnas, &mayor, &actual, sonido_on);
      doupdate();
  
      menu(&L, win_vals, &valx, &valy, &v1, &v2, &o1, &o2, &sonido_on, &mayor, &actual, columnas);
  
      for (i = 0; i < 10; i++)
        for (k = 0; k < 10; k++)
          wnoutrefresh(casilleros_panel[i][k]);
      doupdate();
  
      /* ya se jugó esa casilla */
      if (casilla_usada[v2 - 1][v1 - 1]) {
        reproducir_sonido("assets/sonidos/repe.ogg", sonido_on);
        actual.repetidos++;
      
        y_msg = L.tablero_y + L.tablero_alto + 1;
        x_msg = L.tablero_x + L.tablero_ancho / 2 - 12;
        if (x_msg < 0) x_msg = 0;
      
        move(y_msg, 0);
        clrtoeol();
        mvprintw(y_msg, x_msg, "Ya jugaste %d x %d, elegí otra!", o1, o2);
        refresh();
        getch();
      
        move(y_msg, 0);
        clrtoeol();
        refresh();
      
        continue;
      }
  
      respuesta = ing_resp(win_vals, o1, o2);
  
      bien = (respuesta == v1 * v2);
      if (bien) {
        reproducir_sonido("assets/sonidos/correcto.ogg", sonido_on);
        actual.puntos += 10;
        actual.aciertos++;
      } else {
        reproducir_sonido("assets/sonidos/fail.ogg", sonido_on);
        actual.fallidos++;
      }
      actual.intentos++;
  
      if (actual.intentos > 0)
        porc_actual = actual.aciertos * 100 / actual.intentos;
      
      if (mayor.intentos > 0)
        porc_mayor = mayor.aciertos * 100 / mayor.intentos;
      
      /* solo puede ser mejor si jugó por lo menos 20 */
      if (actual.intentos >= 13) {
        if (porc_actual > porc_mayor ||
           (porc_actual == porc_mayor && actual.puntos > mayor.puntos)) {
          mayor = actual;
          guardar_mayor_aura(&mayor);
        }
      }
  
      pintar_casilla(&L, casilleros_panel, v1, v2, bien);
      casilla_usada[v2 - 1][v1 - 1] = 1;
    }

    y_msg = L.tablero_y + L.tablero_alto + 1;
    x_msg = L.tablero_x + L.tablero_ancho / 2 - 14;
    if (x_msg < 0) x_msg = 0;
    
    move(y_msg, 0);
    clrtoeol();
    mvprintw(y_msg, x_msg, "¿Jugas otra vez? (s/n)");
    refresh();
    
    c = getch();
    if (c != 's' && c != 'S')
      break;            /* no, chau */
    
    move(y_msg, 0);
    clrtoeol();
    refresh();
  }

  endwin();
  return 0;
 }