#ifndef _DEFINIR_JUGADOR_H_
#define _DEFINIR_JUGADOR_H_

typedef struct {
  char nombre[32];
  int puntos;
  int intentos;
  int aciertos;
  int fallidos;
  int repetidos;
} Jugador;

int cargar_mayor_aura(Jugador *mayor);
void guardar_mayor_aura(Jugador *mayor);
void registrarse(Jugador *actual);

#endif