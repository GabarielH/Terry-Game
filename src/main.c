#include <raylib.h>
#include "escenario.h"

int main(void) {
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

    DisableCursor();
    while(!WindowShouldClose())
    {
        UpdateCamera(&camara, CAMERA_FIRST_PERSON);
        BeginDrawing();
            ClearBackground((Color){10, 12, 18, 255});
            BeginMode3D(camara);
                DibujarEscenario(&bosque);
            EndMode3D();

            DrawFPS(10, 10);
        EndDrawing();
    }
    LiberarEscenario(&bosque);
    CloseWindow();
    return 0;
}