#include "escenario.h"
#include "rlgl.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

void InicializaEscenario(Escenario *escenario)
{
    escenario->cabezaArbol = NULL;
    escenario->entradaCerrada = false;
    escenario->JuegoIniciado = false;
    escenario->escape = false;
    escenario->tiempoRestante = 240.0f;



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
    escenario->Kit = LoadModel("../assets/modelos/FirstKit.glb");

    //Carga de audios
    escenario->musicaEscape = LoadMusicStream("../assets/audios/escape.ogg");
    escenario->musicaEscape.looping = true;
    escenario->bosque = LoadMusicStream("../assets/audios/sonido_bosque.ogg");
    escenario->bosque.looping = true;
    SetMusicVolume(escenario->bosque, 0.45f);

    //Para enderezar el carro
    Matrix rotX = MatrixRotateX(-90.0f * DEG2RAD);
    Matrix rotY = MatrixRotateY(-90.0f * DEG2RAD);
    escenario->modeloCarro.transform = MatrixMultiply(rotX, rotY);

    //Para girar el kit
    Matrix rotKit = MatrixRotateX(180.0f * DEG2RAD);
    escenario->Kit.transform = rotKit;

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
        if(x > -3.2f && x < 3.2f)
            continue;

        float zFrente = 0.2f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){x, 0, zFrente}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);
    }

    //Paredes laterales del bosque
    for(float z = -1.8f; z >= -75.0f; z -= 4.5f)
    {
        float xIzq = -40.0f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){xIzq, 0.0f, z}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);

        float xDer = 40.0f + Aleatorio(-0.3f, 0.3f);
        AgregarArbol(escenario, (Vector3){xDer, 0.0f, z}, Aleatorio(1.0f, 1.35f), Aleatorio(0.0f, 360.0f), 0.90f);
    }

    //Pared de fondo del boque
    for(float x = -38.0f; x <= 38.0f; x += 4.5f)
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

    //Bosques exteriores de izquierda y derecha del bosque principal
    for(float zBase = -86.5f; zBase <= -2.5f; zBase += 5.5f)
    {
        //Exterior izquierdo
        for(float xBase = -52.0f; xBase <= -43.0f; xBase += 5.5f)
        {
            float xPos = xBase + Aleatorio(-1.5f, 1.5f);
            float zPos = zBase + Aleatorio(-1.5f, 1.5f);
            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }

        //Exterior derecho
        for(float xBase = 43.0f; xBase <= 52.0f; xBase += 5.5f)
        {
            float xPos = xBase + Aleatorio(-1.5f, 1.5f);
            float zPos = zBase + Aleatorio(-1.5f, 1.5f);
            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }
    }

    //Bosque exterior del fondo
    for(float xBase = -41.0f; xBase <= 41.0f; xBase += 5.5f)
        for(float zBase = -86.5f; zBase <= -78.0f; zBase += 5.5f)
        {
            float xPos = xBase + Aleatorio(-1.5f, 1.5f);
            float zPos = zBase + Aleatorio(-1.5f, 1.5f);
            AgregarArbol(escenario, (Vector3){xPos, 0.0f, zPos}, Aleatorio(0.95f, 1.40f), Aleatorio(0.0f, 360.0f), 0.85f);
        }


    //Cargar Shader de iluminación
    escenario->shaderLuz = LoadShader("../assets/shaders/lighting.vs", "../assets/shaders/lighting.fs");
    escenario->linternaOn = true;

    //Guardar ubicaciones de los uniforms que cambian cada frame
    escenario->linternaActiva = GetShaderLocation(escenario->shaderLuz, "linternaActiva");
    escenario->locLinternaPos    = GetShaderLocation(escenario->shaderLuz, "linternaPos");
    escenario->locLinternaDir    = GetShaderLocation(escenario->shaderLuz, "linternaDir");

    //Oscuridad ambiental base del bosque
    float luzAmbiental[4] = { 0.015f, 0.015f, 0.015f, 1.0f };
    int locAmbient = GetShaderLocation(escenario->shaderLuz, "ambient");
    SetShaderValue(escenario->shaderLuz, locAmbient, luzAmbiental, SHADER_UNIFORM_VEC4);

    //Color de la linterna
    float colorLinterna[4] = { LINTERNA_COLOR_R, LINTERNA_COLOR_G, LINTERNA_COLOR_B, 1.0f};
    int locLinternaColor = GetShaderLocation(escenario->shaderLuz, "linternaColor");
    SetShaderValue(escenario->shaderLuz, locLinternaColor, colorLinterna, SHADER_UNIFORM_VEC4);

    //Luces del carro
    int carroActivo = 1;
    float posFaroIzq[3]    = { 8.62f, 1.04f, 43.62f };
    float posFaroDer[3]    = { 8.62f, 1.04f, 45.38f };
    float dirLucesCarro[3] = { -1.0f, -0.10f, 0.0f };
    float colorCarro[4]    = { 1.0f, 0.88f, 0.60f, 1.0f };
    float faroRadio = FARO_RADIO;
    float faroInicio = FARO_INICIO;

    escenario->locCarroActivo = GetShaderLocation(escenario->shaderLuz, "carroActivo");
    SetShaderValue(escenario->shaderLuz, escenario->locCarroActivo, &carroActivo, SHADER_UNIFORM_INT);
    SetShaderValue(escenario->shaderLuz, GetShaderLocation(escenario->shaderLuz, "faroIzqPos"), posFaroIzq, SHADER_UNIFORM_VEC3);
    SetShaderValue(escenario->shaderLuz, GetShaderLocation(escenario->shaderLuz, "faroDerPos"), posFaroDer, SHADER_UNIFORM_VEC3);
    SetShaderValue(escenario->shaderLuz, GetShaderLocation(escenario->shaderLuz, "carroDir"), dirLucesCarro, SHADER_UNIFORM_VEC3);
    SetShaderValue(escenario->shaderLuz, GetShaderLocation(escenario->shaderLuz, "carroColor"), colorCarro, SHADER_UNIFORM_VEC4);
    SetShaderValue(escenario->shaderLuz, GetShaderLocation(escenario->shaderLuz, "faroRadio"), &faroRadio, SHADER_UNIFORM_FLOAT);
    SetShaderValue(escenario->shaderLuz, GetShaderLocation(escenario->shaderLuz, "faroInicio"), &faroInicio, SHADER_UNIFORM_FLOAT);

    //Asignar shader a todos los modelos del escenario
    AplicarShaderAModelo(&escenario->modeloSuelo, escenario->shaderLuz);
    AplicarShaderAModelo(&escenario->modeloCarretera, escenario->shaderLuz);
    AplicarShaderAModelo(&escenario->modeloArbol, escenario->shaderLuz);
    AplicarShaderAModelo(&escenario->modeloCarro, escenario->shaderLuz);
    AplicarShaderAModelo(&escenario->Kit, escenario->shaderLuz);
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
    UnloadModel(escenario->Kit);
    UnloadMusicStream(escenario->musicaEscape);
    UnloadMusicStream(escenario->bosque);
    UnloadShader(escenario->shaderLuz);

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

    //Paredes horizontales del bosque principal
    float bosqueFondoZ = -75.0f;

    //Activar el cierre y el contador
    if(!escenario->JuegoIniciado && !escenario->escape && camara->position.z <= -1.5f)
    {
        escenario->JuegoIniciado = true;
        escenario->entradaCerrada = true;
        escenario->tiempoRestante = 240.0f;
    }
    //Pared horizontal inferior
    if(posAnterior.z <= -0.9f && camara->position.z > -0.9f)
        if(escenario->entradaCerrada || camara->position.x < -paredTunelX || camara->position.x > paredTunelX)
        {
            float deltaZ = -0.9f - camara->position.z;
            camara->position.z = -0.9f;
            camara->target.z += deltaZ;
        }

    //Pared horizontal superior
    if(camara->position.z < bosqueFondoZ)
    {
        float deltaZ = bosqueFondoZ - camara->position.z;
        camara->position.z = bosqueFondoZ;
        camara->target.z += deltaZ;
    }

    //Paredes verticales del bosque principal
    float lateralX = 39.0f;
    if(camara->position.z < -0.9f + 1.0f)
    {
        float x = Clamp(camara->position.x, -lateralX, lateralX);
        float deltaX = x - camara->position.x;

        camara->position.x += deltaX;
        camara->target.x += deltaX;
    }

    //Colision de arboles
    float radioJugador = 0.45f;
    Arbol *actual = escenario->cabezaArbol;
    while(actual != NULL)
    {
        //Calculo del radio real del tronco segun su escala
        float radioTronco = (actual->radio * actual->escala) * 0.5f;
        float radioTotal = radioTronco + radioJugador;

        //Distancia entre el jugador y el arbol
        float dx = camara->position.x - actual->posicion.x;
        float dz = camara->position.z - actual->posicion.z;
        float distSq = dx * dx + dz * dz;

        if(distSq < (radioTotal * radioTotal) && distSq > 0.0001f)
        {
            float dist = sqrt(distSq);
            float empuje = radioTotal - dist;

            float x = (dx / dist) * empuje;
            float z = (dz / dist) * empuje;

            camara->position.x += x;
            camara->position.z += z;
            camara->target.x += x;
            camara->target.z += z;
        }

        actual = actual->sig;
    }

    //Colision de carro
    //Caja que envuelve el carro
    float minX = 8.1f;
    float maxX = 12.9f;
    float minZ = 43.0f;
    float maxZ = 46.2f;

    if(camara->position.x > minX && camara->position.x < maxX && camara->position.z > minZ && camara->position.z < maxZ)
    {
        float adentroIzq = camara->position.x - minX;
        float adentroDer = maxX - camara->position.x;
        float adentroMinZ = camara->position.z - minZ;
        float adentroMaxZ = maxZ - camara->position.z;

        float minAdentroX = (adentroIzq < adentroDer) ? adentroIzq : adentroDer;
        float minAdentroZ = (adentroMinZ < adentroMaxZ) ? adentroMinZ : adentroMaxZ;

        if(minAdentroX < minAdentroZ)
        {
            if(adentroIzq < adentroDer)
            {
                float deltaX = minX - camara->position.x;
                camara->position.x = minX;
                camara->target.x += deltaX;
            }
            else
            {
                float deltaX = maxX - camara->position.x;
                camara->position.x = maxX;
                camara->target.x += deltaX;
            }
        }
        else
        {
            if(adentroMinZ < adentroMaxZ)
            {
                float deltaZ = minZ - camara->position.z;
                camara->position.z = minZ;
                camara->target.z += deltaZ;
            }
            else
            {
                float deltaZ = maxZ - camara->position.z;
                camara->position.z = maxZ;
                camara->target.z += deltaZ;
            }
        }
    }
}

