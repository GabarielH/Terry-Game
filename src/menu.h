#ifndef PROYECTOFINAL_HGNC_MENU_H
#define PROYECTOFINAL_HGNC_MENU_H

#include <raylib.h>

typedef enum EstadoMenu
{
    MENU_PRINCIPAL,
    MENU_JUGANDO,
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


void InicializarMenu();
void ActualizarMenu();
EstadoMenu ObtenerEstadoMenu();
static void DibujarFondoMenu();
void DibujarMenu();
void LiberarMenu();

#endif