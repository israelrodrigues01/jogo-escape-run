UNAME_S := $(shell uname -s)

CXXFLAGS = -std=c++11 -Wall

SRC = src/main.cpp \
      src/personagem.cpp \
      src/mapa.cpp

ifeq ($(UNAME_S),Darwin)
CXX = clang++
LIBS = -DGL_SILENCE_DEPRECATION -framework OpenGL -framework GLUT
else
CXX = g++
LIBS = -lGL -lGLU -lglut
endif

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o jogo $(LIBS)
	./jogo

build:
	$(CXX) $(CXXFLAGS) $(SRC) -o jogo $(LIBS)

run:
	./jogo
