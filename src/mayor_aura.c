/* AURA Aprende Usando Respuesta y Acierto 
Fichero: mayor_aura_data.c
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

#include "mayor_aura.h"
#include <stdio.h>
#include <string.h>

int cargar_mayor_aura(Jugador *mayor)
{
  FILE *f = fopen("mayor_aura.txt", "r");
  if (!f) {
    strcpy(mayor->nombre, "N.N");
    mayor->puntos    = 0;
    mayor->intentos  = 0;
    mayor->aciertos  = 0;
    mayor->fallidos  = 0;
    mayor->repetidos = 0;
    return 0;
  }

  fgets(mayor->nombre, 32, f);
  mayor->nombre[strcspn(mayor->nombre, "\n")] = 0;

  fscanf(f, "%d", &mayor->puntos);
  fscanf(f, "%d", &mayor->intentos);
  fscanf(f, "%d", &mayor->aciertos);
  fscanf(f, "%d", &mayor->fallidos);
  fscanf(f, "%d", &mayor->repetidos);
  fclose(f);
  return 1;
}

/* guarda el mayor aura en el archivo */
void guardar_mayor_aura(Jugador *mayor)
{
  FILE *f = fopen("mayor_aura.txt", "w");
  if (!f) return;

  fprintf(f, "%s\n", mayor->nombre);
  fprintf(f, "%d\n", mayor->puntos);
  fprintf(f, "%d\n", mayor->intentos);
  fprintf(f, "%d\n", mayor->aciertos);
  fprintf(f, "%d\n", mayor->fallidos);
  fprintf(f, "%d\n", mayor->repetidos);
  fclose(f);
}
