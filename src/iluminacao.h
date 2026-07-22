#ifndef ILUMINACAO_H
#define ILUMINACAO_H

// Configura o modelo de iluminação da cena: luz ambiente (global),
// difusa e especular (GL_LIGHT0), além do material padrão que reage
// a essas luzes. Chamar uma única vez, na inicialização.
void configurarIluminacao();

// Reposiciona a fonte de luz. Chamado a cada frame no display, logo
// após configurar a câmera (a posição da luz é reenviada porque o
// pipeline fixo do OpenGL a transforma pela matriz MODELVIEW atual).
void atualizarPosicaoLuz();

#endif