//Fucnión para generar aleatoriedad en los arboles
static float Aleatorio(float min, float max)
{
    float escala = (float)rand() / (float)RAND_MAX;
    return min + escala * (max - min);
}

void InicializarTerry(Terry *terry)
{
    terry->modelo = LoadModel("../assets/modelos/Terry.glb");
    terry->animacion = LoadModelAnimations("../assets/modelos/Terry.glb", &terry->totalAnimaciones);
    terry->sonidoRisa = LoadSound("../assets/audios/risa.ogg");
    terry->frameActual = 0;
    terry->animacionActual = 0;

    terry->posicion = (Vector3){ 12.0f, 0.0f, -20.0f };
    terry->destino = terry->posicion;

    terry->rotacionY = 0.0f;
    terry->velocidad = 1.4f;
    terry->golpeo = false;
    terry->atacando = false;
    terry->tiempoRisa = 0.0f;

    BoundingBox caja = GetModelBoundingBox(terry->modelo);
    float alturaOriginal = caja.max.y - caja.min.y;
    float altura = 2.40f;
    terry->escala = (alturaOriginal > 0.0f) ? (altura / alturaOriginal) : 1.0f;
}

void ActualizarTerry(Terry *terry, float dt, Jugador *jugador)
{
    Vector3 posCamara = jugador->camara.position;

    //Distancia al cuadrado entre Terry y yo
    float dxCam = posCamara.x - terry->posicion.x;
    float dzCam = posCamara.z - terry->posicion.z;
    float distCamSq = dxCam * dxCam + dzCam * dzCam;

    float radio = 10.0f * 10.0f;
    float radioAtaque = 4.0f;
    int nuevaAnimacion = 0;
    bool seMueve = true;
    bool persiguiendo = false;

    //Ataca, persigue o camina
    if((distCamSq <= radioAtaque || terry->atacando) && posCamara.z < 0.0f)
    {
        terry->atacando = true;
        nuevaAnimacion = 2;
        terry->velocidad = 0.0f;
        seMueve = false;
        terry->rotacionY = atan2f(dxCam, dzCam) * RAD2DEG;

        if(terry->frameActual >= 30 && !terry->golpeo)
        {
            if(distCamSq <= 6.25f)
                RecibirDaJugador(jugador, jugador->vidaMaxima * 0.25f);

            terry->golpeo = true;
        }
    }
    else if(distCamSq <= radio  && posCamara.z <  0.0f)
    {
        terry->destino = posCamara;
        terry->velocidad = 6.0f;
        nuevaAnimacion = 1;
        persiguiendo = true;
    }
    else
    {
        terry->velocidad = 1.4f;
        nuevaAnimacion = 0;

        float dxCaminar = terry->destino.x - terry->posicion.x;
        float dzCaminar = terry->destino.z - terry->posicion.z;
        float distSq = dxCaminar * dxCaminar + dzCaminar * dzCaminar;

        //Si ya llego al destino elige uno nuevo
        if(distSq < 1.0f)
        {
            terry->destino.x = Aleatorio(-38.8f, 38.8f);
            terry->destino.z = Aleatorio(-73.8f, -1.2f);
        }
    }

    if(persiguiendo && jugador->vivo)
    {
        if(!IsSoundPlaying(terry->sonidoRisa))
        {
            terry->tiempoRisa -= dt;
            if(terry->tiempoRisa <= 0.0f)
            {
                PlaySound(terry->sonidoRisa);
                // Pausa de entre 1.2 y 2.5 segundos antes de la siguiente risa
                terry->tiempoRisa = Aleatorio(1.2f, 2.2f);
            }
        }
    }
    else
    {
        if(IsSoundPlaying(terry->sonidoRisa))
            StopSound(terry->sonidoRisa);

        terry->tiempoRisa = 0.0f;
    }

    //Detección del cambio de estado
    if(terry->animacionActual != nuevaAnimacion)
    {
        terry->animacionActual = nuevaAnimacion;
        terry->frameActual = 0;
        terry->golpeo = false;
    }

    if(seMueve)
    {
        float dx = terry->destino.x - terry->posicion.x;
        float dz = terry->destino.z - terry->posicion.z;
        float distSq = dx * dx + dz * dz;

        if (distSq > 0.001f)
        {
            float dist = sqrtf(distSq);
            float dirX = dx / dist;
            float dirZ = dz / dist;

            terry->posicion.x += dirX * terry->velocidad * dt;
            terry->posicion.z += dirZ * terry->velocidad * dt;

            terry->rotacionY = atan2f(dirX, dirZ) * RAD2DEG;
        }
    }

    if(terry->totalAnimaciones > 0 && terry->animacion != NULL)
    {
        terry->frameActual++;
        if(terry->frameActual >= terry->animacion[terry->animacionActual].frameCount)
        {
            terry->frameActual = 0;
            terry->golpeo = false;
            terry->atacando = false;
        }
        UpdateModelAnimation(terry->modelo, terry->animacion[terry->animacionActual], terry->frameActual);
    }
}

