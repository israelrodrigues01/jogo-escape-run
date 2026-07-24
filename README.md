# Escape Run

Escape Run é um jogo acadêmico de plataforma 3D no qual o jogador atravessa sequências de plataformas e enfrenta mudanças inesperadas no cenário e nos controles.

## Tecnologias

- C++11
- OpenGL clássico e GLU
- GLUT ou FreeGLUT
- stb_image
- Modelos OBJ
- Make

## Requisitos

No Linux, são necessários um compilador C++ com suporte a C++11 e as bibliotecas de desenvolvimento OpenGL, GLU e GLUT. No macOS, o Makefile utiliza os frameworks OpenGL e GLUT.

## Compilação e execução

```bash
make build
make run
```

O comando `make run` executa o programa a partir de `src`, garantindo que as pastas `imagens` e `objetos` sejam encontradas.

Para remover o binário gerado:

```bash
make clean
```

## Controles

| Controle | Ação |
|---|---|
| W/S ou setas ↑/↓ | Avançar e recuar |
| A/D ou setas ←/→ | Movimento lateral |
| Espaço | Saltar |
| Mouse | Orbitar a câmera |
| R | Reiniciar após vitória ou fim das vidas |
| N/B | Avançar ou voltar uma fase |
| ESC | Sair |

## Estrutura resumida

- `src/main.cpp`: janela e callbacks principais.
- `src/jogo.cpp`: estado, atualização, fases e renderização da cena.
- `src/mapa.cpp`: plataformas, colisões e mapas.
- `src/personagem.cpp`: personagem, física e animação.
- `src/camera.cpp`: câmera orbital e perspectiva.
- `src/iluminacao.cpp`: luz da cena.
- `src/textura.cpp`: carregamento de imagens.
- `src/carregar_obj.cpp`: importação de modelos OBJ.
