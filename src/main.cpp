#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cstdio>
#include <cmath>
#include "globals.h"
#include "personagem.h"
#include "mapa.h"

// ===========================================================
// ESTADO GLOBAL DO JOGO
// ===========================================================
static Personagem jogador;
static int mortes = 0;
static int ultimoTempoMs = 0;

// Teclas pressionadas no momento (para movimento contínuo)
static bool teclaFrente = false;
static bool teclaTras = false;
static bool teclaEsquerda = false;
static bool teclaDireita = false;

// ===========================================================
// CÂMERA ORBITAL — controlada por clique+arraste do mouse
// ===========================================================
static float camAnguloHorizontal = 0.0f;  // graus, ao redor do jogador (eixo Y)
static float camAnguloVertical = 30.0f;
static float camDistancia = 4.0f;      // distância da câmera até o jogador

static bool primeiroMovimentoMouse = true;
static int ultimoMouseX = 0;
static int ultimoMouseY = 0;

static const float CAM_SENSIBILIDADE = 0.4f;
static const float CAM_ANGULO_VERTICAL_MIN = 5.0f;
static const float CAM_ANGULO_VERTICAL_MAX = 80.0f;

// ===========================================================
// CONFIGURAÇÃO DE ILUMINAÇÃO
// Requisito do enunciado: ambiente + difusa + especular
// ===========================================================
void configurarIluminacao()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Luz ambiente: ilumina tudo igualmente, sem direção,
    // simula luz "geral" da cena (evita partes 100% pretas)
    GLfloat luzAmbiente[] = {0.3f, 0.3f, 0.3f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbiente);

    // Luz difusa: espalha em todas as direções a partir da
    // superfície, dá volume/forma aos objetos
    GLfloat luzDifusa[] = {0.8f, 0.8f, 0.8f, 1.0f};
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);

    // Luz especular: cria o "brilho" característico em
    // superfícies lisas, depende do ângulo de visão
    GLfloat luzEspecular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular);

    // Posição da fonte de luz (luz direcional/pontual vinda de cima)
    GLfloat posicaoLuz[] = {2.0f, 5.0f, 3.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);

    // Habilita que glColor3f também defina o material
    // (simplifica não ter que chamar glMaterialfv toda hora)
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Propriedade especular do material-padrão (brilho)
    GLfloat materialEspecular[] = {0.25f, 0.25f, 0.25f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialEspecular);
    glMateriali(GL_FRONT, GL_SHININESS, 80);
}

// ===========================================================
// REINÍCIO DE FASE (ao cair em armadilha ou sair do mapa)
// ===========================================================
void reiniciarFase()
{
    mortes++;
    inicializarPersonagem(&jogador, 0.0f, 1.0f, 0.0f);
    printf("Voce morreu! Mortes: %d\n", mortes);
}

// ===========================================================
// ATUALIZAÇÃO DE FÍSICA E COLISÃO (chamada a cada frame)
// ===========================================================
void atualizarJogo(int valor)
{
    int tempoAtualMs = glutGet(GLUT_ELAPSED_TIME);
    float deltaTempo = (tempoAtualMs - ultimoTempoMs) / 1000.0f;
    ultimoTempoMs = tempoAtualMs;

    // Limita deltaTempo para evitar "saltos" grandes em travamentos
    if (deltaTempo > 0.1f)
        deltaTempo = 0.1f;

    // Movimento horizontal baseado nas teclas pressionadas
    jogador.andando = false;
    if (teclaFrente)
    {
        jogador.z -= VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 180.0f;
        jogador.andando = true;
    }
    if (teclaTras)
    {
        jogador.z += VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 0.0f;
        jogador.andando = true;
    }
    if (teclaEsquerda)
    {
        jogador.x -= VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = 90.0f;
        jogador.andando = true;
    }
    if (teclaDireita)
    {
        jogador.x += VELOCIDADE_ANDAR * deltaTempo;
        jogador.direcaoGraus = -90.0f;
        jogador.andando = true;
    }

    // Física (gravidade + animação de andar)
    atualizarPersonagem(&jogador, deltaTempo);

    // --- COLISÃO COM O CHÃO/PLATAFORMAS ---
    // Só verifica pouso quando o personagem está caindo ou parado
    // (velocidadeY <= 0), para não "grudar" no tile ao subir no pulo
    if (jogador.velocidadeY <= 0.0f)
    {
        int idx = tileSobPersonagem(jogador.x, jogador.y, jogador.z);

        if (idx >= 0)
        {
            const Tile &t = mapaAtual[idx];

            if (t.armadilha)
            {
                // A PEGADINHA: só revela que era falsa quando o
                // jogador já está prestes a pisar nela — deixa
                // ele cair através em vez de pousar
                jogador.noChao = false;
            }
            else
            {
                // Plataforma de verdade: pousa nela
                jogador.y = t.y + 0.1f + 0.001f;
                jogador.velocidadeY = 0.0f;
                jogador.noChao = true;
            }
        }
        else
        {
            jogador.noChao = false;
        }
    }

    // Caiu do mapa (Y muito baixo) → reinicia fase
    if (jogador.y < -10.0f)
    {
        reiniciarFase();
    }

    glutPostRedisplay();
    glutTimerFunc(16, atualizarJogo, 0); // ~60 fps
}

