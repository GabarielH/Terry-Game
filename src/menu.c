#include "menu.h"

static Texture2D fondo;
static Texture2D rostroSerio;
static Texture2D rostroFeliz;
static Texture2D titulo;

//Botones
static Rectangle botonJugar = {440, 270, 250, 70};
static Rectangle botonSalir = {440, 370, 250, 70};

static bool jugarHover = false;
static bool salirHover = false;

static EstadoMenu estadoActual = MENU_PRINCIPAL;
static GotaSangre gotas[5];

static Font fuenteTitulo;

void InicializarMenu()
{
    rostroSerio = LoadTexture("../assets/menu/rostro_serio.png");
    fuenteTitulo = LoadFontEx("../assets/fuentes/Nosifer-Regular.ttf", 90, 0, 0);
}

void ActualizarMenu()
{
    Vector2 mouse = GetMousePosition();

    jugarHover = CheckCollisionPointRec(mouse, botonJugar);
    salirHover = CheckCollisionPointRec(mouse, botonSalir);

    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if(jugarHover)
            estadoActual = MENU_JUGANDO;

        if(salirHover)
            estadoActual = MENU_SALIR;
    }
}

EstadoMenu ObtenerEstadoMenu()
{
    return estadoActual;
}

static void DibujarFondoMenu()
{
    //Machas rojas detras del título
    DrawCircleGradient(
        550, 180, 240,
    (Color){110, 0, 0, 65},
    (Color){0,  0, 0, 0}
    );

    //Mancha roja en la parte de abajo
    DrawCircleGradient(
        180, 520, 200,
    (Color){90, 0, 0, 55},
    (Color){0,  0, 0, 0}
    );

    //Salpicaduras
    DrawCircle(430, 80, 5, (Color){120, 0, 0, 130});
    DrawCircle(455, 95, 3, (Color){150, 0, 0, 150});
    DrawCircle(470, 65, 7, (Color){100, 0, 0, 110});
    DrawCircle(720, 430, 6, (Color){130, 0, 0, 120});
    DrawCircle(745, 450, 3, (Color){150, 0, 0, 140});
    DrawCircle(690, 465, 4, (Color){110, 0, 0, 120});
    DrawCircle(530, 80, 5, (Color){120, 0, 0, 130});
    DrawCircle(655, 95, 3, (Color){150, 0, 0, 150});
    DrawCircle(270, 65, 7, (Color){100, 0, 0, 110});
}

static void InicializarGotas(float posicionX, float alturaTitulo)
{
    for(int i = 0; i < 5; i++)
    {
        gotas[i].x = posicionX + 20 + (i * 55);
        gotas[i].y = 90 + alturaTitulo;
        gotas[i].longitud = 15 + (i % 3) * 8;
        gotas[i].velocidad = 40 + (i * 15);
        gotas[i].activa = true;
    }
}

void DibujarMenu()
{
    DibujarFondoMenu();

    //Indica qué parte de la imagen se va a ocupar
    Rectangle origen = {0.0f, 0.0f, (float)rostroSerio.width, (float)rostroSerio.height};
    //Indica la posición y dimensiones
    Rectangle destino = {20, 60, 360, 439};

    DrawTexturePro(rostroSerio, origen, destino, (Vector2){0, 0}, 0.0f, WHITE);

    Vector2 medidaTitulo = MeasureTextEx(fuenteTitulo, "TERRY", 150, 1);
    float posicionX  = 440 +(250 - medidaTitulo.x)/2;

    //Sombra desplazada
    DrawTextEx(fuenteTitulo,"TERRY", (Vector2){posicionX + 4, 94},150,1, (Color){25, 0, 0, 255});
    DrawTextEx(fuenteTitulo,"TERRY", (Vector2){posicionX, 90},150,1, (Color){190, 0, 0, 255});

    //Relleno del rectangulo
    DrawRectangleRounded(botonJugar, 0.15f, 8, jugarHover ? (Color){190, 0, 0, 255} : (Color){120, 0, 0, 255});
    DrawRectangleRounded(botonSalir, 0.15f, 8, salirHover ? (Color){100, 0, 0, 255} :(Color){15, 15, 15, 255});

    //Contorno
    DrawRectangleRoundedLines(botonJugar, 0.15f, 8, jugarHover ? 5: 3, RED);
    DrawRectangleRoundedLines(botonSalir, 0.15f, 8, salirHover ? 5: 3, (Color){160, 0, 0, 255});

    int anchoTextoJugar = MeasureText("Jugar", 30);
    int anchoTextoSalir = MeasureText("Salir", 30);

    DrawText("Jugar", 440 + (250 - anchoTextoJugar) / 2, 290, 30, WHITE);
    DrawText("Salir", 440 + (250 - anchoTextoSalir) / 2, 390, 30, WHITE);
}

void LiberarMenu()
{
    UnloadTexture(rostroSerio);
    UnloadFont(fuenteTitulo);
}