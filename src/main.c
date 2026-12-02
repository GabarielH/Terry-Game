#include <raylib.h>
#include "escenario.h"
#include "menu.h"

int main(void)
{
    InitWindow(800, 600, "Terry");
    SetTargetFPS(60);

    //Configuración de la cámara en primera persona
    Camera camara = {0};
    camara.position = (Vector3){0.0f, 1.75f, 50.0f};
    camara.target = (Vector3){0.0f, 1.7f, 0.0f};
    camara.up = (Vector3){0.0f, 1.0f, 0.0f};
    camara.fovy = 60.0f;
    camara.projection = CAMERA_PERSPECTIVE;

    Escenario bosque;
    InicializaEscenario(&bosque);

    InicializarMenu();

    EstadoMenu estado = MENU_PRINCIPAL;

    while(!WindowShouldClose()) {
        ClearBackground((Color){3, 3, 4, 255});

        if(estado == MENU_PRINCIPAL)
        {
            ActualizarMenu();
            estado = ObtenerEstadoMenu();

            //Si el usuario presiono Jugar
            if(estado == MENU_JUGANDO)
                DisableCursor();
        }
        //Actualiza la camara mientras jugamos
        else if(estado == MENU_JUGANDO)
        {
            Vector3 posAnterior = camara.position;

            UpdateCamera(&camara, CAMERA_FIRST_PERSON);
            Colisiones(&bosque, &camara, posAnterior);
        }
        BeginDrawing();
            if(estado == MENU_PRINCIPAL)
                DibujarMenu();
            else if(estado == MENU_JUGANDO)
            {
                BeginMode3D(camara);
                DibujarEscenario(&bosque, camara.position);
                EndMode3D();

                DrawFPS(10, 10);
            }
        EndDrawing();

        //Salir
        if(estado == MENU_SALIR)
            break;
    }
    LiberarMenu();
    LiberarEscenario(&bosque);
    CloseWindow();
    return 0;
}