// ===========================================================
// CÂMERA — terceira pessoa simples, seguindo o jogador
// ===========================================================
void configurarCamera()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Projeção perspectiva (requisito do enunciado)
    gluPerspective(60.0, (double)WINDOW_WIDTH / WINDOW_HEIGHT, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Converte os ângulos de órbita (horizontal/vertical) em uma
    // posição de câmera ao redor do jogador, usando coordenadas
    // esféricas simples (mesma ideia de latitude/longitude).
    float anguloHRad = camAnguloHorizontal * (M_PI / 180.0f);
    float anguloVRad = camAnguloVertical * (M_PI / 180.0f);

    float camX = jogador.x + camDistancia * cosf(anguloVRad) * sinf(anguloHRad);
    float camY = jogador.y + 0.5f + camDistancia * sinf(anguloVRad);
    float camZ = jogador.z + camDistancia * cosf(anguloVRad) * cosf(anguloHRad);

    gluLookAt(
        camX, camY, camZ,                       // posição da câmera (orbitando)
        jogador.x, jogador.y + 0.5f, jogador.z, // ponto observado (o jogador)
        0.0, 1.0, 0.0                            // vetor "up"
    );
}

// ===========================================================
// DISPLAY
// ===========================================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    configurarCamera();

    // Reposiciona a luz a cada frame (relativa à câmera atual)
    GLfloat posicaoLuz[] = {2.0f, 5.0f, 3.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);

    desenharMapa();
    desenharPersonagem(&jogador);

    glutSwapBuffers();
}

// ===========================================================
// INPUT
// ===========================================================
void teclaPressionada(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
    case 'W':
        teclaFrente = true;
        break;
    case 's':
    case 'S':
        teclaTras = true;
        break;
    case 'a':
    case 'A':
        teclaEsquerda = true;
        break;
    case 'd':
    case 'D':
        teclaDireita = true;
        break;
    case ' ':
        pularPersonagem(&jogador);
        break;
    case 27: // ESC
        exit(0);
        break;
    }
}

void teclaSolta(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
    case 'W':
        teclaFrente = false;
        break;
    case 's':
    case 'S':
        teclaTras = false;
        break;
    case 'a':
    case 'A':
        teclaEsquerda = false;
        break;
    case 'd':
    case 'D':
        teclaDireita = false;
        break;
    }
}

void redimensionar(int largura, int altura)
{
    glViewport(0, 0, largura, altura);
}

// ===========================================================
// MOUSE — mover o cursor orbita a câmera ao redor do jogador
// (usa movimento passivo, sem precisar clicar — funciona melhor
// com touchpad, que nem sempre mantém o "clique segurado" durante
// o gesto de arrastar)
// ===========================================================
void mouseMovimentoPassivo(int x, int y)
{
    // No primeiro evento, só guarda a posição — evita um "salto"
    // brusco da câmera no instante em que a janela abre
    if (primeiroMovimentoMouse)
    {
        ultimoMouseX = x;
        ultimoMouseY = y;
        primeiroMovimentoMouse = false;
        return;
    }

    int deltaX = x - ultimoMouseX;
    int deltaY = y - ultimoMouseY;

    camAnguloHorizontal += deltaX * CAM_SENSIBILIDADE;
    camAnguloVertical += deltaY * CAM_SENSIBILIDADE;

    if (camAnguloVertical < CAM_ANGULO_VERTICAL_MIN)
        camAnguloVertical = CAM_ANGULO_VERTICAL_MIN;
    if (camAnguloVertical > CAM_ANGULO_VERTICAL_MAX)
        camAnguloVertical = CAM_ANGULO_VERTICAL_MAX;

    ultimoMouseX = x;
    ultimoMouseY = y;

    glutPostRedisplay();
}

// ===========================================================
// MAIN
// ===========================================================
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Level Devil 3D");

    glClearColor(0.694f, 0.471f, 0.255f, 1.0f); // laranja-marrom, tom do video de referencia

    // Remoção de superfícies ocultas (requisito do enunciado)
    glEnable(GL_DEPTH_TEST);

    configurarIluminacao();

    carregarFase1();
    inicializarPersonagem(&jogador, 0.0f, 1.0f, 0.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(redimensionar);
    glutKeyboardFunc(teclaPressionada);
    glutKeyboardUpFunc(teclaSolta);
    glutPassiveMotionFunc(mouseMovimentoPassivo);
    
    ultimoTempoMs = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(0, atualizarJogo, 0);

    glutMainLoop();
    return 0;
}
