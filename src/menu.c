#include "menu.h"

static Texture2D fondo;
static Texture2D rostroSerio;
static Texture2D titulo;

//Botones
static Rectangle botonJugar = {440, 270, 250, 70};
static Rectangle botonSalir = {440, 370, 250, 70};

static bool jugarHover = false;
static bool salirHover = false;

static EstadoMenu estadoActual = MENU_PRINCIPAL;
static GotaSangre gotas[5];

static Font fuenteTitulo;
static Font fuenteBotones;

static float posicionTituloX;
static float posicionTituloY = 90;
static float alturaTitulo;

static Music menu;

void InicializarGotas(float posicionX, float alturaTitulo)
{
    for(int i = 0; i < 5; i++)
    {
        //Aparicion en x
        gotas[i].x = posicionX + 20 + (i * 55);
        //Altura
        gotas[i].y = posicionTituloY + alturaTitulo;
        gotas[i].longitud = 15 + (i % 3) * 8;
        gotas[i].velocidad = 40 + (i * 15);
        gotas[i].activa = true;
    }
}

void ActualizarGotas()
{
    float tiempo = GetFrameTime();
    for(int i = 0; i < 5; i++)
    {
        if(gotas[i].activa)
            gotas[i].y += gotas[i].longitud * tiempo;

        if(gotas[i].y > 600)
            gotas[i].y = posicionTituloY + alturaTitulo;
    }
}

void DibujarGotas()
{
    for(int i = 0; i < 5; i++)
    {
        if(gotas[i].activa)
        {
            DrawRectangleRounded((Rectangle){gotas[i].x, gotas[i].y, 5, gotas[i].longitud},
                0.8f, 8, (Color){150, 0, 0, 255});

            DrawCircle((int)(gotas[i].x + 2.5f), (int)(gotas[i].y + gotas[i].longitud),3,
                         (Color){180, 0, 0, 255});
        }
    }
}


void InicializarMenu()
{
    rostroSerio = LoadTexture("../assets/menu/terry_menu.png");
    fuenteTitulo = LoadFontEx("../assets/fuentes/Nosifer-Regular.ttf", 90, 0, 0);
    fuenteBotones = LoadFontEx("../assets/fuentes/MetalMania-Regular.ttf", 48, 0, 0);

    menu = LoadMusicStream("../assets/audios/intro.ogg");
    menu.looping = true;
    PlayMusicStream(menu);

    Vector2 medidaTitulo = MeasureTextEx(fuenteTitulo, "TERRY", 150, 1);

    posicionTituloX = 440 + (250 - medidaTitulo.x) / 2;
    alturaTitulo = medidaTitulo.y;

    InicializarGotas(posicionTituloX, alturaTitulo);
}

void ActualizarMenu()
{
    UpdateMusicStream(menu);
    ActualizarGotas();

    Vector2 mouse = GetMousePosition();

    jugarHover = CheckCollisionPointRec(mouse, botonJugar);
    salirHover = CheckCollisionPointRec(mouse, botonSalir);

    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if(jugarHover)
        {
            StopMusicStream(menu);
            estadoActual = MENU_CINEMATICA;
        }

        if(salirHover)
        {
            StopMusicStream(menu);
            estadoActual = MENU_SALIR;
        }
    }
}

EstadoMenu ObtenerEstadoMenu()
{
    return estadoActual;
}

void DibujarFondoMenu()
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

void DibujarMenu()
{
    DibujarFondoMenu();

    //Indica qué parte de la imagen se va a ocupar
    Rectangle origen = {0.0f, 0.0f, (float)rostroSerio.width, (float)rostroSerio.height};
    float anchoTerry = 515.0f;
    float altoTerry  = anchoTerry * ((float)rostroSerio.height / (float)rostroSerio.width);

    //Indica la posición y dimensiones
    Rectangle destino = {-50.0f, 85.0f, anchoTerry, altoTerry};

    DrawTexturePro(rostroSerio, origen, destino, (Vector2){0, 0}, 6.0f, WHITE);

    //Sombra desplazada
    DrawTextEx(fuenteTitulo,"TERRY", (Vector2){posicionTituloX + 4, posicionTituloY + 4},150,1, (Color){25, 0, 0, 255});
    DrawTextEx(fuenteTitulo,"TERRY", (Vector2){posicionTituloX, posicionTituloY},150,1, (Color){190, 0, 0, 255});

    DibujarGotas();

    //Relleno del rectangulo
    DrawRectangleRounded(botonJugar, 0.15f, 8, jugarHover ? (Color){190, 0, 0, 255} : (Color){120, 0, 0, 255});
    DrawRectangleRounded(botonSalir, 0.15f, 8, salirHover ? (Color){100, 0, 0, 255} :(Color){15, 15, 15, 255});

    //Contorno
    DrawRectangleRoundedLines(botonJugar, 0.15f, 8, jugarHover ? 5: 3, RED);
    DrawRectangleRoundedLines(botonSalir, 0.15f, 8, salirHover ? 5: 3, (Color){160, 0, 0, 255});

    float tamFuente = 36.0f;
    float espaciado = 1.5f;

    Vector2 medidaJugar = MeasureTextEx(fuenteBotones, "Jugar", tamFuente, espaciado);
    Vector2 medidaSalir = MeasureTextEx(fuenteBotones, "Salir", tamFuente, espaciado);

    Vector2 posJugar = {
        botonJugar.x + (botonJugar.width - medidaJugar.x) / 2.0f,
        botonJugar.y + (botonJugar.height - medidaJugar.y) / 2.0f
    };

    Vector2 posSalir = {
        botonSalir.x + (botonSalir.width - medidaSalir.x) / 2.0f,
        botonSalir.y + (botonSalir.height - medidaSalir.y) / 2.0f
    };

    //Sombra negra + texto blanco
    DrawTextEx(fuenteBotones, "Jugar", (Vector2){posJugar.x + 2, posJugar.y + 2}, tamFuente, espaciado, BLACK);
    DrawTextEx(fuenteBotones, "Jugar", posJugar, tamFuente, espaciado, WHITE);

    DrawTextEx(fuenteBotones, "Salir", (Vector2){posSalir.x + 2, posSalir.y + 2}, tamFuente, espaciado, BLACK);
    DrawTextEx(fuenteBotones, "Salir", posSalir, tamFuente, espaciado, WHITE);
}

void LiberarMenu()
{
    UnloadTexture(rostroSerio);
    UnloadFont(fuenteTitulo);
    UnloadFont(fuenteBotones);
    UnloadMusicStream(menu);
}

void ReiniciarMenu()
{
    estadoActual = MENU_PRINCIPAL;
    PlayMusicStream(menu);
}