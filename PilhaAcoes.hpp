#ifndef PILHA_ACOES
#define PILHA_ACOES
#include "Acao.hpp"

using namespace std;

class PilhaAcoes {
private:
    struct NoAcao {
        Acao dado;
        NoAcao* proximo;
    };

    NoAcao* topo;
    int quantidade;

public:
    PilhaAcoes();

    bool estaVazia() const;
    int getTamanho() const;

    void empilhar(const Acao& acao);
    Acao desempilhar();
    Acao consultarTopo() const;
    void limpar();
};

#endif