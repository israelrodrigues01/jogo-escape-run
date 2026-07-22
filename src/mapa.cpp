#include "mapa.h"
#include "globals.h"
#include <cmath>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

std::vector<Tile> mapaAtual;

// Textura aplicada a todos os tiles do mapa (nullptr = usa cor sólida)
static Textura* TexturaTile = nullptr;

void definirTexturaTile(const char* caminhoArquivo)
{
    if (TexturaTile != nullptr)
    {
        delete TexturaTile;
        TexturaTile = nullptr;
    }

    Textura* novo = new Textura(caminhoArquivo);
    if (novo->valida())
    {
        TexturaTile = novo;
    }
    else
    {
        // Carregamento falhou: descarta e mantém o mapa com cor sólida
        delete novo;
    }
}

// -----------------------------------------------------------
// Desenha um cubo centrado na origem, com coordenadas de textura
// (UV) por face. glutSolidCube() NÃO gera UVs, então não dá pra
// aplicar textura nele diretamente — por isso esse desenho manual.
// -----------------------------------------------------------
static void desenharCuboTexturado(float largura, float altura, float profundidade)
{
    float sx = largura / 2.0f;
    float sy = altura / 2.0f;
    float sz = profundidade / 2.0f;

    glBegin(GL_QUADS);
        // Face frontal (+Z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-sx, -sy,  sz);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( sx, -sy,  sz);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( sx,  sy,  sz);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-sx,  sy,  sz);

        // Face traseira (-Z)
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-sx, -sy, -sz);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-sx,  sy, -sz);
        glTexCoord2f(0.0f, 1.0f); glVertex3f( sx,  sy, -sz);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( sx, -sy, -sz);

        // Face superior (+Y)
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-sx,  sy, -sz);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-sx,  sy,  sz);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( sx,  sy,  sz);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( sx,  sy, -sz);

        // Face inferior (-Y)
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-sx, -sy, -sz);
        glTexCoord2f(0.0f, 1.0f); glVertex3f( sx, -sy, -sz);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( sx, -sy,  sz);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-sx, -sy,  sz);

        // Face direita (+X)
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( sx, -sy, -sz);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( sx,  sy, -sz);
        glTexCoord2f(0.0f, 1.0f); glVertex3f( sx,  sy,  sz);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( sx, -sy,  sz);

        // Face esquerda (-X)
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-sx, -sy, -sz);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-sx, -sy,  sz);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-sx,  sy,  sz);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-sx,  sy, -sz);
    glEnd();
}

void atualizarComportamentoTiles(float deltaTempo, float jogadorX) {
    for (Tile &t : mapaAtual) {
        switch (t.tipo) {
            case ARMADILHA:
                if (fabs(jogadorX - t.x) < TILE_SIZE)
                    t.y -= VELOCIDADE_QUEDA_ARMADILHA * deltaTempo;
                break;
            case DOMINO:
                if (jogadorX > t.x && (jogadorX - t.x) > 0.26f)
                    t.y -= VELOCIDADE_QUEDA_RASTRO * deltaTempo;
                break;
            case ESTATICO:
            default:
                break;
        }
    }
}

void carregarFase1()
{
    mapaAtual.clear();

    // Chão inicial — sequência de tiles seguros para começar
    for (int i = -3; i < 10; i++) // coloquei para a plataforma iniciar em -3 em x npara ficar maior
    {
        Tile t;
        t.x = (float)i * TILE_SIZE;
        t.y = 0.0f;
        t.z = 0.0f;
        t.tipo = DOMINO;
        mapaAtual.push_back(t);
    }

    // A ARMADILHA: parece uma plataforma normal, mas é falsa.
    // Visualmente idêntica às outras — só a flag muda.
    Tile armadilha;
    armadilha.x = 10.0f * TILE_SIZE;
    armadilha.y = 0.0f;
    armadilha.z = 0.0f;
    armadilha.tipo = ARMADILHA;
    mapaAtual.push_back(armadilha);

    // Continuação segura depois da armadilha
    for (int i = 11; i < 13; i++) // coloquei para ir ate 13 para ficar maior a plataforma
    {
        Tile t;
        t.x = (float)i * TILE_SIZE;
        t.y = 0.0f;
        t.z = 0.0f;
        t.tipo = ESTATICO;
        mapaAtual.push_back(t);
    }
}