void DibujarTerry(Terry *terry)
{
    DrawModelEx(terry->modelo, terry->posicion, (Vector3){0.0f, 1.0f, 0.0f}, terry->rotacionY,
        (Vector3){ terry->escala, terry->escala, terry->escala }, WHITE);
}

void ColisionTerry(Terry *terry, Escenario *escenario, Camera *posCamara)
{
    float radioTerry = 0.45f;
    Arbol *actual = escenario->cabezaArbol;

    while(actual != NULL)
    {
        //Radio del tronco
        float radioTronco = (actual->radio * actual->escala) * 0.5f;
        float radioReal = radioTronco + radioTerry;

        float dx = terry->posicion.x - actual->posicion.x;
        float dz = terry->posicion.z - actual->posicion.z;
        float distSq = dx * dx + dz * dz;

        //Validar si Terry entró al arbol
        if(distSq < (radioReal * radioReal) && distSq > 0.0001f)
        {
            float dist = sqrtf(distSq);
            float empuje = radioReal - dist;

            terry->posicion.x += (dx / dist) * empuje;
            terry->posicion.z += (dz / dist) * empuje;

            //Para elegir un nuevo destino en caso de que su destino sea la coordenada de un arbol
            float dxDest = terry->destino.x - actual->posicion.x;
            float dzDest = terry->destino.z - actual->posicion.z;
            float distDestSq = dxDest * dxDest + dzDest * dzDest;

            if(distDestSq < (radioReal + 1.0f) * (radioReal + 1.0f))
                terry->destino = terry->posicion;
        }

        actual = actual->sig;
    }

    float radioJugador = 0.45f;
    float radioTotal = radioJugador + radioTerry;

    float dx = posCamara->position.x - terry->posicion.x;
    float dz = posCamara->position.z - terry->posicion.z;
    float distSq = dx * dx + dz * dz;

    if(distSq < (radioTotal * radioTotal) && distSq > 0.0001f)
    {
        float dist = sqrtf(distSq);
        float empuje = radioTotal - dist;

        //Se reparte el empuje entre Terry y yo
        float mitad = empuje * 0.5f;
        float dirX = dx / dist;
        float dirZ = dz / dist;

        //Empuje al jugador
        posCamara->position.x += dirX * mitad;
        posCamara->position.z += dirZ * mitad;
        posCamara->target.x += dirX * mitad;
        posCamara->target.z += dirZ * mitad;

        terry->posicion.x -= dirX * mitad;
        terry->posicion.z -= dirZ * mitad;
    }
}

