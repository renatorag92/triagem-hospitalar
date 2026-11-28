#include "Acao.hpp"

Acao::Acao() {
    this->tipo = ACAO_NENHUMA;
    this->prioridadeAnterior = 0;
}

Acao::Acao(TipoAcao tipo, const Paciente& paciente) {
    this->tipo = tipo;
    this->paciente = paciente;
    this->prioridadeAnterior = paciente.getPrioridade();
}

Acao::Acao(TipoAcao tipo, const Paciente& paciente, int prioridadeAnterior) {
    this->tipo = tipo;
    this->paciente = paciente;
    this->prioridadeAnterior = prioridadeAnterior;
}

TipoAcao Acao::getTipo() const {
    return this->tipo;
}

Paciente Acao::getPaciente() const {
    return this->paciente;
}

int Acao::getPrioridadeAnterior() const {
    return this->prioridadeAnterior;
}

string Acao::descricaoTipo() const {
    switch (this->tipo) {
        case ACAO_CHEGADA: return "Chegada de paciente";
        case ACAO_RECLASSIFICACAO: return "Reclassificação de risco";
        case ACAO_DESISTENCIA: return "Desistência";
        default: return "Nenhuma";
    }
}
