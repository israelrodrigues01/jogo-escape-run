#ifndef CAMERA_H
#define CAMERA_H

#include "personagem.h"

struct Camera
{
    float anguloHorizontal;
    float anguloVertical;  
    float distancia;       
};

void inicializarCamera(Camera *cam);

void orbitarCamera(Camera *cam, int deltaX, int deltaY);

void redimensionarCamera(int largura, int altura);

void aplicarCamera(const Camera *cam, const Personagem *alvo);

#endif
