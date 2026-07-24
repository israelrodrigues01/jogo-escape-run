UNAME_S := $(shell uname -s)

CXXFLAGS = -std=c++11 -Wall

SRC = src/main.cpp \
      src/jogo.cpp \
      src/personagem.cpp \
      src/mapa.cpp \
      src/input.cpp \
      src/camera.cpp \
      src/iluminacao.cpp \
      src/textura.cpp \
      src/carregar_obj.cpp \
      src/externo/stb_image.cpp

ifeq ($(UNAME_S),Darwin)
CXX = clang++
LIBS = -DGL_SILENCE_DEPRECATION -framework OpenGL -framework GLUT
else
CXX = g++
LIBS = -lGL -lGLU -lglut
endif

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o jogo $(LIBS)
	cd src && ../jogo

build:
	$(CXX) $(CXXFLAGS) $(SRC) -o jogo $(LIBS)

run:
	cd src && ../jogo

clean:
	rm -f jogo
