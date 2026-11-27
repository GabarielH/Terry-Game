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
    bool entradaCerrada;
}Escenario;


void InicializaEscenario(Escenario *escenario);
void DibujarEscenario(Escenario *escenario);
void LiberarEscenario(Escenario *escenario);
static Arbol *CrearArbol(void);
static void AgregarArbol(Escenario *escenario, Vector3 posicion, float escala, float rotacion, float radio);
static float Aleatorio(float min, float max);

#endif