void LiberarTerry(Terry *terry)
{
    UnloadSound(terry->sonidoRisa);

    if(terry->animacion != NULL && terry->totalAnimaciones > 0)
        UnloadModelAnimations(terry->animacion, terry->totalAnimaciones);

    UnloadModel(terry->modelo);
}

void ReaparecerJugador(Jugador *jug, Terry *terry, Escenario *esc, float dt)
{
    if(!jug || !terry)
        return;

    if(IsSoundPlaying(terry->sonidoRisa))
        StopSound(terry->sonidoRisa);

    if(jug->estadoMuerte == 0 || jug->estadoMuerte == 1)
    {
        jug->estadoMuerte = 1;
        jug->alpha += 2.0f * dt;

        if(jug->alpha >= 1.0f)
        {
            float x = 0.0f;
            float z = -20.0f;
            float distMinSq = 30.0f * 30.0f;
            int intentos  = 0;

            //Buscar una posicion dentro del bosque minimo a 30m de Terry
            do
            {
                x = Aleatorio(-38.8f, 38.8f);
                z = Aleatorio(-73.8f, -1.2f);

                float dx = x - terry->posicion.x;
                float dz = z - terry->posicion.z;
                float distSq = dx * dx + dz * dz;

                if(distSq > distMinSq)
                    break;

                intentos++;
            }while(intentos < 50);

            Reaparecer(jug, x, z);
            AumentarTiempo(esc);

            //Reinicio de Terry
            terry->atacando = false;
            terry->golpeo = false;
            terry->animacionActual = 0;
            terry->frameActual = 0;
            terry->destino = terry->posicion;

            jug->estadoMuerte = 2;
        }
    }
}

