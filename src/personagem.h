#ifndef PERSONAGEM_H
#define PERSONAGEM_H

// Representa o boneco palito (estilo Minecraft, cabeça esférica).
// Posição é do TRONCO (peça raiz da hierarquia de transformações).
// Braços e pernas são desenhados relativos a essa posição.
struct Personagem
{
    // Posição no mundo (x, y, z)
    float x, y, z;

    // Velocidade vertical (para física de pulo/gravidade)
    float velocidadeY;

    // Está no chão? (controla se pode pular)
    bool noChao;

    // Direção que está olhando, em graus (0 = para +Z, 90 = para +X)
    float direcaoGraus;

    // Fase da animação de andar (usada dentro de sin() para
    // calcular o ângulo de balanço de braços/pernas)
    float faseAnimacao;

    // Se está se movendo (controla se anima ou fica parado)
    bool andando;
};

// Inicializa o personagem em uma posição inicial
void inicializarPersonagem(Personagem *p, float x, float y, float z);

// Atualiza física (gravidade, posição Y) e avança a fase de animação.
// deltaTempo é o tempo em segundos desde o último frame.
void atualizarPersonagem(Personagem *p, float deltaTempo);

// Faz o personagem pular, se estiver no chão
void pularPersonagem(Personagem *p);

// Desenha o boneco palito inteiro (tronco, cabeça, braços, pernas)
// usando hierarquia de transformações (glPushMatrix/glPopMatrix)
void desenharPersonagem(const Personagem *p);

#endif
