#include "mapa.h"
#include "globals.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

std::vector<Tile> mapaAtual;

void carregarFase1()
{
    mapaAtual.clear();

    // Chão inicial — sequência de tiles seguros para começar
    for (int i = 0; i < 4; i++)
    {
        Tile t;
        t.x = (float)i * TILE_SIZE;
        t.y = 0.0f;
        t.z = 0.0f;
        t.armadilha = false;
        mapaAtual.push_back(t);
    }

    // A ARMADILHA: parece uma plataforma normal, mas é falsa.
    // Visualmente idêntica às outras — só a flag muda.
    Tile armadilha;
    armadilha.x = 4.0f * TILE_SIZE;
    armadilha.y = 0.0f;
    armadilha.z = 0.0f;
    armadilha.armadilha = true;
    mapaAtual.push_back(armadilha);

    // Continuação segura depois da armadilha
    for (int i = 5; i < 9; i++)
    {
        Tile t;
        t.x = (float)i * TILE_SIZE;
        t.y = 0.0f;
        t.z = 0.0f;
        t.armadilha = false;
        mapaAtual.push_back(t);
    }
}

void desenharMapa()
{
    for (const Tile &t : mapaAtual)
    {
        glPushMatrix();
        glTranslatef(t.x, t.y, t.z);

        // IMPORTANTE: armadilha e plataforma normal têm a MESMA cor.
        // Se tivessem cores diferentes, não seria mais uma pegadinha.
        glColor3f(0.863f, 0.718f, 0.349f); // amarelo-areia, tom do video de referencia

        glPushMatrix();
        glScalef(TILE_SIZE, 0.2f, TILE_SIZE);
        glutSolidCube(1.0f);
        glPopMatrix();

        glPopMatrix();
    }
}

int tileSobPersonagem(float px, float py, float pz)
{
    // Mesmo princípio de "está dentro dessa área?" que usamos no
    // Paint (pickArea) — só que aqui é um teste de caixa (AABB)
    // em vez de ray casting, porque o tile é um retângulo alinhado
    // aos eixos, então a checagem fica mais simples.
    const float metadeTile = TILE_SIZE / 2.0f;
    const float tolerancia = 0.05f; // margem para detectar "logo acima"

    for (size_t i = 0; i < mapaAtual.size(); i++)
    {
        const Tile &t = mapaAtual[i];

        bool dentroX = (px >= t.x - metadeTile) && (px <= t.x + metadeTile);
        bool dentroZ = (pz >= t.z - metadeTile) && (pz <= t.z + metadeTile);

        // Considera "sobre o tile" se está logo acima da superfície dele
        float topoTile = t.y + 0.1f; // metade da altura do tile (0.2f/2)
        bool alturaCompativel = (py <= topoTile + tolerancia) && (py >= topoTile - tolerancia);

        if (dentroX && dentroZ && alturaCompativel)
        {
            return (int)i;
        }
    }

    return -1;
}
