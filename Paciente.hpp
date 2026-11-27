#ifndef PACIENTE_HPP
#define PACIENTE_HPP

#include <iostream>
#include <string>

using namespace std;

class Paciente {
    private:
        int id;
        string nome;
        int idade;
        string queixa;
        int prioridade;
        int chegada;

    public:
        Paciente(int id, string nome, int idade, string queixa,
        int prioridade, int chegada);

        int getId() const {return id;}

        const string getNome() const {return nome;}

        int getIdade() const {return idade;}

        const string getQueixa() const {return queixa;}

        int getPrioridade() const {return prioridade;}

        int getChegada() const {return chegada;}

        bool setPrioridade(int novaPrioridade);
        
        int tempoMaximoEspera() const;

        string corPrioridade() const;

        bool temPrecedenciaSobre(const Paciente& outro) const;
};

#endif
