#include "jogo.h"
#include "mapa.h"
#include "textura.h"
#include "input.h"
#include "iluminacao.h"
#include "globals.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <iostream>

static EstadoJogo *jogoAtual = nullptr;

bool faseVencida = false;
static const int VIDAS_INICIAIS = 5;

static void carregarFaseAtual(EstadoJogo *jogo)
{
    faseVencida = false;
    jogo->controlesInvertidos = (jogo->faseAtual == 3);
    jogo->portalX = 12.0f;
    jogo->portalZ = 0.0f;
    jogo->portalTeletransportado = false;
    reiniciarInput();

    if (jogo->faseAtual == 1)
        carregarFase1();
    else if (jogo->faseAtual == 2)
        carregarFaseBlocosCaindo();
    else if (jogo->faseAtual == 3)
        carregarFaseControlesInvertidos();
    else if (jogo->faseAtual == 4)
        carregarFaseQuatro();
    else if (jogo->faseAtual == 5)
        carregarFasePadraoEnganoso();
    else if (jogo->faseAtual == 6)
        carregarFasePortal();
    else
        carregarFasePlataformasAlternadas();

    inicializarPersonagem(&jogo->jogador, -3.0f, 1.0f, 0.0f);
}

static void desenharSombraPersonagem(const Personagem *jogador)
{
    int indiceTile = tileAbaixoPersonagem(jogador->x, jogador->y, jogador->z);
    if (indiceTile < 0)
        return;

    const Tile &tile = mapaAtual[indiceTile];
    const float alturaPlano = tile.y + 0.102f;
    const GLfloat plano[] = {0.0f, 1.0f, 0.0f, -alturaPlano};
    GLfloat luz[4];
    obterPosicaoLuz(luz);
    GLfloat matrizSombra[16];
    GLfloat produto = plano[0] * luz[0] + plano[1] * luz[1] +
                       plano[2] * luz[2] + plano[3] * luz[3];

    for (int coluna = 0; coluna < 4; coluna++)
    {
        for (int linha = 0; linha < 4; linha++)
        {
            matrizSombra[coluna * 4 + linha] =
                (linha == coluna ? produto : 0.0f) - luz[linha] * plano[coluna];
        }
    }

    const double metadeX = TILE_SIZE / 2.0;
    const double metadeZ = (TILE_SIZE * 1.7) / 2.0;
    GLdouble limiteEsquerdo[] = {1.0, 0.0, 0.0, -(tile.x - metadeX)};
    GLdouble limiteDireito[] = {-1.0, 0.0, 0.0, tile.x + metadeX};
    GLdouble limiteTras[] = {0.0, 0.0, 1.0, -(tile.z - metadeZ)};
    GLdouble limiteFrente[] = {0.0, 0.0, -1.0, tile.z + metadeZ};

    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
                 GL_LIGHTING_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT);

    glClipPlane(GL_CLIP_PLANE0, limiteEsquerdo);
    glClipPlane(GL_CLIP_PLANE1, limiteDireito);
    glClipPlane(GL_CLIP_PLANE2, limiteTras);
    glClipPlane(GL_CLIP_PLANE3, limiteFrente);
    glEnable(GL_CLIP_PLANE0);
    glEnable(GL_CLIP_PLANE1);
    glEnable(GL_CLIP_PLANE2);
    glEnable(GL_CLIP_PLANE3);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    glColor4f(0.08f, 0.08f, 0.08f, 0.35f);

    glPushMatrix();
    glMultMatrixf(matrizSombra);
    desenharPersonagem(jogador);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glPopAttrib();
}