void InicializarKit(Kit *kit)
{
    if(!kit)
        return;

    kit->posicion = (Vector3){Aleatorio(-38.8f, 38.8f), 0.0f,Aleatorio(-73.8f, -1.2f)};
    kit->activo = true;
    kit->tiempo = 0.0f;
}

void ActualizarKit(Kit *kit, Jugador *jug, float dt)
{
    if(!kit || !jug || !jug->vivo)
        return;

    kit->tiempo += dt;

    if(kit->tiempo >=  30.0f)
    {
        kit->posicion.x = Aleatorio(-38.8f, 38.8f);
        kit->posicion.z = Aleatorio(-73.8f, -1.2f);
        kit->activo = true;
        kit->tiempo = 0.0f;
    }

    if (kit->activo)
    {
        float dx = jug->camara.position.x - kit->posicion.x;
        float dz = jug->camara.position.z - kit->posicion.z;
        float distSq = dx * dx + dz * dz;

        if(distSq <= 1.0f && IsKeyPressed(KEY_E))
            if(jug->vida < jug->vidaMaxima)
            {
                Curar(jug, jug->vidaMaxima * 0.50f);
                kit->activo = false;
                kit->tiempo = 0.0f;
            }
    }
}

void DibujarKit(Escenario *esc, Kit *kit)
{
    if(!esc || !kit || !kit->activo)
        return;

    //DrawSphere(kit->posicion, 0.25f, RED);
    DrawModel(esc->Kit, kit->posicion, 80.0f, WHITE);
}

