#include <raylib.h>
#include "escenario.h"
#include "menu.h"
#include "cinematica.h"
#include "jugador.h"
#include "final.h"

int main(void)
{
    InitWindow(800, 600, "Terry");
    InitAudioDevice();
    SetTargetFPS(60);

    Escenario bosque;
    InicializaEscenario(&bosque);
    Terry terry = {0};
    Escena cinematica = {0};
    Jugador jugador = {0};
    Kit kit;
    PantallaFinal pantallaFinal = {0};

    InicializarJugador(&jugador);
    InicializarMenu();
    InicializarTerry(&terry);
    AplicarShaderAModelo(&terry.modelo, bosque.shaderLuz);
    InicializarCinematica(&cinematica);
    InicializarKit(&kit);
    InicializarFinal(&pantallaFinal);

    EstadoMenu estado = MENU_PRINCIPAL;
    bool escapando = false;

    while(!WindowShouldClose())
    {
        //Obtiene el tiempo
        float dt = GetFrameTime();

        if(estado == MENU_PRINCIPAL)
        {
            ActualizarMenu();
            estado = ObtenerEstadoMenu();

            //Si el usuario presiono Jugar
            if(estado == MENU_JUGANDO)
                estado = MENU_CINEMATICA;
        }
        else if(estado == MENU_CINEMATICA)
        {
            if(ActualizarCinematica(&cinematica, dt))
            {
                estado = MENU_JUGANDO;
                DisableCursor();
            }
        }
        //Actualiza la camara mientras jugamos
        else if(estado == MENU_JUGANDO)
        {
            ActualizarAmbienteBosque(&bosque, &jugador);
            if(escapando)
            {
                //Escapo por el tunel: fundido a negro y pantalla final de escape
                jugador.alpha += 1.5f * dt;
                if(jugador.alpha >= 1.0f)
                {
                    jugador.alpha = 1.0f;
                    StopMusicStream(bosque.musicaEscape);
                    IniciarFinal(&pantallaFinal, FINAL_ESCAPE);
                    estado = MENU_FINAL;
                }
            }
            else if(jugador.vivo)
            {
                Vector3 posAnterior = jugador.camara.position;

                ActualizarJugador(&jugador, dt);
                Colisiones(&bosque, &jugador.camara, posAnterior);
                ActualizarIluminacion(&bosque, &jugador);

                ActualizarTerry(&terry, dt, &jugador);
                ColisionTerry(&terry, &bosque, &jugador.camara);
                ActualizarKit(&kit, &jugador, dt);
                Temporizador(&bosque, dt);

                if(JugadorEscapo(&bosque, &jugador))
                    escapando = true;
            }
            else if(jugador.muertes >= MUERTES)
            {
                //Tercera muerte
                jugador.alpha += 1.5f * dt;
                if(jugador.alpha >= 1.0f)
                {
                    jugador.alpha = 1.0f;
                    StopMusicStream(bosque.musicaEscape);
                    IniciarFinal(&pantallaFinal, FINAL_MUERTE);
                    estado = MENU_FINAL;
                }
            }
            else
                ReaparecerJugador(&jugador, &terry, &bosque, dt);
        }
        else if(estado == MENU_FINAL)
        {
            if(ActualizarFinal(&pantallaFinal, dt))
            {
                ReiniciarJuego(&bosque, &terry, &jugador, &kit, &cinematica);
                ReiniciarMenu();
                EnableCursor();
                escapando = false;
                estado = MENU_PRINCIPAL;
            }
        }
        ActualizarMusicaEscape(&bosque);

        BeginDrawing();
            ClearBackground((Color){3, 3, 4, 255});

            if(estado == MENU_PRINCIPAL)
                DibujarMenu();
            else if(estado == MENU_CINEMATICA)
                DibujarCinematica(&cinematica);
            else if(estado == MENU_JUGANDO)
            {
                BeginMode3D(jugador.camara);
                    DibujarEscenario(&bosque, jugador.camara.position);
                    DibujarTerry(&terry);
                    DibujarKit(&bosque, &kit);
                    DibujarHazLinterna(&bosque, &jugador);
                EndMode3D();
                DibujarHUDJugador(&jugador);
                DibujarContadorBosque(&bosque);
                DibujarAvisoKit(&kit, &jugador);
                Fundidor(&jugador, dt);
            }
            else if(estado == MENU_FINAL)
                DibujarFinal(&pantallaFinal);
        EndDrawing();

        //Salir
        if(estado == MENU_SALIR)
            break;
    }
    LiberarCinematica(&cinematica);
    LiberarMenu();
    LiberarEscenario(&bosque);
    LiberarTerry(&terry);
    LiberarJugador(&jugador);
    LiberarFinal(&pantallaFinal);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}