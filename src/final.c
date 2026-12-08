#include <raylib.h>
#include "final.h"

#define FINAL_DURACION   7.0f
#define FINAL_FADE       1.5f
#define FINAL_POS_X      400.0f
#define FINAL_POS_Y      308.0f
#define FINAL_ESCALA     0.0f
#define FINAL_MARGEN     0.92f

//Un periodico y una duracion por cada tipo de final
static const char *rutasPeriodico[FINAL_TOTAL] = {
    "../assets/cinematica/final_malo.png",
    "../assets/cinematica/final_bueno.png"
};

static const float duraciones[FINAL_TOTAL] = {
    7.0f,
    8.0f
};

void InicializarFinal(PantallaFinal *fin)
{
    if(!fin)
        return;

    for(int i = 0; i < FINAL_TOTAL; i++)
    {
        fin->periodicos[i] = LoadTexture(rutasPeriodico[i]);
        GenTextureMipmaps(&fin->periodicos[i]);
        SetTextureFilter(fin->periodicos[i], TEXTURE_FILTER_TRILINEAR);
    }

    fin->musica = LoadMusicStream("../assets/audios/final.ogg");
    fin->musica.looping = false;

    fin->tipo = FINAL_MUERTE;
    fin->duracion = duraciones[FINAL_MUERTE];
    fin->tiempo = 0.0f;
    fin->alpha = 0.0f;
}

void IniciarFinal(PantallaFinal *fin, TipoFinal tipo)
{
    if(!fin)
        return;

    fin->tipo = tipo;
    fin->duracion = duraciones[tipo];
    fin->tiempo = 0.0f;
    fin->alpha = 0.0f;
    SetMusicVolume(fin->musica, 0.0f);
    PlayMusicStream(fin->musica);
}

//Devuelve true cuando la pantalla final termino
bool ActualizarFinal(PantallaFinal *fin, float dt)
{
    if(!fin)
        return true;

    UpdateMusicStream(fin->musica);
    fin->tiempo += dt;

    if(fin->tiempo < FINAL_FADE)
        fin->alpha = fin->tiempo / FINAL_FADE;
    else if(fin->tiempo > (fin->duracion - FINAL_FADE))
    {
        fin->alpha = (fin->duracion - fin->tiempo) / FINAL_FADE;
        if(fin->alpha < 0.0f)
            fin->alpha = 0.0f;
    }
    else
        fin->alpha = 1.0f;

    //La musica entra y sale junto con la imagen
    SetMusicVolume(fin->musica, fin->alpha);

    if(fin->tiempo >= fin->duracion)
    {
        StopMusicStream(fin->musica);
        return true;
    }
    return false;
}

void DibujarFinal(const PantallaFinal *fin)
{
    ClearBackground(BLACK);

    if(!fin)
        return;

    Texture2D periodico = fin->periodicos[fin->tipo];
    float anchoOriginal = (float)periodico.width;
    float altoOriginal = (float)periodico.height;

    float escala = FINAL_ESCALA;
    if(escala <= 0.0f)
    {
        float escalaAlto = (GetScreenHeight() * FINAL_MARGEN) / altoOriginal;
        float escalaAncho = (GetScreenWidth() * FINAL_MARGEN) / anchoOriginal;
        escala = (escalaAlto < escalaAncho) ? escalaAlto : escalaAncho;
    }

    float ancho = anchoOriginal * escala;
    float alto = altoOriginal * escala;

    Rectangle origen = {0.0f, 0.0f, anchoOriginal, altoOriginal};
    Rectangle destino = {FINAL_POS_X - ancho / 2.0f, FINAL_POS_Y - alto / 2.0f, ancho, alto};

    DrawTexturePro(periodico, origen, destino, (Vector2){0.0f, 0.0f}, 0.0f, Fade(WHITE, fin->alpha));
}

void LiberarFinal(PantallaFinal *fin)
{
    if(!fin)
        return;

    for(int i = 0; i < FINAL_TOTAL; i++)
        UnloadTexture(fin->periodicos[i]);

    UnloadMusicStream(fin->musica);
}