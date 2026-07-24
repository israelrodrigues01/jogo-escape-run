#include "iluminacao.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

static const GLfloat posicaoLuzCena[] = {2.0f, 5.0f, 3.0f, 1.0f};

void configurarIluminacao()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat luzAmbiente[] = {0.28f, 0.28f, 0.28f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbiente);

    GLfloat luzDifusa[] = {0.8f, 0.8f, 0.8f, 1.0f};
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);

    GLfloat luzEspecular[] = {0.65f, 0.65f, 0.65f, 1.0f};
    glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular);

    atualizarPosicaoLuz();

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat materialEspecular[] = {0.25f, 0.25f, 0.25f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialEspecular);
    glMateriali(GL_FRONT, GL_SHININESS, 80);

    glEnable(GL_NORMALIZE);

}

void atualizarPosicaoLuz()
{
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuzCena);
}

void obterPosicaoLuz(float posicao[4])
{
    for (int i = 0; i < 4; i++)
        posicao[i] = posicaoLuzCena[i];
}
