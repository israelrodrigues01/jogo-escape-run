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

// Ponteiro para o estado atual. Existe só para permitir que
// atualizarJogo() seja um callback livre de GLUT (assinatura
// void(int), sem espaço para receber o EstadoJogo por parâmetro).
// Definido em inicializarJogo(), usado por atualizarJogo().
static EstadoJogo *jogoAtual = nullptr;

bool faseVencida = false;

// -----------------------------------------------------------
// Reinício de fase (ao cair em armadilha ou sair do mapa)
// -----------------------------------------------------------
static void reiniciarFase(EstadoJogo *jogo)
{
    jogo->mortes++;
    carregarFase1(); // a armadilha volta ao lugar quando o jogador morre
    inicializarPersonagem(&jogo->jogador, -3.0f, 1.0f, 0.0f);
    printf("Voce morreu! Mortes: %d\n", jogo->mortes);
}

// -----------------------------------------------------------
// Desenho do portal (modelo OBJ importado)
// -----------------------------------------------------------
static void desenharPortal(const ModeloOBJ &modelo, Textura* tex)
{
    if (!tex) return; //se a textura não foi carregada, não desenha

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();

    // LIGA A TEXTURA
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

    glTranslatef(12.0f, 0.1f, 0.0f - 0.10f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.6f, 0.6f, 0.6f);

    // Desenha o modelo 3D aplicando a textura por cima
    modelo.desenhar();

    glPopMatrix();
    glPopAttrib();
}

// -----------------------------------------------------------
// Inicialização
// -----------------------------------------------------------
void inicializarJogo(EstadoJogo *jogo)
{
    jogoAtual = jogo;

    jogo->mortes = 0;
    jogo->ultimoTempoMs = glutGet(GLUT_ELAPSED_TIME);

    carregarFase1();
    definirTexturaTile("imagens/PEDRA2.jpg");

    inicializarPersonagem(&jogo->jogador, -3.0f, 1.0f, 0.0f);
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
    // Inicializa o array do ceubox para garantir que comece vazio
    for(int i = 0; i < 6; i++) jogo->ceu[i] = nullptr;

    // Carrega cada face e configura o CLAMP_TO_EDGE
    const char* arquivosceu[] = {"imagens/ceu_frente.jpg", "imagens/ceu_tras.jpg", "imagens/ceu_cima.jpg", "imagens/ceu_baixo.jpg", "imagens/ceu_dir.jpg", "imagens/ceu_esq.jpg"};
    for(int i = 0; i < 6; i++) {
        jogo->ceu[i] = new Textura(arquivosceu[i]);
        jogo->ceu[i]->configurarBordas(true);
    }
}

// -----------------------------------------------------------
// Atualização por frame: física, movimento e colisão
// -----------------------------------------------------------
void verificarInteracaoPortal()
{
    // Se já venceu, não precisa checar de novo
    if (faseVencida) return;
    // Acessa o jogo atual e o jogador diretamente
    EstadoJogo *jogo = jogoAtual;

    if (!jogo) return;

    float jogadorX = jogo->jogador.x;

    float jogadorZ = jogo->jogador.z;

    // Calcula a distância entre o jogador e o portal (plano X e Z)

    float deltaX = jogadorX - PORTAL_X;

    float deltaZ = jogadorZ - PORTAL_Z;

    float distancia = sqrt(deltaX * deltaX + deltaZ * deltaZ);

    float raioColisao = 0.35f;

    if (distancia < raioColisao)
    {
        faseVencida = true;

        std::cout << "Parabens! Voce venceu a Fase 1!" << std::endl;
    }

}

