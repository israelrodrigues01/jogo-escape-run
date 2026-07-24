#include "input.h"
#include <cstdlib>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

static EstadoInput estado = {false, false, false, false, false, false, false};

static Personagem *jogadorRef = nullptr;
static Camera *cameraRef = nullptr;

static bool primeiroMovimentoMouse = true;
static int ultimoMouseX = 0;
static int ultimoMouseY = 0;

static void teclaPressionada(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
    case 'W':
        estado.frente = true;
        break;
    case 's':
    case 'S':
        estado.tras = true;
        break;
    case 'a':
    case 'A':
        estado.esquerda = true;
        break;
    case 'd':
    case 'D':
        estado.direita = true;
        break;
    case 'r':
    case 'R':
        estado.reiniciar = true;
        break;
    case 'n':
    case 'N':
        estado.proximaFase = true;
        break;
    case 'b':
    case 'B':
        estado.faseAnterior = true;
        break;
    case ' ':
        if (jogadorRef)
            pularPersonagem(jogadorRef);
        break;
    case 27: // ESC
        exit(0);
        break;
    }
}

static void teclaSolta(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
    case 'W':
        estado.frente = false;
        break;
    case 's':
    case 'S':
        estado.tras = false;
        break;
    case 'a':
    case 'A':
        estado.esquerda = false;
        break;
    case 'd':
    case 'D':
        estado.direita = false;
        break;
    case 'r':
    case 'R':
        estado.reiniciar = false;
        break;
    case 'n':
    case 'N':
        estado.proximaFase = false;
        break;
    case 'b':
    case 'B':
        estado.faseAnterior = false;
        break;
    }
}

static void teclaEspecialPressionada(int key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
    case GLUT_KEY_UP:
        estado.frente = true;
        break;
    case GLUT_KEY_DOWN:
        estado.tras = true;
        break;
    case GLUT_KEY_LEFT:
        estado.esquerda = true;
        break;
    case GLUT_KEY_RIGHT:
        estado.direita = true;
        break;
    }
}

static void teclaEspecialSolta(int key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
    case GLUT_KEY_UP:
        estado.frente = false;
        break;
    case GLUT_KEY_DOWN:
        estado.tras = false;
        break;
    case GLUT_KEY_LEFT:
        estado.esquerda = false;
        break;
    case GLUT_KEY_RIGHT:
        estado.direita = false;
        break;
    }
}

static void mouseMovimentoPassivo(int x, int y)
{
    if (primeiroMovimentoMouse)
    {
        ultimoMouseX = x;
        ultimoMouseY = y;
        primeiroMovimentoMouse = false;
        return;
    }

    int deltaX = x - ultimoMouseX;
    int deltaY = y - ultimoMouseY;

    if (cameraRef)
        orbitarCamera(cameraRef, deltaX, deltaY);

    ultimoMouseX = x;
    ultimoMouseY = y;

    glutPostRedisplay();
}

void inicializarInput(Personagem *jogador, Camera *camera)
{
    jogadorRef = jogador;
    cameraRef = camera;

    glutKeyboardFunc(teclaPressionada);
    glutKeyboardUpFunc(teclaSolta);
    glutSpecialFunc(teclaEspecialPressionada);
    glutSpecialUpFunc(teclaEspecialSolta);
    glutPassiveMotionFunc(mouseMovimentoPassivo);
}

const EstadoInput &obterEstadoInput()
{
    return estado;
}

void reiniciarInput()
{
    estado.frente = false;
    estado.tras = false;
    estado.esquerda = false;
    estado.direita = false;
    estado.reiniciar = false;
    estado.proximaFase = false;
    estado.faseAnterior = false;
}
