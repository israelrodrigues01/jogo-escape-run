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
    int ultimoTempoMs; // timestamp do último frame, em ms (GLUT_ELAPSED_TIME)
};

extern bool faseVencida;
const float PORTAL_X = 12.0f;
const float PORTAL_Z = 0.0f;

// Prepara o estado inicial do jogo: carrega a fase 1, posiciona o
// jogador e a câmera, define a textura dos tiles e carrega o
// modelo do portal. Chamar uma única vez, depois de criar a janela
// do GLUT (a textura e o modelo precisam de um contexto OpenGL
// válido para carregar).
void inicializarJogo(EstadoJogo *jogo);

// Callback de timer do GLUT (~60 fps). Atualiza física, colisão e
// movimento, e reagenda a si mesmo via glutTimerFunc.
//
// IMPORTANTE: o GLUT exige a assinatura exata void(int) para
// callbacks de timer — não dá para passar o EstadoJogo* como
// parâmetro extra. Por isso o estado é acessado internamente por
// um ponteiro guardado em jogo.cpp; chame inicializarJogo(&jogo)
// ANTES de registrar o primeiro glutTimerFunc(0, atualizarJogo, 0).
void verificarInteracaoPortal();
void atualizarJogo(int valor);

// Desenha a cena inteira do jogo: posiciona a câmera, reposiciona
// a luz, e desenha mapa, personagem e portal. Chamar dentro do
// display() do GLUT, entre o glClear e o glutSwapBuffers.
void desenharCena(const EstadoJogo *jogo);
void desenharSkybox(const EstadoJogo *jogo, float s);
void finalizarJogo(EstadoJogo *jogo);

#endif