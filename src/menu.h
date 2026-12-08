#ifndef PROYECTOFINAL_HGNC_MENU_H
#define PROYECTOFINAL_HGNC_MENU_H

#include <raylib.h>

typedef enum EstadoMenu
{
    MENU_PRINCIPAL,
    MENU_CINEMATICA,
    MENU_JUGANDO,
    MENU_FINAL,
    MENU_SALIR
}EstadoMenu;

typedef struct GotaSangre
{
    float x;
    float y;
    float longitud;
    float velocidad;
    bool activa;
}GotaSangre;

void InicializarGotas(float posicionX, float alturaTitulo);
void InicializarMenu();
void ActualizarMenu();
void ActualizarGotas();
void DibujarGotas();
EstadoMenu ObtenerEstadoMenu();
void DibujarFondoMenu();
void DibujarMenu();
void LiberarMenu();
void ReiniciarMenu();
#endif