void DibujarAvisoKit(const Kit *kit, const Jugador *jug)
{
    if(!kit || !jug || !jug->vivo || !kit->activo)
        return;

    float dx = jug->camara.position.x - kit->posicion.x;
    float dz = jug->camara.position.z - kit->posicion.z;
    float distSq = dx * dx + dz * dz;

    if (distSq <= 1.0f)
    {
        char *texto = (jug->vida < jug->vidaMaxima) ? "Presiona E para agarrar el kit" : "Vida llena";

        int tamFuente = 22;
        int anchoTexto = MeasureText(texto, tamFuente);
        int posX = (GetScreenWidth() - anchoTexto) / 2;
        int posY = GetScreenHeight() / 2 + 40;

        DrawText(texto, posX, posY, tamFuente, WHITE);
    }
}

void Temporizador(Escenario *esc, float dt)
{
    if(!esc || !esc->JuegoIniciado)
        return;


    if(!esc->escape)
    {
        esc->tiempoRestante -= dt;

        if(esc->tiempoRestante <= 0.0f)
        {
            esc->tiempoRestante = 0.0f;
            esc->escape = true;
            esc->entradaCerrada = false;
            PlayMusicStream(esc->musicaEscape);
        }
    }
}

void ActualizarMusicaEscape(Escenario *esc)
{
    if(esc && esc->escape)
        UpdateMusicStream(esc->musicaEscape);
}

void AumentarTiempo(Escenario *esc)
{
    if(!esc || !esc->JuegoIniciado || esc->escape)
        return;

    esc->tiempoRestante += 60.0f;
}

void DibujarContadorBosque(const Escenario *escenario)
{
    if(!escenario || !escenario->JuegoIniciado)
        return;

    char texto[32];
    Color colorTexto = WHITE;

    if(!escenario->escape)
    {
        int totalSegundos = (int)ceilf(escenario->tiempoRestante);
        int minutos = totalSegundos / 60;
        int segundos = totalSegundos % 60;
        snprintf(texto, sizeof(texto), "%02d:%02d", minutos, segundos);
    }
    else
    {
        snprintf(texto, sizeof(texto), "¡Corre!");
        colorTexto = RED;
    }

    int tamFuente = 32;
    int anchoTexto = MeasureText(texto, tamFuente);
    int posX = (GetScreenWidth() - anchoTexto) / 2;
    int posY = 20;

    DrawText(texto, posX + 2, posY + 2, tamFuente, BLACK);
    DrawText(texto, posX, posY, tamFuente, colorTexto);
}

void AplicarShaderAModelo(Model *modelo, Shader shader)
{
    if(!modelo)
        return;

    for(int i = 0; i < modelo->materialCount; i++)
        modelo->materials[i].shader = shader;
}

