#ifndef ACAO
#define ACAO
#include <string>
#include "Paciente.hpp"

using namespace std;

enum TipoAcao {
    ACAO_NENHUMA,
    ACAO_CHEGADA,
    ACAO_RECLASSIFICACAO,
    ACAO_DESISTENCIA
};

class Acao {
private:
    TipoAcao tipo;
    Paciente paciente;
    int prioridadeAnterior;

public:
    Acao();
    Acao(TipoAcao tipo, const Paciente& paciente);
    Acao(TipoAcao tipo, const Paciente& paciente, int prioridadeAnterior);

    TipoAcao getTipo() const;
    Paciente getPaciente() const;
    int getPrioridadeAnterior() const;
    string descricaoTipo() const;
};

#endif