#ifndef JOGO_H
#define JOGO_H

#include "personagem.h"
#include "camera.h"
#include "carregar_obj.h"
#include "textura.h"


struct EstadoJogo
{
    Personagem jogador;
    Camera camera;
    ModeloOBJ modeloPortal;
    Textura *ceu[6];
    Textura *texturaPortal;
    int mortes;
    int vidas;
    int faseAtual;
    bool controlesInvertidos;
    float portalX, portalZ;
    bool portalTeletransportado;
    int ultimoTempoMs; 
};

extern bool faseVencida;

void inicializarJogo(EstadoJogo *jogo);

void verificarInteracaoPortal();
void atualizarJogo(int valor);

void desenharCena(const EstadoJogo *jogo);
void desenharSkybox(const EstadoJogo *jogo, float s);
void finalizarJogo(EstadoJogo *jogo);

#endif
