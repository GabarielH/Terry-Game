#ifndef PROYECTOFINAL_HGNC_ESCENARIO_H
#define PROYECTOFINAL_HGNC_ESCENARIO_H

#define LINTERNA_ALCANCE   8.0f
#define LINTERNA_COS_EXT   0.94f
#define LINTERNA_COS_INT   0.985f

//Faros del carro
#define FARO_RADIO     0.29f
#define FARO_INICIO    1.00f

//Formacion del haz de luz
#define HAZ_REBANADAS      16
#define HAZ_ANILLOS        8
#define HAZ_SEGMENTOS      20
#define HAZ_DENSIDAD       0.14f
#define HAZ_DIST_REF       5.0f


//Luz de la linterna
#define LINTERNA_COLOR_R      1.00f
#define LINTERNA_COLOR_G      0.80f
#define LINTERNA_COLOR_B      0.45f
#define LINTERNA_INTENSIDAD   6.0f

#define ESCAPE_TUNEL_Z   1.8f

#include <raylib.h>
#include "jugador.h"
#include "cinematica.h"

//Nodo individual de la lista de Arboles
typedef struct Arbol
{
    Vector3 posicion;
    float escala;
    float rotacion;
    float radio;
    struct Arbol *sig;
}Arbol;

typedef struct Terry
{
    Model modelo;
    ModelAnimation *animacion;
    int totalAnimaciones;
    int frameActual;
    int animacionActual;
    Vector3 posicion;
    Vector3 destino;
    float rotacionY;
    float velocidad;
    float escala;
    bool golpeo;
    bool atacando;
    Sound sonidoRisa;
    float tiempoRisa;
}Terry;

typedef struct Kit
{
    Vector3 posicion;
    bool activo;
    float tiempo;

}Kit;

//Estructura que contiene todo
typedef struct Escenario
{
    Arbol *cabezaArbol;
    Model modeloSuelo;
    Model modeloArbol;
    Model modeloCarretera;
    Model modeloCarro;
    Model Kit;
    bool entradaCerrada;
    bool JuegoIniciado;
    bool escape;
    float tiempoRestante;
    Music musicaEscape;
    Music bosque;
    Shader shaderLuz;
    bool linternaOn;
    int linternaActiva;
    int locLinternaPos;
    int locLinternaDir;
    int locCarroActivo;
}Escenario;


void InicializaEscenario(Escenario *escenario);
void DibujarEscenario(Escenario *escenario, Vector3 posCamara);
void LiberarEscenario(Escenario *escenario);
static Arbol *CrearArbol(void);
static void AgregarArbol(Escenario *escenario, Vector3 posicion, float escala, float rotacion, float radio);
static void AgregarCerca(Escenario *escenario, Vector3 posicion, float escala, float rotacion, float ancho);
void Colisiones(Escenario *escenario, Camera *camara, Vector3 posAnterior);
static float Aleatorio(float min, float max);
void InicializarTerry(Terry *terry);
void ActualizarTerry(Terry *terry, float dt, Jugador *jugador);
void DibujarTerry(Terry *terry);
void ColisionTerry(Terry *terry, Escenario *escenario, Camera *posCamara);
void LiberarTerry(Terry *terry);
void ReaparecerJugador(Jugador *jug, Terry *terry, Escenario *esc, float dt);
void InicializarKit(Kit *kit);
void ActualizarKit(Kit *kit, Jugador *jug, float dt);
void DibujarKit(Escenario *esc, Kit *kit);
void DibujarAvisoKit(const Kit *kit, const Jugador *jug);
void Temporizador(Escenario *esc, float dt);
void ActualizarMusicaEscape(Escenario *esc);
void AumentarTiempo(Escenario *esc);
void DibujarContadorBosque(const Escenario *escenario);
void AplicarShaderAModelo(Model *modelo, Shader shader);
void ActualizarIluminacion(Escenario *escenario, const Jugador *jugador);
static float Suavizar(float borde0, float borde1, float x);
static float AtenuacionLinterna(float dist);
void DibujarHazLinterna(const Escenario *escenario, const Jugador *jugador);
void ActualizarAmbienteBosque(Escenario *esc, const Jugador *jug);
void ReiniciarEscenario(Escenario *esc);
void ReiniciarTerry(Terry *terry);
void ReiniciarJuego(Escenario *bosque, Terry *terry, Jugador *jugador, Kit *kit, Escena *cinematica);
bool JugadorEscapo(const Escenario *esc, const Jugador *jug);
#endif