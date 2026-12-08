#include <raylib.h>
#include <raymath.h>
#include "jugador.h"


void InicializarJugador(Jugador *jug)
{
    if(!jug)
        return;

    jug->camara = (Camera){0};
    jug->camara.position = (Vector3){0.0f, 1.75f, 50.0f};
    jug->camara.target = (Vector3){0.0f, 1.7f, 0.0f};
    jug->camara.up = (Vector3){0.0f, 1.0f, 0.0f};
    jug->camara.fovy = 60.0f;
    jug->camara.projection = CAMERA_PERSPECTIVE;

    jug->vidaMaxima = 100.0f;
    jug->vida = 100.0f;
    jug->velocidad = 5.0f;
    jug->vivo = true;
    jug->estadoMuerte = 0;
    jug->alpha = 0.0f;
    jug->muertes = 0;
    jug->estadoMuerte = 0.0f;
    jug->sonidoCaminar = LoadSound("../assets/audios/sonido_caminando.ogg");
    SetSoundVolume(jug->sonidoCaminar, 0.8f);
}

void ActualizarJugador(Jugador *jug, float dt)
{
    if(!jug)
        return;

    if(!jug->vivo)
    {
        if(IsSoundPlaying(jug->sonidoCaminar))
            StopSound(jug->sonidoCaminar);
        return;
    }

    Vector2 deltaRaton = GetMouseDelta();

    bool seMueve = IsKeyDown(KEY_W) || IsKeyDown(KEY_S) ||
                   IsKeyDown(KEY_A) || IsKeyDown(KEY_D) ||
                   IsKeyDown(KEY_UP) || IsKeyDown(KEY_DOWN) ||
                   IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_RIGHT);

    // Correr con Shift Izquierdo si se está moviendo (Terry persigue a 6.0f)
    bool corriendo = IsKeyDown(KEY_LEFT_SHIFT) && seMueve;
    float velocidadActual = corriendo ? 6.5f : jug->velocidad;

    Vector3 movimiento = {
        (IsKeyDown(KEY_W) - IsKeyDown(KEY_S)) * velocidadActual * dt,
        (IsKeyDown(KEY_D) - IsKeyDown(KEY_A)) * velocidadActual * dt,
        0.0f
    };

    Vector3 rotacion = {
        deltaRaton.x * 0.2f,
        deltaRaton.y * 0.2f,
        0.0f
    };

    UpdateCameraPro(&jug->camara, movimiento, rotacion, 0.0f);

    if(seMueve && jug->vivo)
    {
        //Acelerar ligeramente el ritmo de los pasos al correr
        SetSoundPitch(jug->sonidoCaminar, corriendo ? 1.35f : 1.0f);

        if(!IsSoundPlaying(jug->sonidoCaminar))
            PlaySound(jug->sonidoCaminar);
    }
    else
    {
        if(IsSoundPlaying(jug->sonidoCaminar))
            StopSound(jug->sonidoCaminar);
    }
}

void RecibirDaJugador(Jugador *jug, float cantidad)
{
    if(!jug || !jug->vivo)
        return;

    jug->vida -= cantidad;
    if(jug->vida <= 0.0f)
    {
        jug->vida = 0.0f;
        jug->vivo = false;
        jug->muertes++;
    }
}

void DibujarHUDJugador(const Jugador *jug)
{
    if(!jug)
        return;

    int anchoMax = 200;
    int alto = 20;
    int x = GetScreenWidth() - anchoMax - 8;
    int y = 6;

    float porcentaje = jug->vida / jug->vidaMaxima;
    int anchoActual = (int)(anchoMax * porcentaje);

    //Borde negro, fondo gris oscuro y relleno rojo según la vida actual
    DrawRectangle(x - 2, y - 2, anchoMax + 4, alto + 4, BLACK);
    DrawRectangle(x, y, anchoMax, alto, DARKGRAY);
    DrawRectangle(x, y, anchoActual, alto, RED);
}

void Reaparecer(Jugador *jug, float x, float z)
{
    if(!jug)
        return;


    //Guardar la ubicación de donde estaba mirando antes de reaparecer
    Vector3 frente = Vector3Subtract(jug->camara.target, jug->camara.position);

    //Actualización de coordenadas
    jug->camara.position.x = x;
    jug->camara.position.z = z;

    jug->camara.target = Vector3Add(jug->camara.position, frente);

    jug->vida = jug->vidaMaxima;
    jug->vivo = true;
}

void Fundidor(Jugador *jug, float dt)
{
    if(!jug)
        return;

    if(jug->estadoMuerte == 2)
    {
        jug->alpha -= 2.0f * dt;
        if (jug->alpha <= 0.0f)
        {
            jug->alpha = 0.0f;
            jug->estadoMuerte = 0;
        }
    }

    if(jug->alpha > 0.0f)
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, jug->alpha));
}

void Curar(Jugador *jug, float cantidad)
{
    if(!jug || !jug->vivo)
        return;

    jug->vida += cantidad;
    if(jug->vida > jug->vidaMaxima)
        jug->vida = jug->vidaMaxima;
}

void LiberarJugador(Jugador *jugador)
{
    if (!jugador)
        return;

    if(jugador->sonidoCaminar.frameCount > 0)
    {
        UnloadSound(jugador->sonidoCaminar);
        jugador->sonidoCaminar = (Sound){0};
    }
}