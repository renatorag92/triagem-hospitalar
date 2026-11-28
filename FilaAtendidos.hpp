#ifndef FILA_ATENDIDOS
#define FILA_ATENDIDOS
#include "RegistroAtendimento.hpp"
#include <vector>

using namespace std;

class FilaAtendidos {
private:
    struct NoAtendimento{
    RegistroAtendimento dado;
    NoAtendimento* proximo;
    };

    NoAtendimento* inicio;
    NoAtendimento* fim;
    int quantidade;

public:
    FilaAtendidos();

    bool estavazia() const;
    int getTamanho() const;

    void enfileirar(const RegistroAtendimento& registro);
    RegistroAtendimento desenfileirar();
    RegistroAtendimento consultarInicio() const;

    vector<RegistroAtendimento> listarTodos() const;
    void limpar();

    ~FilaAtendidos();
};

#endif