void desenharMapa()
{
    // Salva TODO o estado relacionado a lighting e textura antes de mexer nele
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT | GL_ENABLE_BIT);

    bool usaTextura = (TexturaTile != nullptr);
    glDisable(GL_COLOR_MATERIAL);

    if (usaTextura)
    {
        TexturaTile->use();
        GLfloat materialBranco[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_DIFFUSE, materialBranco);
        glMaterialfv(GL_FRONT, GL_AMBIENT, materialBranco);

        GLfloat materialSemBrilho[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, materialSemBrilho);
        glMateriali(GL_FRONT, GL_SHININESS, 0);
    }
    else
    {
        GLfloat materialAreiaDifuso[] = {0.863f, 0.718f, 0.349f, 1.0f};
        GLfloat materialAreiaAmbiente[] = {0.4f, 0.33f, 0.16f, 1.0f};

        glMaterialfv(GL_FRONT, GL_DIFFUSE, materialAreiaDifuso);
        glMaterialfv(GL_FRONT, GL_AMBIENT, materialAreiaAmbiente);

        GLfloat materialSemBrilho[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, materialSemBrilho);
        glMateriali(GL_FRONT, GL_SHININESS, 0);
    }

    float multiplicadorLargura = 1.7f;

    for (const Tile &t : mapaAtual)
    {
        glPushMatrix();
        glTranslatef(t.x, t.y, t.z);

        if (usaTextura)
            desenharCuboTexturado(TILE_SIZE, 0.2f, TILE_SIZE * multiplicadorLargura);
        else
        {
            glPushMatrix();
                glScalef(TILE_SIZE, 0.2f, TILE_SIZE * multiplicadorLargura);
                glutSolidCube(1.0f);
            glPopMatrix();
        }

        glPopMatrix();
    }

    glPopAttrib(); // restaura GL_COLOR_MATERIAL, GL_TEXTURE_2D, materiais etc. exatamente como estavam antes
}


int tileSobPersonagem(float px, float py, float pz)
{
    // Mesmo princípio de "está dentro dessa área?" que usamos no
    // Paint (pickArea) — só que aqui é um teste de caixa (AABB)
    // em vez de ray casting, porque o tile é um retângulo alinhado
    // aos eixos, então a checagem fica mais simples.
    const float multiplicadorLargura = 1.7f;
    const float metadeTile = (TILE_SIZE * multiplicadorLargura) / 2.0f;
    const float tolerancia = 0.05f; // margem para detectar "logo acima"

    for (size_t i = 0; i < mapaAtual.size(); i++)
    {
        const Tile &t = mapaAtual[i];

        bool dentroX = (px >= t.x - metadeTile) && (px <= t.x + metadeTile);
        bool dentroZ = (pz >= t.z - metadeTile) && (pz <= t.z + metadeTile);

        // Considera "sobre o tile" se está logo acima da superfície dele
        float topoTile = t.y + 0.1f; // metade da altura do tile (0.2f/2)
        float posicaoDosPes = py - 0.5f; //CORRIGI ESSA PARTE, POIS O BONECO ESTAVA COM A PERNA PARA DRENTRO DA PLATAFORMA
        // agora subtrai 0.5f (comprimento da perna) para calcular a colisão a partir da sola dos pés, e não a partir do quadril (py)
        bool alturaCompativel = (posicaoDosPes <= topoTile + tolerancia) && (posicaoDosPes >= topoTile - tolerancia);

        if (dentroX && dentroZ && alturaCompativel)
        {
            return (int)i;
        }
    }

    return -1;
}