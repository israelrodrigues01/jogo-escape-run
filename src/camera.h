#ifndef CAMERA_H
#define CAMERA_H

#include "personagem.h"

struct Camera
{
    float anguloHorizontal; // graus, em torno do eixo Y
    float anguloVertical;   // graus, de 0  até 90 
    float distancia;        // distância da câmera até o alvo
};

void inicializarCamera(Camera *cam);

void orbitarCamera(Camera *cam, int deltaX, int deltaY);

void aplicarCamera(const Camera *cam, const Personagem *alvo);

#endif