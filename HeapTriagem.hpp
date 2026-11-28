#ifndef HEAP_TRIAGEM
#define HEAP_TRIAGEM

#include "Paciente.hpp"

#include <vector>

using namespace std;

class HeapTriagem {
    private:
        vector<Paciente> dados;
        vector<int> posicao; // posicao[id] = indice do paciente em dados (-1 caso fora do heap)

        void trocar(int i, int j);
        void subir(int i);
        void descer(int i);

    public:
        HeapTriagem();
        HeapTriagem(const HeapTriagem& outro);

        bool estaVazio() const;
        int getTamanho() const;
        bool contem(int id) const;

        bool inserir(const Paciente& paciente);
        Paciente consultarProximo() const;
        Paciente buscarPorId(int id) const;

        Paciente removerTopo();
        Paciente removerPorId(int id);
        bool reclassificar(int id, int novaPrioridade);

        vector<Paciente> listarEmOrdem() const;
};

#endif