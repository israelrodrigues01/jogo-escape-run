#include "camera.h"
#include "globals.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>

static const float CAM_SENSIBILIDADE = 0.4f;
static const float CAM_ANGULO_VERTICAL_MIN = 5.0f;
static const float CAM_ANGULO_VERTICAL_MAX = 80.0f;
static float proporcaoJanela = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;

void inicializarCamera(Camera *cam)
{
    cam->anguloHorizontal = 0.0f;
    cam->anguloVertical = 30.0f;
    cam->distancia = 4.0f;
}

void orbitarCamera(Camera *cam, int deltaX, int deltaY)
{
    cam->anguloHorizontal += deltaX * CAM_SENSIBILIDADE;
    cam->anguloVertical += deltaY * CAM_SENSIBILIDADE;

    if (cam->anguloVertical < CAM_ANGULO_VERTICAL_MIN)
        cam->anguloVertical = CAM_ANGULO_VERTICAL_MIN;
    if (cam->anguloVertical > CAM_ANGULO_VERTICAL_MAX)
        cam->anguloVertical = CAM_ANGULO_VERTICAL_MAX;
}

void redimensionarCamera(int largura, int altura)
{
    if (altura <= 0)
        altura = 1;

    proporcaoJanela = (float)largura / (float)altura;
    glViewport(0, 0, largura, altura);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, proporcaoJanela, 0.1, 1000.0);

    glMatrixMode(GL_MODELVIEW);
}

void aplicarCamera(const Camera *cam, const Personagem *alvo)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, proporcaoJanela, 0.1, 1000.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float anguloHRad = cam->anguloHorizontal * (float)(M_PI / 180.0);
    float anguloVRad = cam->anguloVertical * (float)(M_PI / 180.0);

    float yReferencia = alvo->y;
    if (yReferencia < -1.0f)
        yReferencia = -1.0f;

    float camX = alvo->x + cam->distancia * cosf(anguloVRad) * sinf(anguloHRad);
    float camY = yReferencia + 0.5f + cam->distancia * sinf(anguloVRad);
    float camZ = alvo->z + cam->distancia * cosf(anguloVRad) * cosf(anguloHRad);

    gluLookAt(
        camX, camY, camZ,
        alvo->x, yReferencia + 0.5f, alvo->z,
        0.0, 1.0, 0.0
    );
}
