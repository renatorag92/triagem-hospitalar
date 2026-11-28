#include "RegistroAtendimento.hpp"

RegistroAtendimento::RegistroAtendimento() {
    this->minutoAtendimento = 0;
    this->tempoEspera = 0;
}

RegistroAtendimento::RegistroAtendimento(const Paciente paciente, int minutoAtendimento){
    this->paciente = paciente;
    this->minutoAtendimento = minutoAtendimento;

    int espera = minutoAtendimento - paciente.getChegada();
    if (espera < 0) {
        this->tempoEspera = 0;
    }
    else {
        this->tempoEspera = espera;
    }
}

Paciente RegistroAtendimento::getPaciente() const {
    return this->paciente;
}

int RegistroAtendimento::getMinutoAtendimento() const {
    return this->minutoAtendimento;
}

int RegistroAtendimento::getTempoEspera() const {
    return this->tempoEspera;
}

bool RegistroAtendimento::estourouTempoLimite() const {
    return this->tempoEspera > paciente.tempoMaximoEspera();
}
