#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include "globals.h"
#include "jogo.h"
#include "input.h"
#include "iluminacao.h"

static EstadoJogo jogo;

// ===========================================================
// DISPLAY
// ===========================================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    desenharCena(&jogo);
    glutSwapBuffers();
}

void redimensionar(int largura, int altura)
{
    glViewport(0, 0, largura, altura);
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

    glClearColor(0.5f, 0.5f, 0.5f, 1.0f);

    glEnable(GL_DEPTH_TEST); // remoção de superfícies ocultas

    configurarIluminacao();
    inicializarJogo(&jogo);
    inicializarInput(&jogo.jogador, &jogo.camera);

    glutDisplayFunc(display);
    glutReshapeFunc(redimensionar);

    glutTimerFunc(0, atualizarJogo, 0);

    glutMainLoop();

    finalizarJogo(&jogo);
    return 0;
}