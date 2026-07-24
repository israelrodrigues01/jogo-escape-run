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
    DOMINO,
    QUEDA_ATRASADA
};

enum EstadoTile {
    ESTAVEL,
    ACIONADO,
    CAINDO,
    CAIDO
};

struct Tile
{
    float x, y, z;  // posição central do tile no mundo
    TipoComportamento tipo; // O tile agora define seu próprio comportamento
    EstadoTile estado;
    float tempoAcionado;
};

// O mapa é uma lista de tiles. Usamos std::vector em vez de
// array fixo/dinâmico manual (como fizemos em C no Paint),
// já que agora estamos em C++.
extern std::vector<Tile> mapaAtual;

void atualizarComportamentoTiles(float deltaTempo, float jogadorX);
// Monta as fases do jogo
void carregarFase1();
void carregarFaseBlocosCaindo();
void carregarFaseControlesInvertidos();
void carregarFaseQuatro();
void carregarFasePadraoEnganoso();
void carregarFasePortal();
void carregarFasePlataformasAlternadas();

// Desenha todos os tiles do mapa atual
void desenharMapa();

// Verifica colisão jogador-tile: retorna o índice do tile em
// que o jogador está pousado (Y compatível, X/Z dentro da área),
// ou -1 se não há tile sob o jogador (personagem cai).
// NÃO diferencia armadilha aqui — isso é decidido por quem chama,
// para permitir o efeito de "revelar" a armadilha só ao pisar.
int tileSobPersonagem(float px, float py, float pz);

int tileAbaixoPersonagem(float px, float py, float pz);

void definirTexturaTile(const char* caminhoArquivo);
void liberarTexturaTile();

#endif