void atualizarJogo(int valor)
{
    (void)valor; // exigido pela assinatura do glutTimerFunc, não usado aqui

    EstadoJogo *jogo = jogoAtual;
    Personagem &jogador = jogo->jogador;

    int tempoAtualMs = glutGet(GLUT_ELAPSED_TIME);
    float deltaTempo = (tempoAtualMs - jogo->ultimoTempoMs) / 1000.0f;
    jogo->ultimoTempoMs = tempoAtualMs;

    // Limita deltaTempo para evitar "saltos" grandes em travamentos
    if (deltaTempo > 0.1f)
        deltaTempo = 0.1f;

    // Plataformas que caem: armadilha cede quando o jogador chega
    // perto; as demais desabam depois que ele já passou por cima
    atualizarComportamentoTiles(deltaTempo, jogador.x);

    // Movimento horizontal a partir das teclas pressionadas
    const EstadoInput &input = obterEstadoInput();
    jogador.andando = false;

    if (input.frente) // W -> anda para a frente na ponte (aumenta X)
    {
        jogador.x += VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 90.0f;
        jogador.andando = true;
    }
    if (input.tras) // S -> anda para trás na ponte (diminui X)
    {
        jogador.x -= VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = -90.0f;
        jogador.andando = true;
    }
    if (input.esquerda) // A -> vai para o fundo do cenário (diminui Z)
    {
        jogador.z -= VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 180.0f;
        jogador.andando = true;
    }
    if (input.direita) // D -> vem para a frente do cenário (aumenta Z)
    {
        jogador.z += VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 0.0f;
        jogador.andando = true;
    }

    // Física (gravidade + animação de andar)
    atualizarPersonagem(&jogador, deltaTempo);

    // --- Colisão com o chão/plataformas ---
    // Só verifica pouso quando o personagem está caindo ou parado
    // (velocidadeY <= 0), para não "grudar" no tile ao subir no pulo
    if (jogador.velocidadeY <= 0.0f)
    {
        int idx = tileSobPersonagem(jogador.x, jogador.y, jogador.z);

        if (idx >= 0)
        {
            const Tile &t = mapaAtual[idx];

            if (t.tipo == ARMADILHA) 
            {
            // Se for armadilha, o personagem não pousa (noChao = false)
                jogador.noChao = false;
            }
            else 
            {
            // Se for ESTATICO ou RASTRO, ele pousa normalmente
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

    // Caiu do mapa (Y muito baixo) -> reinicia fase
    if (jogador.y < -10.0f)
    {
        reiniciarFase(jogo);
    }

    verificarInteracaoPortal();

    glutPostRedisplay();
    glutTimerFunc(16, atualizarJogo, 0); // ~60 fps
}

// -----------------------------------------------------------
// Desenho da cena
// -----------------------------------------------------------
void desenharCena(const EstadoJogo *jogo)
{
    aplicarCamera(&jogo->camera, &jogo->jogador);

    //Desenha o Skybox
    glPushMatrix();
    // Centraliza o Skybox no jogador, já que a câmera orbita ao redor dele
    glTranslatef(jogo->jogador.x, jogo->jogador.y, jogo->jogador.z);
    
    desenharSkybox(jogo, 500.0f); 
    glPopMatrix();

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    atualizarPosicaoLuz();

    desenharMapa();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_COLOR_MATERIAL);

    GLfloat especularBoneco[] = {0.8f, 0.8f, 0.8f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, especularBoneco);
    glMateriali(GL_FRONT, GL_SHININESS, 100);

    desenharPersonagem(&jogo->jogador);


    desenharPortal(jogo->modeloPortal, jogo->texturaPortal);

     if (faseVencida) ////////////////
    {
        // Desativa iluminação temporariamente para o texto não sofrer com sombras
        glDisable(GL_LIGHTING);

        // Define a cor do texto
        glColor3f(1.0f, 0.0f, 0.0f);

        // Posiciona o texto um pouco acima da cabeça do jogador
        // (Adicionamos +2.0f no Y para o texto flutuar acima do boneco)
        glRasterPos3f(jogo->jogador.x, jogo->jogador.y + 2.0f, jogo->jogador.z);

        std::string mensagem = "FASE 1 CONCLUIDA!";
        for (char c : mensagem)
        {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        }

        // Reativa a iluminação para o próximo frame continuar correto
        glEnable(GL_LIGHTING);
    }
}


//skybox

void desenharSkybox(const EstadoJogo *jogo, float s) {
    
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glColor3f(1.0f, 1.0f, 1.0f);

    // Cada face recebe sua textura
    // Frente (+Z)
    jogo->ceu[0]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(-s, -s,  s);
        glTexCoord2f(1,0); glVertex3f( s, -s,  s);
        glTexCoord2f(1,1); glVertex3f( s,  s,  s);
        glTexCoord2f(0,1); glVertex3f(-s,  s,  s);
    glEnd();

    // Trás (-Z)
    jogo->ceu[1]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(1,0); glVertex3f(-s, -s, -s);
        glTexCoord2f(0,0); glVertex3f( s, -s, -s);
        glTexCoord2f(0,1); glVertex3f( s,  s, -s);
        glTexCoord2f(1,1); glVertex3f(-s,  s, -s);
    glEnd();

    // Cima (+Y)
    jogo->ceu[2]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(-s,  s, -s);
        glTexCoord2f(1,0); glVertex3f( s,  s, -s);
        glTexCoord2f(1,1); glVertex3f( s,  s,  s);
        glTexCoord2f(0,1); glVertex3f(-s,  s,  s);
    glEnd();

    // Baixo (-Y)
    jogo->ceu[3]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,1); glVertex3f(-s, -s, -s);
        glTexCoord2f(1,1); glVertex3f( s, -s, -s);
        glTexCoord2f(1,0); glVertex3f( s, -s,  s);
        glTexCoord2f(0,0); glVertex3f(-s, -s,  s);
    glEnd();

    // Direita (+X)
    jogo->ceu[4]->use();
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f( s, -s, -s);
        glTexCoord2f(1,0); glVertex3f( s, -s,  s);
        glTexCoord2f(1,1); glVertex3f( s,  s,  s);
        glTexCoord2f(0,1); glVertex3f( s,  s, -s);
    glEnd();

    // Esquerda (-X)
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
}