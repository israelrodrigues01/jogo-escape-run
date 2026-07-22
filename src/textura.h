#ifndef TEXTURA_H
#define TEXTURA_H

class Textura {
    public:
        Textura(const char* filename);
        ~Textura();
        void use();
        void configurarBordas(bool clamp);

        // true se o arquivo carregou com sucesso e a textura é válida
        bool valida() const { return valido; }
    private:
        unsigned int textura;
        bool valido;
};

#endif