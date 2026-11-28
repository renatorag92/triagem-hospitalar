#ifndef REGISTRO_ATENDIMENTO
#define REGISTRO_ATENDIMENTO
#include "Paciente.hpp"

using namespace std;

class RegistroAtendimento {
private:
    Paciente paciente;
    int minutoAtendimento;
    int tempoEspera;

public:
    RegistroAtendimento();
    RegistroAtendimento(const Paciente paciente, int minutoAtendimento);

    Paciente getPaciente() const;
    int getMinutoAtendimento() const;
    int getTempoEspera() const;
    bool estourouTempoLimite() const;
};

#endif