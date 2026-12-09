#include <raylib.h>
#include <stdio.h>
#include "cinematica.h"

#include <stdlib.h>


NodoEscena *CrearNodoEscena()
{
    NodoEscena *nodo = (NodoEscena *)malloc(sizeof(NodoEscena));
    if(!nodo)
        return NULL;

    nodo->periodico = (Texture2D){0};
    nodo->audio = (Sound){0};
    nodo->subtitulo = NULL;
    nodo->escala = 1.0f;
    nodo->posicion = (Vector2){0.0f, 0.0f};
    nodo->duracion = 0.0f;
    nodo->sig = NULL;

    return nodo;
}

void EncolarEscena(Escena *esc, const char *rutaPeriodico, const char *rutaAudio, const char *rutaSubtitulo, float escala,
    Vector2 posicion, float duracion)
{
    if(!esc)
        return;

    NodoEscena *nodo = CrearNodoEscena();
    if(!nodo)
        return;

    nodo->periodico = LoadTexture(rutaPeriodico);
    GenTextureMipmaps(&nodo->periodico);
    SetTextureFilter(nodo->periodico, TEXTURE_FILTER_TRILINEAR);
    nodo->audio = LoadSound(rutaAudio);
    nodo->subtitulo = rutaSubtitulo;
    nodo->escala = escala;
    nodo->posicion = posicion;
    nodo->duracion = duracion;

    if(!esc->frente)
    {
        nodo->sig = esc->frente;
        esc->frente = nodo;
        esc->final = nodo;
    }
    else
    {
        esc->final->sig = nodo;
        esc->final = nodo;
    }
}

void DesencolarEscena(Escena *esc)
{
    if(!esc || !esc->frente)
        return;

    NodoEscena *aux = esc->frente;

    StopSound(aux->audio);
    UnloadSound(aux->audio);
    UnloadTexture(aux->periodico);

    esc->frente = aux->sig;
    if(!esc->frente)
        esc->final = NULL;

    if(esc->actual == aux)
        esc->actual = esc->frente;

    free(aux);
}

void LiberarCinematica(Escena *esc)
{
    if(!esc)
        return;

    while(esc->frente != NULL)
        DesencolarEscena(esc);

    esc->actual = NULL;
    if(esc->musicaFondo.stream.buffer != NULL)
    {
        UnloadMusicStream(esc->musicaFondo);
        esc->musicaFondo = (Music){0};
    }
}

void InicializarCinematica(Escena *esc)
{
    if(!esc)
        return;

    esc->frente = NULL;
    esc->final = NULL;
    esc->actual = NULL;

    esc->tiempoCorrido = 0.0f;
    esc->alpha = 0.0f;
    esc->pausa = false;
    esc->audioInicio = false;

    esc->musicaFondo = LoadMusicStream("../assets/audios/musica_cinematica.ogg");
    esc->musicaFondo.looping = true;
    SetMusicVolume(esc->musicaFondo, 1.0f);
    esc->iniciada = false;

    EncolarEscena(esc, "../assets/cinematica/paper1.png", "../assets/audios/audio1.ogg",
        NULL, 0.225f, (Vector2){400.0f, 308.0f}, 33.0f);
    EncolarEscena(esc, "../assets/cinematica/paper2.png", "../assets/audios/audio2.ogg",
        NULL, 0.37f, (Vector2){400.0f, 308.0f}, 30.0f);
    EncolarEscena(esc, "../assets/cinematica/paper3.png", "../assets/audios/audio3.ogg",
        NULL, 0.37f, (Vector2){400.0f, 308.0f}, 30.0f);
    EncolarEscena(esc, "../assets/cinematica/paper4.png", "../assets/audios/audio4.ogg",
        NULL, 0.34f, (Vector2){400.0f, 308.0f}, 27.0f);
    EncolarEscena(esc, "../assets/cinematica/paper5.png", "../assets/audios/audio5.ogg",
        NULL, 0.37f, (Vector2){400.0f, 308.0f}, 30.0f);

    esc->actual = esc->frente;
}

