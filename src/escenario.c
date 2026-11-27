#include "escenario.h"
#include <stdlib.h>


void InicializaEscenario(Escenario *escenario)
{
    escenario->cabezaArbol = NULL;
    escenario->entradaCerrada = false;

    Mesh mallaSuelo = GenMeshPlane(80.0f, 115.0f, 1, 1);
    for(int i = 0; i < 8; i++)
        mallaSuelo.texcoords[i] *= 20.0f;

    //Conversion de malla a model
    escenario->modeloSuelo = LoadModelFromMesh(mallaSuelo);

    //Carga del suelo
    Texture2D texSuelo = LoadTexture("../assets/texturas/suelo_bosque.png");
    GenTextureMipmaps(&texSuelo);
    SetTextureFilter(texSuelo, TEXTURE_FILTER_TRILINEAR);   //Interpola pixeles cercanos y lejanos
    SetTextureWrap(texSuelo, TEXTURE_WRAP_REPEAT);
    escenario->modeloSuelo.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texSuelo;

    //Carga de Arbol
    escenario->modeloArbol = LoadModel("../assets/modelos/Tree.glb");
    AgregarArbol(escenario, (Vector3){-3.5f, 0.0f, 25.0f}, 1.0f, 0.0f, 0.8f);
    AgregarArbol(escenario, (Vector3){3.5f, 0.0f, 22.0f}, 1.1f, 120.0f, 0.8f);

    //Pasillo de entrada
    for(float z = 40.0f; z >= 0.0f; z -= 1.6f)
    {
        //Parte izquierda
        float xIzq = -3.0f + Aleatorio(-0.35f, 0.35f);
        float zIzq = z + Aleatorio(-0.25f, 0.25f);
        AgregarArbol(escenario, (Vector3){xIzq, 0.0f, zIzq}, Aleatorio(0.95f, 1.30f), Aleatorio(0.0f, 360.0f), 0.90f);

        //Parte derecha
        float xDer = 3.0f + Aleatorio(-0.35f, 0.35f);
        float zDer = z + Aleatorio(-0.25f, 0.25f);
        AgregarArbol(escenario, (Vector3){xDer, 0.0f, zDer}, Aleatorio(0.95f, 1.30f), Aleatorio(0.0f, 360.0f), 0.90f);
    }

}

void DibujarEscenario(Escenario *escenario)
{
    //Dibujamos el suelo en 0,0,0 escala 1
    DrawModel(escenario->modeloSuelo, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);

    Arbol *arbol = escenario->cabezaArbol;
    while(arbol != NULL)
    {
        Color tinteTerror = {100, 110, 120, 255};
        Vector3 escalaVec = {arbol->escala, arbol->escala, arbol->escala };
        DrawModelEx(escenario->modeloArbol, arbol->posicion, (Vector3){ 0.0f, 1.0f, 0.0f }, arbol->rotacion, escalaVec, tinteTerror);
        arbol = arbol->sig;
    }
}

void LiberarEscenario(Escenario *escenario)
{
    UnloadModel(escenario->modeloSuelo);
    UnloadModel(escenario->modeloArbol);

    Arbol *actual = escenario->cabezaArbol;

    while(actual != NULL)
    {
        Arbol *borrar = actual;
        actual = actual->sig;
        free(borrar);
    }
    escenario->cabezaArbol = NULL;
}

static Arbol *CrearArbol()
{
    Arbol *arbol = (Arbol *)malloc(sizeof(Arbol));
    if(!arbol)
        return NULL;

    arbol->posicion = (Vector3){0.0f, 0.0f, 0.0f};
    arbol->escala = 0.0f;
    arbol->rotacion = 0.0f;
    arbol->radio = 0.0f;

    arbol->sig = NULL;

    return arbol;
}

static void AgregarArbol(Escenario *escenario, Vector3 posicion, float escala, float rotacion, float radio)
{
    Arbol *arbol = CrearArbol();
    if(!arbol)
        return;

    arbol->posicion = posicion;
    arbol->escala = escala;
    arbol->rotacion = rotacion;
    arbol->radio = radio;

    arbol->sig = escenario->cabezaArbol;
    escenario->cabezaArbol = arbol;
}

//Fucnión para generar aleatoriedad en los arboles
static float Aleatorio(float min, float max)
{
    float escala = (float)rand() / (float)RAND_MAX;
    return min + escala * (max - min);
}