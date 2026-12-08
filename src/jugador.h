#ifndef PROYECTOFINAL_HGNC_JUGADOR_H
#define PROYECTOFINAL_HGNC_JUGADOR_H

#define MUERTES 3

#include <raylib.h>

typedef struct Jugador
{
    Camera camara;
    float vida;
    float vidaMaxima;
    float velocidad;
    bool vivo;
    int estadoMuerte;
    float alpha;
    Sound sonidoCaminar;
    int muertes;
} Jugador;

void InicializarJugador(Jugador *jug);
void ActualizarJugador(Jugador *jug, float dt);
void RecibirDaJugador(Jugador *jug, float cantidad);
void DibujarHUDJugador(const Jugador *jug);
void Reaparecer(Jugador *jug, float x, float z);
void Fundidor(Jugador *jug, float dt);
void Curar(Jugador *jug, float cantidad);
void LiberarJugador(Jugador *jugador);

#endif