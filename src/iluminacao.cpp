#include "iluminacao.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void configurarIluminacao()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat luzAmbiente[] = {0.3f, 0.3f, 0.3f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbiente);

    GLfloat luzDifusa[] = {0.8f, 0.8f, 0.8f, 1.0f};
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);

    GLfloat luzEspecular[] = {1.0f, 1.0f, 1.0f, 1.0f};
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
    GLfloat posicaoLuz[] = {2.0f, 5.0f, 3.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);
}