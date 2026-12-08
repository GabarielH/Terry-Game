#ifndef PROYECTOFINAL_HGNC_CINEMATICA_H
#define PROYECTOFINAL_HGNC_CINEMATICA_H

#include <raylib.h>

typedef struct NodoEscena
{
    Texture2D periodico;
    Sound audio;
    const char *subtitulo;
    float escala;
    Vector2 posicion;
    float duracion;
    struct NodoEscena *sig;
}NodoEscena;

typedef struct Escena
{
    NodoEscena *frente;
    NodoEscena *final;
    NodoEscena *actual;
    float tiempoCorrido;
    float alpha;
    bool pausa;
    bool audioInicio;
    Music musicaFondo;
    bool iniciada;
}Escena;

NodoEscena *CrearNodoEscena();
void EncolarEscena(Escena *esc, const char *rutaPeriodico, const char *rutaAudio, const char *rutaSubtitulo, float escala,
    Vector2 posicion, float duracion);
void DesencolarEscena(Escena *esc);
void LiberarCinematica(Escena *esc);
void InicializarCinematica(Escena *esc);
bool ActualizarCinematica(Escena *esc, float dt);
void DibujarCinematica(Escena *esc);

#endif