void ActualizarIluminacion(Escenario *escenario, const Jugador *jugador)
{
    if(!escenario || !jugador)
        return;

    if(IsKeyPressed(KEY_Q))
        escenario->linternaOn = !escenario->linternaOn;

    int activa = escenario->linternaOn ? 1 : 0;

    float pos[3] = {
        jugador->camara.position.x,
        jugador->camara.position.y,
        jugador->camara.position.z
    };

    Vector3 dirVec = Vector3Normalize(Vector3Subtract(jugador->camara.target, jugador->camara.position));
    float dir[3] = { dirVec.x, dirVec.y, dirVec.z };

    SetShaderValue(escenario->shaderLuz, escenario->linternaActiva, &activa, SHADER_UNIFORM_INT);
    SetShaderValue(escenario->shaderLuz, escenario->locLinternaPos, pos, SHADER_UNIFORM_VEC3);
    SetShaderValue(escenario->shaderLuz, escenario->locLinternaDir, dir, SHADER_UNIFORM_VEC3);

    //Apagar la luz del carro en 60m
    float dxCarro = 10.5f - jugador->camara.position.x;
    float dzCarro = 44.5f - jugador->camara.position.z;
    int carroEncendido = ((dxCarro * dxCarro + dzCarro * dzCarro) <= (60.0f * 60.0f)) ? 1 : 0;

    SetShaderValue(escenario->shaderLuz, escenario->locCarroActivo, &carroEncendido, SHADER_UNIFORM_INT);
}

static float Suavizar(float borde0, float borde1, float x)
{
    float t = (x - borde0) / (borde1 - borde0);
    if(t < 0.0f) t = 0.0f;
    if(t > 1.0f) t = 1.0f;
    return t * t * (3.0f - 2.0f * t);
}

static float AtenuacionLinterna(float dist)
{
    float factorDist = 1.0f - (dist / LINTERNA_ALCANCE);
    if(factorDist < 0.0f)
        factorDist = 0.0f;
    return factorDist * factorDist;
}

void DibujarHazLinterna(const Escenario *escenario, const Jugador *jugador)
{
    if(!escenario || !jugador || !escenario->linternaOn)
        return;

    Vector3 pos = jugador->camara.position;
    Vector3 frente = Vector3Normalize(Vector3Subtract(jugador->camara.target, pos));
    Vector3 derecha = Vector3Normalize(Vector3CrossProduct(frente, jugador->camara.up));
    Vector3 arriba = Vector3CrossProduct(derecha, frente);

    float thetaMax = acosf(LINTERNA_COS_EXT);
    float grosor = LINTERNA_ALCANCE / HAZ_REBANADAS;

    //Brillo que daria el shader a una pared de frente a HAZ_DIST_REF metros
    float brilloObjetivo = LINTERNA_INTENSIDAD * AtenuacionLinterna(HAZ_DIST_REF);
    if(brilloObjetivo > 1.0f)
        brilloObjetivo = 1.0f;

    //Suma de la atenuacion de todas las rebanadas sobre el eje (para repartir el brillo entre ellas)
    float sumaAtenuacion = 0.0f;
    for(int i = 0; i < HAZ_REBANADAS; i++)
        sumaAtenuacion += AtenuacionLinterna((i + 0.5f) * grosor);

    unsigned char rojo  = (unsigned char)(255.0f * LINTERNA_COLOR_R);
    unsigned char verde = (unsigned char)(255.0f * LINTERNA_COLOR_G);
    unsigned char azul  = (unsigned char)(255.0f * LINTERNA_COLOR_B);

    BeginBlendMode(BLEND_ADDITIVE);
    rlDisableDepthMask();
    rlDisableBackfaceCulling();

    rlBegin(RL_TRIANGLES);
    for(int i = 0; i < HAZ_REBANADAS; i++)
    {
        float d = (i + 0.5f) * grosor;
        Vector3 centro = Vector3Add(pos, Vector3Scale(frente, d));

        for(int a = 0; a < HAZ_ANILLOS; a++)
        {
            float theta0 = thetaMax * (float)a / HAZ_ANILLOS;
            float theta1 = thetaMax * (float)(a + 1) / HAZ_ANILLOS;
            float radio0 = d * tanf(theta0);
            float radio1 = d * tanf(theta1);

            float cos0 = cosf(theta0);
            float cos1 = cosf(theta1);

            float op0 = brilloObjetivo * Suavizar(LINTERNA_COS_EXT, LINTERNA_COS_INT, cos0)
                        * AtenuacionLinterna(d / cos0) / sumaAtenuacion;
            float op1 = brilloObjetivo * Suavizar(LINTERNA_COS_EXT, LINTERNA_COS_INT, cos1)
                        * AtenuacionLinterna(d / cos1) / sumaAtenuacion;

            unsigned char alfa0 = (unsigned char)(255.0f * (op0 > 1.0f ? 1.0f : op0));
            unsigned char alfa1 = (unsigned char)(255.0f * (op1 > 1.0f ? 1.0f : op1));

            for(int s = 0; s < HAZ_SEGMENTOS; s++)
            {
                float ang0 = 6.2831853f * (float)s / HAZ_SEGMENTOS;
                float ang1 = 6.2831853f * (float)(s + 1) / HAZ_SEGMENTOS;

                Vector3 dir0 = Vector3Add(Vector3Scale(derecha, cosf(ang0)), Vector3Scale(arriba, sinf(ang0)));
                Vector3 dir1 = Vector3Add(Vector3Scale(derecha, cosf(ang1)), Vector3Scale(arriba, sinf(ang1)));

                Vector3 p00 = Vector3Add(centro, Vector3Scale(dir0, radio0));
                Vector3 p01 = Vector3Add(centro, Vector3Scale(dir1, radio0));
                Vector3 p10 = Vector3Add(centro, Vector3Scale(dir0, radio1));
                Vector3 p11 = Vector3Add(centro, Vector3Scale(dir1, radio1));

                rlColor4ub(rojo, verde, azul, alfa0); rlVertex3f(p00.x, p00.y, p00.z);
                rlColor4ub(rojo, verde, azul, alfa1); rlVertex3f(p10.x, p10.y, p10.z);
                rlColor4ub(rojo, verde, azul, alfa1); rlVertex3f(p11.x, p11.y, p11.z);

                rlColor4ub(rojo, verde, azul, alfa0); rlVertex3f(p00.x, p00.y, p00.z);
                rlColor4ub(rojo, verde, azul, alfa1); rlVertex3f(p11.x, p11.y, p11.z);
                rlColor4ub(rojo, verde, azul, alfa0); rlVertex3f(p01.x, p01.y, p01.z);
            }
        }
    }
    rlEnd();

    rlEnableBackfaceCulling();
    rlEnableDepthMask();
    EndBlendMode();
}

