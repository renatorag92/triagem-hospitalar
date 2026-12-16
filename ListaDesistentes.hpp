#ifndef LISTA_DESISTENTES
#define LISTA_DESISTENTES
#include "Paciente.hpp"
#include <vector>

using namespace std;

class ListaDesistentes {
private:
    struct NoPaciente{
        Paciente dado;
        NoPaciente * proximo;
    };
    
    NoPaciente* inicio;
    NoPaciente* fim;
    int quantidade;

public:
    ListaDesistentes();

    bool estaVazia() const;
    int getTamanho() const;

    void inserir(const Paciente& paciente);
    bool removerPorId(int id);
    vector<Paciente> listarTodos() const;
    void limpar();

    ~ListaDesistentes();

};

#endif