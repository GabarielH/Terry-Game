#ifndef PROYECTOFINAL_HGNC_FINAL_H
#define PROYECTOFINAL_HGNC_FINAL_H

#include <raylib.h>

typedef enum TipoFinal
{
    FINAL_MUERTE,
    FINAL_ESCAPE,
    FINAL_TOTAL
}TipoFinal;

typedef struct PantallaFinal
{
    Texture2D periodicos[FINAL_TOTAL];
    Music musica;
    TipoFinal tipo;
    float duracion;
    float tiempo;
    float alpha;
}PantallaFinal;

void InicializarFinal(PantallaFinal *fin);
void IniciarFinal(PantallaFinal *fin, TipoFinal tipo);
bool ActualizarFinal(PantallaFinal *fin, float dt);
void DibujarFinal(const PantallaFinal *fin);
void LiberarFinal(PantallaFinal *fin);
#endif