static void desenharInterface(const EstadoJogo *jogo)
{
    std::string titulo;
    if (jogo->faseAtual == 1)
        titulo = "FASE 1 - NUNCA ACREDITE NO CAMINHO FACIL";
    else if (jogo->faseAtual == 2)
        titulo = "FASE 2 - NAO OLHE PARA TRAS";
    else if (jogo->faseAtual == 3)
        titulo = "FASE 3 - NEM TUDO E O QUE PARECE";
    else if (jogo->faseAtual == 4)
        titulo = "FASE 4 - UM PASSO DE CADA VEZ";
    else if (jogo->faseAtual == 5)
        titulo = "FASE 5 - APRENDA A DESCONFIAR";
    else if (jogo->faseAtual == 6)
        titulo = "FASE 6 - O FIM PODE SER O COMECO";
    else
        titulo = "FASE 7 - MANTENHA O RITMO, ESSA SERA SUA ULTIMA FASE";

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT |
                 GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, viewport[2], 0.0, viewport[3]);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2i(21, viewport[3] - 31);
    for (char c : titulo)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2i(20, viewport[3] - 30);
    for (char c : titulo)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

    std::string vidas = "VIDAS: " + std::to_string(jogo->vidas);
    int larguraVidas = 0;
    for (char c : vidas)
        larguraVidas += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, c);

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2i(viewport[2] - larguraVidas - 20, viewport[3] - 30);
    for (char c : vidas)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

    if (faseVencida || jogo->vidas <= 0)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.78f);
        glBegin(GL_QUADS);
            glVertex2i(viewport[2] / 2 - 260, viewport[3] / 2 - 90);
            glVertex2i(viewport[2] / 2 + 260, viewport[3] / 2 - 90);
            glVertex2i(viewport[2] / 2 + 260, viewport[3] / 2 + 90);
            glVertex2i(viewport[2] / 2 - 260, viewport[3] / 2 + 90);
        glEnd();

        std::string mensagem = faseVencida ? "VOCE VENCEU!" : "GAME OVER";
        std::string resumo = "MORTES: " + std::to_string(jogo->mortes);
        std::string reinicio = "PRESSIONE R PARA JOGAR NOVAMENTE";
        std::string linhas[] = {mensagem, resumo, reinicio};
        int alturas[] = {35, 0, -35};

        for (int i = 0; i < 3; i++)
        {
            int largura = 0;
            for (char c : linhas[i])
                largura += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, c);

            glColor3f(1.0f, 1.0f, 1.0f);
            glRasterPos2i(viewport[2] / 2 - largura / 2,
                          viewport[3] / 2 + alturas[i]);
            for (char c : linhas[i])
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        }
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

static void reiniciarFase(EstadoJogo *jogo)
{
    jogo->mortes++;
    jogo->vidas--;

    if (jogo->vidas > 0)
        carregarFaseAtual(jogo);
    else
        reiniciarInput();

    printf("Voce morreu! Vidas: %d\n", jogo->vidas);
}

static void reiniciarJogoCompleto(EstadoJogo *jogo)
{
    jogo->mortes = 0;
    jogo->vidas = VIDAS_INICIAIS;
    jogo->faseAtual = 1;
    jogo->ultimoTempoMs = glutGet(GLUT_ELAPSED_TIME);
    carregarFaseAtual(jogo);
}

static void desenharPortal(const ModeloOBJ &modelo, Textura* tex, float x, float z)
{
    if (!tex) return; 
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();

        tex->use();

    glDisable(GL_COLOR_MATERIAL);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat materialDifusoPortal[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDifusoPortal);

    GLfloat materialAmbientePortal[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbientePortal);

    GLfloat especularPortal[] = {0.2f, 0.2f, 0.2f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, especularPortal);
    glMateriali(GL_FRONT, GL_SHININESS, 10);

    glTranslatef(x, 0.1f, z - 0.10f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.6f, 0.6f, 0.6f);

    modelo.desenhar();

    glPopMatrix();
    glPopAttrib();
}

