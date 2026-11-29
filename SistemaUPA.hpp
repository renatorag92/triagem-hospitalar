#ifndef SISTEMA_UPA
#define SISTEMA_UPA
#include <string>
#include <vector>
#include "Paciente.hpp"
#include "HeapTriagem.hpp"
#include "ListaDesistentes.hpp"
#include "RegistroAtendimento.hpp"
#include "FilaAtendidos.hpp"
#include "Acao.hpp"
#include "PilhaAcoes.hpp"

using namespace std;

class SistemaUPA {
private:
    HeapTriagem filaTriagem;
    FilaAtendidos historicoAtendidos;
    ListaDesistentes listaDesistentes;
    PilhaAcoes historicoAcoes;

    int relogioMinutos;
    int proximoId;

public:
    SistemaUPA();

    // Operações principais
    int registrarChegada(const string& nome, int idade, const string& queixa, int prioridade);
    bool chamarProximo(RegistroAtendimento registroGerado);
    bool reclassificarPaciente(int id, int novaPrioridae);
    bool registrarDesistencia(int id);
    bool avancarRelogio(int minutos);
    bool desfazerUltimaAcao(Acao& acaoDesfeita);

    // Consultas e dados para relatório
    int getRelogio() const;
    bool filaEstaVazia() const;
    int getTotalNaFila() const;
    int getTotalAtendidos() const;
    int getTotalDesistentes() const;

    Paciente consultarProximo() const;
    vector<Paciente> listarFilaEspera() const;
    vector<RegistroAtendimento> listarAtendidos() const;
    vector<Paciente> listarDesistentes() const;

    double calcularTempoMedioEspera() const;
    int contarEstourosDePrazo() const;
    int contarAtendidosPorPrioridade(int prioridade) const; 
};

#endif