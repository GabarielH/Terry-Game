#include "escenario.h"
#include "rlgl.h"
#include "raymath.h"
#include <stdlib.h>


void InicializaEscenario(Escenario *escenario)
{
    escenario->cabezaArbol = NULL;
    escenario->entradaCerrada = false;

    Mesh mallaSuelo = GenMeshPlane(110.0f, 180.0f, 1, 1);
    for(int i = 0; i < 8; i++)
        mallaSuelo.texcoords[i] *= 28.0f;

    //Carretera
    Mesh mallaCarretera = GenMeshPlane(12.0f, 110.0f, 1, 1);
    for(int i = 0; i < 8; i += 2)
        mallaCarretera.texcoords[i+1] *= 9.16f;

    //Conversion de malla a model
    escenario->modeloSuelo = LoadModelFromMesh(mallaSuelo);
    escenario->modeloCarretera = LoadModelFromMesh(mallaCarretera);

    //Carga de suelo
    Texture2D texSuelo = LoadTexture("../assets/texturas/suelo_bosque.png");
    GenTextureMipmaps(&texSuelo);
    SetTextureFilter(texSuelo, TEXTURE_FILTER_TRILINEAR);   //Interpola pixeles cercanos y lejanos
    SetTextureWrap(texSuelo, TEXTURE_WRAP_REPEAT);
    escenario->modeloSuelo.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texSuelo;

    //Carga de carretera
    Texture2D textCarretera = LoadTexture("../assets/texturas/road.png");
    GenTextureMipmaps(&textCarretera);
    SetTextureFilter(textCarretera, TEXTURE_FILTER_TRILINEAR);
    SetTextureWrap(textCarretera, TEXTURE_WRAP_REPEAT);
    escenario->modeloCarretera.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = textCarretera;

    //Carga de Modelos
    escenario->modeloArbol = LoadModel("../assets/modelos/Tree.glb");
    escenario->modeloCarro = LoadModel("../assets/modelos/Truck.glb");

    //Para enderezar el carro
    Matrix rotX = MatrixRotateX(-90.0f * DEG2RAD);
    Matrix rotY = MatrixRotateY(-90.0f * DEG2RAD);
    escenario->modeloCarro.transform = MatrixMultiply(rotX, rotY);

    //Pasillo de entrada
    for(float z = 40.0f; z >= 0.0f; z -= 3.2f)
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

    //Cierre frontal de la salida del tunel
    for(float x = -40.0f; x <= 40.0f; x += 4.5f)
    {
        //Permite dejar libre el pasillo
        if(x > -3.8f && x < 3.8f)
            continue;

        float zFrente = 0.2f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){x, 0, zFrente}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);
    }

    //Paredes laterales del bosque
    for(float z = -1.8f; z >= -75.0f; z -= 2.5f)
    {
        float xIzq = -40.0f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){xIzq, 0.0f, z}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);

        float xDer = 40.0f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){xDer, 0.0f, z}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);
    }

    //Pared de fondo del boque
    for(float x = -38.0f; x <= 38.0f; x += 1.8f)
    {
        float zFondo = -75.0f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){x, 0.0f, zFondo}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);
    }

    //Arboles interiores del bosque
    for(float xBase = -30.0f; xBase <= 30.0f; xBase += 8.5f)
        for(float zBase = -8.0f; zBase >= -68.0f; zBase -= 8.5f)
        {
            float xPos = xBase + Aleatorio(-3.0f, 3.0f);
            float zPos = zBase + Aleatorio(-3.0f, 3.0f);

            //Evita tapar la salida del tunel
            if(xPos > -4.5f && xPos < 4.5f && zPos > -10.0f)
                continue;

            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }

    //Orilla densa de los bosques laterales
    for(float xBase = -53.0f; xBase <= 53.0f; xBase += 3.2f)
        for(float zBase = 35.0f; zBase <= 41.0f; zBase += 3.2f)
        {
            if(xBase > -4.0f && xBase < 4.0f)
                continue;

            float xPos = xBase + Aleatorio(-1.0f, 1.0f);
            float zPos = zBase + Aleatorio(-1.0f, 1.0f);

            if((xPos > -4.0f && xPos < 4.0f) || zPos > 41.8f)
                continue;

            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }

    //Fondo de los bosques laterales
    for(float xBase = -53.0f; xBase <= 53.0f; xBase += 6.5f)
        for(float zBase = 3.5f; zBase <= 33.0f; zBase += 6.5f)
        {
            if(xBase > -4.5f && xBase < 4.5f)
                continue;

            float xPos = xBase + Aleatorio(-1.5f, 1.5f);
            float zPos = zBase + Aleatorio(-1.5f, 1.5f);

            if((xPos > -4.0f && xPos < 4.0f) || zPos < 1.0f)
                continue;

            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }

    //Orilla densa del bosque trasero
    for(float xBase = -53.0f; xBase <= 53.0f; xBase += 3.2f)
        for(float zBase = 56.0f; zBase <= 62.0f; zBase += 3.2f)
        {
            float xPos = xBase + Aleatorio(-1.0f, 1.0f);
            float zPos = zBase + Aleatorio(-1.0f, 1.0f);

            if(zPos < 55.8f)
                continue;

            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }

    //Fondo del bosque trasero
    for(float xBase = -53.0f; xBase <= 53.0f; xBase += 6.5f)
        for(float zBase = 62.0f; zBase <= 88.0f; zBase += 6.5f)
        {
            float xPos = xBase + Aleatorio(-1.5f, 1.5f);
            float zPos = zBase + Aleatorio(-1.5f, 1.5f);

            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }
}