void ActualizarAmbienteBosque(Escenario *esc, const Jugador *jug)
{
    if(!esc || !jug)
        return;


    if(jug->vivo)
    {
        if(!IsMusicStreamPlaying(esc->bosque))
            PlayMusicStream(esc->bosque);

        UpdateMusicStream(esc->bosque);
    }
    else
    {
        if(IsMusicStreamPlaying(esc->bosque))
            PauseMusicStream(esc->bosque);
    }
}

void ReiniciarEscenario(Escenario *esc)
{
    if(!esc)
        return;
    StopMusicStream(esc->musicaEscape);
    StopMusicStream(esc->bosque);
    esc->JuegoIniciado = false;
    esc->escape = false;
    esc->entradaCerrada = false;
    esc->tiempoRestante = 240.0f;
}

void ReiniciarTerry(Terry *terry)
{
    if(!terry)
        return;

    //No se vuelve a cargar el modelo solo se regresa a su estado inicial
    terry->frameActual = 0;
    terry->animacionActual = 0;
    terry->posicion = (Vector3){ 12.0f, 0.0f, -20.0f };
    terry->destino = terry->posicion;
    terry->rotacionY = 0.0f;
    terry->velocidad = 1.4f;
    terry->golpeo = false;
    terry->atacando = false;
}

void ReiniciarJuego(Escenario *bosque, Terry *terry, Jugador *jugador, Kit *kit, Escena *cinematica)
{
    LiberarJugador(jugador);
    LiberarCinematica(cinematica);

    InicializarJugador(jugador);
    ReiniciarEscenario(bosque);
    ReiniciarTerry(terry);
    InicializarKit(kit);
    InicializarCinematica(cinematica);
}

bool JugadorEscapo(const Escenario *esc, const Jugador *jug)
{
    if(!esc || !jug)
        return false;

    return esc->escape && jug->vivo && jug->camara.position.z >= ESCAPE_TUNEL_Z;
}