void inicializarJogo(EstadoJogo *jogo)
{
    jogoAtual = jogo;

    jogo->texturaPortal = nullptr;
    jogo->mortes = 0;
    jogo->vidas = VIDAS_INICIAIS;
    jogo->faseAtual = 1;
    jogo->ultimoTempoMs = glutGet(GLUT_ELAPSED_TIME);

    carregarFaseAtual(jogo);
    definirTexturaTile("imagens/PEDRA2.jpg");

    inicializarCamera(&jogo->camera);

    if (jogo->modeloPortal.carregar("objetos/minecraft_portal.obj"))
    {
        float minX = 1e9f, maxX = -1e9f;
        float minY = 1e9f, maxY = -1e9f;
        float minZ = 1e9f, maxZ = -1e9f;

        for (auto &v : jogo->modeloPortal.verticesFinais)
        {
            minX = std::min(minX, v.posicao.x); maxX = std::max(maxX, v.posicao.x);
            minY = std::min(minY, v.posicao.y); maxY = std::max(maxY, v.posicao.y);
            minZ = std::min(minZ, v.posicao.z); maxZ = std::max(maxZ, v.posicao.z);
        }

        printf("Bounding box: X[%.2f,%.2f] Y[%.2f,%.2f] Z[%.2f,%.2f]\n",
               minX, maxX, minY, maxY, minZ, maxZ);
        printf("Modelo OBJ carregado com sucesso!\n");

        jogo->texturaPortal = new Textura("imagens/portal_textura.png");
        printf("Textura do portal carregada com sucesso\n");
    }
    else
    {
        printf("ERRO: Nao foi possivel carregar o modelo OBJ!\n");
    }
        for(int i = 0; i < 6; i++) jogo->ceu[i] = nullptr;

        const char* arquivosceu[] = {"imagens/ceu_frente.jpg", "imagens/ceu_tras.jpg", "imagens/ceu_cima.jpg", "imagens/ceu_baixo.jpg", "imagens/ceu_dir.jpg", "imagens/ceu_esq.jpg"};
    for(int i = 0; i < 6; i++) {
        jogo->ceu[i] = new Textura(arquivosceu[i]);
        jogo->ceu[i]->configurarBordas(true);
    }
}

void verificarInteracaoPortal()
{
        if (faseVencida) return;
        EstadoJogo *jogo = jogoAtual;

    if (!jogo) return;

    float jogadorX = jogo->jogador.x;

    float jogadorZ = jogo->jogador.z;

    
    float deltaX = jogadorX - jogo->portalX;

    float deltaZ = jogadorZ - jogo->portalZ;

    float distancia = sqrt(deltaX * deltaX + deltaZ * deltaZ);

    float raioColisao = 0.35f;

    if (distancia < raioColisao && jogo->jogador.noChao)
    {
        if (jogo->faseAtual < 7)
        {
            jogo->faseAtual++;
            carregarFaseAtual(jogo);
            std::cout << "Fase " << jogo->faseAtual << ": alcance o portal novamente." << std::endl;
        }
        else
        {
            faseVencida = true;
            std::cout << "Parabens! Voce venceu a Fase 7!" << std::endl;
        }
    }

}

void atualizarJogo(int valor)
{
    (void)valor; 
    EstadoJogo *jogo = jogoAtual;
    Personagem &jogador = jogo->jogador;

    int tempoAtualMs = glutGet(GLUT_ELAPSED_TIME);
    float deltaTempo = (tempoAtualMs - jogo->ultimoTempoMs) / 1000.0f;
    jogo->ultimoTempoMs = tempoAtualMs;

        if (deltaTempo > 0.1f)
        deltaTempo = 0.1f;

    const EstadoInput &input = obterEstadoInput();

    if (input.proximaFase && jogo->faseAtual < 7)
    {
        jogo->faseAtual++;
        carregarFaseAtual(jogo);
    }
    else if (input.faseAnterior && jogo->faseAtual > 1)
    {
        jogo->faseAtual--;
        carregarFaseAtual(jogo);
    }

    if (faseVencida || jogo->vidas <= 0)
    {
        if (input.reiniciar)
            reiniciarJogoCompleto(jogo);

        glutPostRedisplay();
        glutTimerFunc(16, atualizarJogo, 0);
        return;
    }

            atualizarComportamentoTiles(deltaTempo, jogador.x);

        jogador.andando = false;
    float direcaoMovimento = jogo->controlesInvertidos ? -1.0f : 1.0f;

    if (input.frente)     {
        jogador.x += VELOCIDADE_ANDAR * deltaTempo * direcaoMovimento;
        jogador.direcaoGraus = direcaoMovimento > 0.0f ? 90.0f : -90.0f;
        jogador.andando = true;
    }
    if (input.tras)     {
        jogador.x -= VELOCIDADE_ANDAR * deltaTempo * direcaoMovimento;
        jogador.direcaoGraus = direcaoMovimento > 0.0f ? -90.0f : 90.0f;
        jogador.andando = true;
    }
    if (input.esquerda)     {
        jogador.z -= VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 180.0f;
        jogador.andando = true;
    }

    if (input.direita)     {
        jogador.z += VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 0.0f;
        jogador.andando = true;
    }

    if (jogo->faseAtual == 6 && !jogo->portalTeletransportado && jogador.x >= 9.0f)
    {
        jogo->portalX = -3.0f;
        jogo->portalTeletransportado = true;
    }

        atualizarPersonagem(&jogador, deltaTempo);

                if (jogador.velocidadeY <= 0.0f)
    {
        int idx = tileSobPersonagem(jogador.x, jogador.y, jogador.z);

        if (idx >= 0)
        {
            const Tile &t = mapaAtual[idx];

            if (t.tipo == ARMADILHA) 
            {
                            jogador.noChao = false;
            }
            else 
            {
                            jogador.y = t.y + 0.1f + 0.5f + 0.001f;
                jogador.velocidadeY = 0.0f;
                jogador.noChao = true;
            }
        }
    else
    {
        jogador.noChao = false;
    }
    }

        if (jogador.y < -10.0f)
    {
        reiniciarFase(jogo);
    }

    verificarInteracaoPortal();

    glutPostRedisplay();
    glutTimerFunc(16, atualizarJogo, 0); }

