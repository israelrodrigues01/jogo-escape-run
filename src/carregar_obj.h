#ifndef CARREGAR_OBJ_H
#define CARREGAR_OBJ_H

#include <vector>
#include <string>

struct Vetor3D {
    float x, y, z;
};

struct Vetor2D {
    float u, v;
};

struct VerticeModelo {
    Vetor3D posicao;
    Vetor2D uv;
    Vetor3D normal;
};

class ModeloOBJ {
public:
    std::vector<VerticeModelo> verticesFinais;     
    bool temTextura;
    bool temNormais;

    ModeloOBJ() : temTextura(false), temNormais(false) {}

    bool carregar(const std::string& caminho);

    void desenhar() const;
};

#endif
