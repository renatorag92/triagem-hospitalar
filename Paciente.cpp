#include "Paciente.hpp"

Paciente::Paciente() {
    this->id = 0;
    this->nome = "";
    this->idade = 0;
    this->queixa = "";
    this->prioridade = 5;
    this->chegada = 0;
}

Paciente::Paciente(int id, string nome, int idade, string queixa, int prioridade, int chegada) {

    this->id = id;
    this->nome = nome;
    this->idade = idade;
    this->queixa = queixa;
    this->prioridade = prioridade;
    this->chegada = chegada;

    if (idade < 0) {
        this->idade = 0;
    }
    else {
        this->idade = idade;
    }

    this->prioridade = 5;
    setPrioridade(prioridade);
}

bool Paciente::setPrioridade(int novaPrioridade) {
    if (novaPrioridade < 1 || novaPrioridade > 5) {
        return false;
    }
    prioridade = novaPrioridade;
    return true;
}

int Paciente::tempoMaximoEspera() const {
    switch (this->prioridade) {
    case 1:
        return 0;
    case 2:
        return 10;
    case 3:
        return 60;
    case 4:
        return 120;
    case 5:
        return 240;
    default:
        return 240;
    }
}

string Paciente::corPrioridade() const {
        switch (this->prioridade) {
        case 1:
            return "Vermelho";
        case 2:
            return "Laranja";
        case 3:
            return "Amarelo";
        case 4:
            return "Verde";
        case 5:
            return "Azul";
        default:
            return "Desconhecida";
        }
}

bool Paciente::temPrecedenciaSobre(const Paciente &outro) const {
    if (this->prioridade != outro.prioridade) {
        return prioridade < outro.prioridade;
    }
    if (this->chegada != outro.chegada) {
        return this->chegada < outro.chegada;
    }
    return this->id < outro.id;
}
