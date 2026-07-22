#ifndef INPUT_H
#define INPUT_H

#include "personagem.h"
#include "camera.h"

struct EstadoInput
{
    bool frente;
    bool tras;
    bool esquerda;
    bool direita;
};

void inicializarInput(Personagem *jogador, Camera *camera);

const EstadoInput &obterEstadoInput();

#endif