#include "personagem.h"
#include "globals.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>

// ===========================================================
// CONSTANTES DE PROPORÇÃO DO BONECO
// Tudo relativo ao tronco, que é a peça "raiz" da hierarquia.
// ===========================================================
static const float TRONCO_ALTURA = 0.6f;
static const float TRONCO_LARGURA = 0.3f;
static const float TRONCO_PROFUNDIDADE = 0.2f;

static const float CABECA_RAIO = 0.18f;

static const float MEMBRO_COMPRIMENTO = 0.5f;
static const float MEMBRO_ESPESSURA = 0.12f;

static const float AMPLITUDE_BALANCO = 35.0f; // graus máximos de balanço
static const float VELOCIDADE_ANIMACAO = 6.0f; // velocidade da fase

static void aplicarMaterialPersonagem(float r, float g, float b)
{
    GLfloat ambiente[] = {r * 0.35f, g * 0.35f, b * 0.35f, 1.0f};
    GLfloat difuso[] = {r, g, b, 1.0f};
    GLfloat especular[] = {0.25f, 0.25f, 0.25f, 1.0f};

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambiente);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, difuso);
    glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
    glMateriali(GL_FRONT, GL_SHININESS, 24);
}

void inicializarPersonagem(Personagem *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
    p->velocidadeY = 0.0f;
    p->noChao = false;
    p->direcaoGraus = 90.0f;// alterei para 90 graus para que o personagem ja comece olhando para plataforma e nao de lado como estava    
    p->faseAnimacao = 0.0f;
    p->andando = false;
}

void atualizarPersonagem(Personagem *p, float deltaTempo)
{
    // Física: gravidade sempre puxa para baixo
    p->velocidadeY += GRAVIDADE * deltaTempo;
    p->y += p->velocidadeY * deltaTempo;

    // Avança a fase de animação só se estiver andando
    if (p->andando)
    {
        p->faseAnimacao += VELOCIDADE_ANIMACAO * deltaTempo;
    }
    else
    {
        // Volta gradualmente para postura neutra quando parado
        p->faseAnimacao = 0.0f;
    }
}

void pularPersonagem(Personagem *p)
{
    if (p->noChao)
    {
        p->velocidadeY = FORCA_PULO;
        p->noChao = false;
    }
}

// -----------------------------------------------------------
// Desenha um "membro" (braço ou perna): um cubo fino e comprido,
// pivotando a partir do topo (ombro/quadril).
//
// anguloBalanco: ângulo de rotação em torno do eixo X (graus)
// offsetX: deslocamento lateral a partir do centro do tronco
//          (negativo = esquerda, positivo = direita)
// origemY: altura de onde o membro começa (ombro ou quadril)
// -----------------------------------------------------------
static void desenharMembro(float offsetX, float origemY, float anguloBalanco, float r, float g, float b)
{
    glPushMatrix();

    // Move até o ponto de pivô (ombro/quadril)
    glTranslatef(offsetX, origemY, 0.0f);

    // Rotaciona em torno do eixo X — isso simula o "balanço" para
    // frente/trás, como uma perna ou braço andando
    glRotatef(anguloBalanco, 1.0f, 0.0f, 0.0f);

    // Desenha o membro "pendurado" abaixo do pivô.
    // Precisamos deslocar para baixo metade do comprimento,
    // porque glScalef/glutSolidCube desenha centrado na origem.
    glTranslatef(0.0f, -MEMBRO_COMPRIMENTO / 2.0f, 0.0f);

    aplicarMaterialPersonagem(r, g, b);

    glPushMatrix();
    glScalef(MEMBRO_ESPESSURA, MEMBRO_COMPRIMENTO, MEMBRO_ESPESSURA);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPopMatrix();
}

void desenharPersonagem(const Personagem *p)
{
    glPushMatrix();

    // Move para a posição do personagem no mundo
    glTranslatef(p->x, p->y, p->z);

    // Rotaciona o boneco inteiro para a direção que está olhando
    glRotatef(p->direcaoGraus, 0.0f, 1.0f, 0.0f);

    // Calcula o ângulo de balanço dos membros usando seno —
    // braço/perna esquerdo e direito ficam em fases opostas
    float anguloEsquerdo = sinf(p->faseAnimacao) * AMPLITUDE_BALANCO;
    float anguloDireito = -anguloEsquerdo;

    // --- TRONCO (peça raiz) ---
    glPushMatrix();

    aplicarMaterialPersonagem(0.08f, 0.20f, 0.42f);


    glTranslatef(0.0f, TRONCO_ALTURA / 2.0f, 0.0f);
    glPushMatrix();
    glScalef(TRONCO_LARGURA, TRONCO_ALTURA, TRONCO_PROFUNDIDADE);
    glutSolidCube(1.0f);
    glPopMatrix();
    glPopMatrix();

    // --- CABEÇA (esfera, filha do tronco) ---
    glPushMatrix();

    aplicarMaterialPersonagem(0.76f, 0.52f, 0.34f);

    glTranslatef(0.0f, TRONCO_ALTURA + CABECA_RAIO, 0.0f);
    glutSolidSphere(CABECA_RAIO, 16, 16);
    glPopMatrix();

    // --- BRAÇOS (filhos do tronco, pivotam no ombro) ---
    float ombroY = TRONCO_ALTURA * 0.85f;
    desenharMembro(-(TRONCO_LARGURA / 2.0f + MEMBRO_ESPESSURA / 2.0f), ombroY, anguloEsquerdo, 0.76f, 0.52f, 0.34f);
    desenharMembro(+(TRONCO_LARGURA / 2.0f + MEMBRO_ESPESSURA / 2.0f), ombroY, anguloDireito, 0.76f, 0.52f, 0.34f);

    // --- PERNAS (filhas do tronco, pivotam no quadril) ---
    float quadrilY = 0.0f;
    desenharMembro(-(TRONCO_LARGURA / 4.0f), quadrilY, anguloDireito, 0.12f, 0.12f, 0.14f);
    desenharMembro(+(TRONCO_LARGURA / 4.0f), quadrilY, anguloEsquerdo, 0.12f, 0.12f, 0.14f);

    glPopMatrix();
}