void desenharCena(const EstadoJogo *jogo)
{
    aplicarCamera(&jogo->camera, &jogo->jogador);

        glPushMatrix();
        glTranslatef(jogo->jogador.x, jogo->jogador.y, jogo->jogador.z);
    
    desenharSkybox(jogo, 500.0f); 
    glPopMatrix();

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    atualizarPosicaoLuz();

    desenharMapa();

    desenharSombraPersonagem(&jogo->jogador);

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_COLOR_MATERIAL);

    desenharPersonagem(&jogo->jogador);


    desenharPortal(jogo->modeloPortal, jogo->texturaPortal, jogo->portalX, jogo->portalZ);

    desenharInterface(jogo);
}



void desenharSkybox(const EstadoJogo *jogo, float s) {
    
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glColor3f(1.0f, 1.0f, 1.0f);

            jogo->ceu[0]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(-s, -s,  s);
        glTexCoord2f(1,0); glVertex3f( s, -s,  s);
        glTexCoord2f(1,1); glVertex3f( s,  s,  s);
        glTexCoord2f(0,1); glVertex3f(-s,  s,  s);
    glEnd();

        jogo->ceu[1]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(1,0); glVertex3f(-s, -s, -s);
        glTexCoord2f(0,0); glVertex3f( s, -s, -s);
        glTexCoord2f(0,1); glVertex3f( s,  s, -s);
        glTexCoord2f(1,1); glVertex3f(-s,  s, -s);
    glEnd();

        jogo->ceu[2]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(-s,  s, -s);
        glTexCoord2f(1,0); glVertex3f( s,  s, -s);
        glTexCoord2f(1,1); glVertex3f( s,  s,  s);
        glTexCoord2f(0,1); glVertex3f(-s,  s,  s);
    glEnd();

        jogo->ceu[3]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,1); glVertex3f(-s, -s, -s);
        glTexCoord2f(1,1); glVertex3f( s, -s, -s);
        glTexCoord2f(1,0); glVertex3f( s, -s,  s);
        glTexCoord2f(0,0); glVertex3f(-s, -s,  s);
    glEnd();

        jogo->ceu[4]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f( s, -s, -s);
        glTexCoord2f(1,0); glVertex3f( s, -s,  s);
        glTexCoord2f(1,1); glVertex3f( s,  s,  s);
        glTexCoord2f(0,1); glVertex3f( s,  s, -s);
    glEnd();

        jogo->ceu[5]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(1,0); glVertex3f(-s, -s, -s);
        glTexCoord2f(0,0); glVertex3f(-s, -s,  s);
        glTexCoord2f(0,1); glVertex3f(-s,  s,  s);
        glTexCoord2f(1,1); glVertex3f(-s,  s, -s);
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glPopAttrib();
}

void finalizarJogo(EstadoJogo *jogo) {
    for (int i = 0; i < 6; i++) {
        if (jogo->ceu[i] != nullptr) {
            delete jogo->ceu[i];
            jogo->ceu[i] = nullptr;
        }
    }

    delete jogo->texturaPortal;
    jogo->texturaPortal = nullptr;
    liberarTexturaTile();
}