bool ActualizarCinematica(Escena *esc, float dt)
{
    if(!esc || !esc->actual)
    {
        if(esc)
            StopMusicStream(esc->musicaFondo);

        LiberarCinematica(esc);
        return true;
    }

    if(!esc->iniciada)
    {
        PlayMusicStream(esc->musicaFondo);
        esc->iniciada = true;
    }

    UpdateMusicStream(esc->musicaFondo);

    if(IsKeyPressed(KEY_P))
    {
        esc->pausa = !esc->pausa;
        if(esc->pausa)
        {
            PauseSound(esc->actual->audio);
            PauseMusicStream(esc->musicaFondo);
        }
        else
        {
            ResumeSound(esc->actual->audio);
            ResumeMusicStream(esc->musicaFondo);
        }
    }

    if(IsKeyPressed(KEY_R))
    {
        StopSound(esc->actual->audio);
        SeekMusicStream(esc->musicaFondo, 0.0f);
        ResumeMusicStream(esc->musicaFondo);

        esc->actual = esc->frente;
        esc->tiempoCorrido = 0.0f;
        esc->alpha = 0.0f;
        esc->pausa = false;
        esc->audioInicio = false;
    }

    if(IsKeyPressed(KEY_SPACE))
    {
        StopSound(esc->actual->audio);
        StopMusicStream(esc->musicaFondo);
        LiberarCinematica(esc);
        return true;
    }

    if(esc->pausa)
        return false;

    if(!esc->audioInicio)
    {
        PlaySound(esc->actual->audio);
        esc->audioInicio = true;
    }

    esc->tiempoCorrido += dt;

    float fade = 2.0f;

    if(esc->tiempoCorrido < fade)
        esc->alpha = esc->tiempoCorrido / fade;

    else if(esc->tiempoCorrido > (esc->actual->duracion - fade))
    {
        esc->alpha = (esc->actual->duracion - esc->tiempoCorrido) / fade;
        if(esc->alpha < 0.0f)
            esc->alpha = 0.0f;
    }
    else
        esc->alpha = 1.0f;

    // Avance al siguiente nodo de la cola
    if(esc->tiempoCorrido >= esc->actual->duracion)
    {
        StopSound(esc->actual->audio);
        esc->actual = esc->actual->sig;
        esc->tiempoCorrido = 0.0f;
        esc->alpha = 0.0f;
        esc->audioInicio = false;

        if(!esc->actual)
        {
            StopMusicStream(esc->musicaFondo);
            LiberarCinematica(esc);
            return true;
        }
    }
    return false;
}

void DibujarCinematica(Escena *esc)
{
    ClearBackground(BLACK);

    if(!esc || !esc->actual)
        return;

    float ancho = esc->actual->periodico.width * esc->actual->escala;
    float alto = esc->actual->periodico.height * esc->actual->escala;

    Rectangle origen = {0.0f ,0.0f, (float)esc->actual->periodico.width, (float)esc->actual->periodico.height};
    Rectangle destino = {esc->actual->posicion.x - ancho / 2.0f, esc->actual->posicion.y - alto / 2.0f, ancho, alto};

    DrawTexturePro(esc->actual->periodico, origen, destino, (Vector2){0.0f, 0.0f}, 0.0f, Fade(WHITE, esc->alpha));

    if(esc->actual->subtitulo != NULL && esc->actual->subtitulo[0] != '\0')
    {
        DrawRectangle(0, 510, 800, 90, Fade(BLACK, 0.75f * esc->alpha));
        int anchoTexto = MeasureText(esc->actual->subtitulo, 20);
        DrawText(esc->actual->subtitulo, (800 - anchoTexto) / 2, 545, 20, Fade(RAYWHITE, esc->alpha));
    }

    DrawText("[P] Pausar  [R] Reiniciar  [ESPACIO] Saltar", 12, 8, 14, Fade(LIGHTGRAY, 0.6f));

    if(esc->pausa)
    {
        DrawRectangle(0, 0, 800, 600, Fade(BLACK, 0.65f));
        int anchoPausa = MeasureText("PAUSA", 40);
        DrawText("PAUSA", (800 - anchoPausa) / 2, 280, 40, WHITE);
    }
}