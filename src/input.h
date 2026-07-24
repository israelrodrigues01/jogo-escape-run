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
    bool reiniciar;
    bool proximaFase;
    bool faseAnterior;
};

void inicializarInput(Personagem *jogador, Camera *camera);

const EstadoInput &obterEstadoInput();

void reiniciarInput();

#endif
