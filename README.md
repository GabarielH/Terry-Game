# TERRY 
## Videojuego 3D de Terror y Supervivencia

Videojuego tridimensional en primera persona
desarrollado en lenguaje **C** con **Raylib** y
shaders personalizados en **OpenGL 3.3 Core (GLSL)**
como proyecto final de la experiencia educativa
**Graficación por Computadora**

---

## Descripción del Proyecto

Tras una serie de desapariciones reportadas en
la prensa local, el jugador llega en su vehículo
a la entrada de un bosque nocturno. Al cruzar el
túnel hacia el interior, el camino detrás se
bloquea y comienza una cuenta regresiva de 
**4 minutos**. El objetivo es sobrevivir a la
persecución de **Terry**, recolectando
botiquines de primeros auxilios y evitando
caer más de tres veces antes de que se abra
nuevamente la salida.

### Características Técnicas Principales
* **Cinemática Introductoria:** Cola enlazada (FIFO) de 5 escenas con recortes de periódico, narración en audio, música de fondo y transiciones *fade-in / fade-out*.
* **Iluminación en GLSL (`#version 330`):** Penumbra ambiental nocturna combinada con los dos focos del vehículo estacionado y la linterna direccional del jugador acompañada de un haz volumétrico aditivo.
* **Inteligencia Artificial por Estados:** Patrullaje aleatorio, detección por proximidad con persecución y audio dinámico, y ataque cuerpo a cuerpo con animación esquelética (`Terry.glb`).
* **Gestión de Memoria y Estructuras de Datos:** Listas ligadas para el bosque procedural con *distance culling* a 60 m, colas dinámicas para escenas y máquinas de estados para el flujo de pantallas.

---

## Autor y Mantenimiento

* **Héctor Gabriel Nolasco Cantarell** 
— [@GabarielH](https://github.com/GabarielH)  
  Facultad de Ingeniería Eléctrica y Electrónica — Universidad Veracruzana 2026

> **Estado y mantenimiento del proyecto:** 
> Este repositorio es mantenido, actualizado y 
> gestionado exclusivamente por su autor **Héctor Gabriel Nolasco Cantarell**.
> No se aceptan modificaciones externas sin autorización previa,
> salvo los permisos de revisión académica otorgados para su evaluación.
---
## Estructura del Repositorio

```text
ProyectoFinal_HGNC/
├── src/                  #Código fuente y encabezados
│   ├── main.c            #Bucle principal (60 FPS) y máquina de estados global
│   ├── menu.c/menu.h     #Menú principal, fuentes temáticas y partículas de sangre
│   ├── cinematica.c/.h   #Cola FIFO de escenas narrativas
│   ├── jugador.c/.h      #Cámara 3D, movimiento, sprint, vida, HUD y sonido de pasos
│   ├── escenario.c/.h    #Bosque procedural, colisiones, shaders, linterna, IA y temporizador
│   └── final.c/.h        #Pantallas de desenlace
├── assets/               #Recursos multimedia del proyecto
│   ├── audios/           #Pistas en formato .ogg 
│   ├── cinematica/       #Texturas de recortes de periódico
│   ├── fuentes/          #Tipografías TTF 
│   ├── menu/             #Recursos gráficos del menú principal
│   ├── modelos/          #Modelos 3D en formato .glb
│   ├── shaders/          #Shaders en GLSL 
│   └── texturas/         #Texturas del terreno y carretera 
├── doc/                  #Documentación técnica en PDF y diagramas de arquitectura
├── CMakeLists.txt        #Configuración de compilación con CMake
└── README.md             #Guía de instalación, compilación y controles