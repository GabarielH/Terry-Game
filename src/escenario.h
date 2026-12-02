#ifndef PROYECTOFINAL_HGNC_ESCENARIO_H
#define PROYECTOFINAL_HGNC_ESCENARIO_H

#include <raylib.h>

//Nodo individual de la lista de Arboles
typedef struct Arbol
{
    Vector3 posicion;
    float escala;
    float rotacion;
    float radio;
    struct Arbol *sig;
}Arbol;

//Estructura que contiene todo
typedef struct Escenario
{
    Arbol *cabezaArbol;
    Model modeloSuelo;
    Model modeloArbol;
    Model modeloCarretera;
    Model modeloCarro;
    bool entradaCerrada;
}Escenario;


void InicializaEscenario(Escenario *escenario);
void DibujarEscenario(Escenario *escenario, Vector3 posCamara);
void LiberarEscenario(Escenario *escenario);
static Arbol *CrearArbol(void);
static void AgregarArbol(Escenario *escenario, Vector3 posicion, float escala, float rotacion, float radio);
static void AgregarCerca(Escenario *escenario, Vector3 posicion, float escala, float rotacion, float ancho);
void Colisiones(Escenario *escenario, Camera *camara, Vector3 posAnterior);
static float Aleatorio(float min, float max);

#endif