void DibujarEscenario(Escenario *escenario, Vector3 posCamara)
{
    //Radio de vision de 60 metros
    float distMaxSq = 60.0f * 60.0f;
    Vector3 posCarro = {10.5f, 0.02f, 44.5f};
    Vector3 escalaCarro = {100.0f, 100.0f, 100.0f};

    //Colores
    Color tinteTerrorArbol = {100, 110, 120, 255};
    Color tinteCarro = { 140, 150, 165, 255};

    float dx = posCarro.x - posCamara.x;
    float dz = posCarro.z - posCamara.z;

    if((dx * dx + dz * dz) <= distMaxSq)
        DrawModelEx(escenario->modeloCarro, posCarro, (Vector3){ 0.0f, 1.0f, 0.0f }, 0.0f, escalaCarro, tinteCarro);

    //Dibujamos el suelo en 0,0,0 escala 1
    DrawModel(escenario->modeloSuelo, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
    DrawModelEx(escenario->modeloCarretera, (Vector3){ 0.0f, 0.02f, 48.0f }, (Vector3){ 0.0f, 1.0f, 0.0f }, 90.0f, (Vector3){ 1.0f, 1.0f, 1.0f }, WHITE);
    Arbol *arbol = escenario->cabezaArbol;

    while(arbol != NULL)
    {
        dx = arbol->posicion.x - posCamara.x;
        dz = arbol->posicion.z - posCamara.z;
        if((dx * dx + dz * dz) <= distMaxSq)
        {
            Vector3 escalaVec = {arbol->escala, arbol->escala, arbol->escala};
            DrawModelEx(escenario->modeloArbol, arbol->posicion, (Vector3){ 0.0f, 1.0f, 0.0f }, arbol->rotacion, escalaVec, tinteTerrorArbol);
        }
        arbol = arbol->sig;
    }
}

void LiberarEscenario(Escenario *escenario)
{
    UnloadModel(escenario->modeloSuelo);
    UnloadModel(escenario->modeloArbol);
    UnloadModel(escenario->modeloCarretera);
    UnloadModel(escenario->modeloCarro);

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

void Colisiones(Escenario *escenario, Camera *camara, Vector3 posAnterior) {
    //Paredes invisibles laterales del punto de aparición
    if(camara->position.z >= 42.5f && camara->position.z <= 54.0f)
        if(camara->position.x < -13 || camara->position.x > 13)
        {
            float deltaX = camara->position.x - posAnterior.x;
            camara->position.x = posAnterior.x;
            camara->target.x -= deltaX;
        }

    //Pared trasera del punto de aparición
    if(camara->position.z > 54.0f)
    {
        float deltaZ = camara->position.z - posAnterior.z;
        camara->position.z = posAnterior.z;
        camara->target.z -= deltaZ;
    }

    //Paredes laterales pegadas al tunel
    float bordeTunelX = 2.4f;
    if(posAnterior.z < 43.0f && posAnterior.z > 36.5f && camara->position.z < posAnterior.z)
        if(camara->position.x < -bordeTunelX || camara->position.x > bordeTunelX)
        {
            float deltaZ = camara->position.z - posAnterior.z;
            camara->position.z = posAnterior.z;
            camara->target.z -= deltaZ;
        }

    //Paredes verticales del tunel
    float paredTunelX = 2.4f;
    if(camara->position.z <= 42.5f && camara->position.z >= 1.8f)
    {
        float x = Clamp(camara->position.x, -paredTunelX, paredTunelX);
        float deltaX = x - camara->position.x;

        camara->position.x += deltaX;
        camara->target.x += deltaX;
    }
}

//Fucnión para generar aleatoriedad en los arboles
static float Aleatorio(float min, float max)
{
    float escala = (float)rand() / (float)RAND_MAX;
    return min + escala * (max - min);
}