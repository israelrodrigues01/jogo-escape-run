#include "carregar_obj.h"
#include <iostream>
#include <fstream>
#include <sstream>

#ifdef _WIN32
#include <direct.h>
#define obterDiretorio _getcwd
#else
#include <unistd.h>
#define obterDiretorio getcwd
#endif

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

bool ModeloOBJ::carregar(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir o arquivo OBJ: " << caminho << std::endl;
        char buffer[FILENAME_MAX];
        if (obterDiretorio(buffer, FILENAME_MAX)) {
            std::cerr << "Diretorio de execucao atual: " << buffer << std::endl;
        }
        return false;
    }

    std::vector<Vetor3D> posicoesLidas;
    std::vector<Vetor2D> uvsLidas;
    std::vector<Vetor3D> normaisLidas;

    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string tipo;
        ss >> tipo;

        if (tipo == "v") {
            Vetor3D v;
            ss >> v.x >> v.y >> v.z;
            posicoesLidas.push_back(v);
        }
        else if (tipo == "vt") {
            Vetor2D vt;
            ss >> vt.u >> vt.v;
            vt.v = 1.0f - vt.v; 
            uvsLidas.push_back(vt);
            temTextura = true;
        }
        else if (tipo == "vn") {
            Vetor3D vn;
            ss >> vn.x >> vn.y >> vn.z;
            normaisLidas.push_back(vn);
            temNormais = true;
        }
        else if (tipo == "f") {
            // Lê todos os vértices da face na linha atual (suporta 3, 4 ou mais)
            std::vector<std::string> verticesFaceTokens;
            std::string token;
            while (ss >> token) {
                verticesFaceTokens.push_back(token);
            }

            // Triangula a face automaticamente usando um leque de triângulos (Triangle Fan)
            for (size_t i = 1; i < verticesFaceTokens.size() - 1; ++i) {
                std::string verticesTriangulo[3] = {
                    verticesFaceTokens[0],
                    verticesFaceTokens[i],
                    verticesFaceTokens[i + 1]
                };

                for (int j = 0; j < 3; ++j) {
                    std::stringstream verticeSS(verticesTriangulo[j]);
                    std::string indiceV_str, indiceVT_str, indiceVN_str;

                    std::getline(verticeSS, indiceV_str, '/');
                    std::getline(verticeSS, indiceVT_str, '/');
                    std::getline(verticeSS, indiceVN_str, '/');

                    VerticeModelo vm = {};

                    if (!indiceV_str.empty()) {
                        int idxV = std::stoi(indiceV_str) - 1;
                        if (idxV >= 0 && static_cast<size_t>(idxV) < posicoesLidas.size()) {
                            vm.posicao = posicoesLidas[idxV];
                        }
                    }
                    if (!indiceVT_str.empty()) {
                        int idxVT = std::stoi(indiceVT_str) - 1;
                        if (idxVT >= 0 && static_cast<size_t>(idxVT) < uvsLidas.size()) {
                            vm.uv = uvsLidas[idxVT];
                        }
                    }
                    if (!indiceVN_str.empty()) {
                        int idxVN = std::stoi(indiceVN_str) - 1;
                        if (idxVN >= 0 && static_cast<size_t>(idxVN) < normaisLidas.size()) {
                            vm.normal = normaisLidas[idxVN];
                        }
                    }

                    verticesFinais.push_back(vm);
                }
            }
        }
    }

    arquivo.close();
    return !verticesFinais.empty();
}

void ModeloOBJ::desenhar() const {
    glBegin(GL_TRIANGLES);
    for (size_t i = 0; i + 2 < verticesFinais.size(); i += 3) {
        const auto& v0 = verticesFinais[i];
        const auto& v1 = verticesFinais[i+1];
        const auto& v2 = verticesFinais[i+2];

        if (!temNormais) {
            // normal calculada pelo produto vetorial das arestas
            Vetor3D a = {v1.posicao.x - v0.posicao.x, v1.posicao.y - v0.posicao.y, v1.posicao.z - v0.posicao.z};
            Vetor3D b = {v2.posicao.x - v0.posicao.x, v2.posicao.y - v0.posicao.y, v2.posicao.z - v0.posicao.z};
            glNormal3f(a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x);
        }

        for (const auto& v : {v0, v1, v2}) {
            if (temNormais) glNormal3f(v.normal.x, v.normal.y, v.normal.z);
            if (temTextura) glTexCoord2f(v.uv.u, v.uv.v);
            glVertex3f(v.posicao.x, v.posicao.y, v.posicao.z);
        }
    }
    glEnd();
}