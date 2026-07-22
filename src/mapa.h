#ifndef MAPA_H
#define MAPA_H

#include <vector>
#include "textura.h"

// Representa uma plataforma (tile) do mapa.
// Todas as plataformas parecem IGUAIS visualmente — a flag
// "armadilha" é invisível ao jogador, é o que causa a
// "pegadinha" estilo Level Devil.
enum TipoComportamento {
    ESTATICO,
    ARMADILHA,
    DOMINO
};

struct Tile
{
    float x, y, z;  // posição central do tile no mundo
    TipoComportamento tipo; // O tile agora define seu próprio comportamento
};

// O mapa é uma lista de tiles. Usamos std::vector em vez de
// array fixo/dinâmico manual (como fizemos em C no Paint),
// já que agora estamos em C++.
extern std::vector<Tile> mapaAtual;

void atualizarComportamentoTiles(float deltaTempo, float jogadorX);
// Monta a fase 1 (exemplo simples com 1 armadilha escondida)
void carregarFase1();

// Desenha todos os tiles do mapa atual
void desenharMapa();

// Verifica colisão jogador-tile: retorna o índice do tile em
// que o jogador está pousado (Y compatível, X/Z dentro da área),
// ou -1 se não há tile sob o jogador (personagem cai).
// NÃO diferencia armadilha aqui — isso é decidido por quem chama,
// para permitir o efeito de "revelar" a armadilha só ao pisar.
int tileSobPersonagem(float px, float py, float pz);

void definirTexturaTile(const char* caminhoArquivo);

#endif
