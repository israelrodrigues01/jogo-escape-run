#ifndef CARREGAR_OBJ_H
#define CARREGAR_OBJ_H

#include <vector>
#include <string>

// Estruturas auxiliares para armazenar os dados matemáticos básicos
struct Vetor3D {
    float x, y, z;
};

struct Vetor2D {
    float u, v;
};

// Representa um único vértice completo enviado ao pipeline gráfica
struct VerticeModelo {
    Vetor3D posicao;
    Vetor2D uv;
    Vetor3D normal;
};

class ModeloOBJ {
public:
    std::vector<VerticeModelo> verticesFinais; // Lista plana de vértices para renderizar
    bool temTextura;
    bool temNormais;

    ModeloOBJ() : temTextura(false), temNormais(false) {}

    // Carrega o arquivo .obj
    bool carregar(const std::string& caminho);

    void desenhar() const;
};

#endif
