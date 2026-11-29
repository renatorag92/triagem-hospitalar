#include "SistemaUPA.hpp"

SistemaUPA::SistemaUPA(){
    this->relogioMinutos = 0;
    this->proximoId = 1;
}

int SistemaUPA::registrarChegada(const std::string& nome, int idade, const std::string& queixa, int prioridade) {
    if (prioridade < 1 || prioridade > 5) {
        return -1;
    }
    int id = this->proximoId;
    this->proximoId++;

    Paciente novo(id, nome, idade, queixa, prioridade, this->relogioMinutos);

    if (!this->filaTriagem.inserir(novo)) {
        return -1;
    }
    this->historicoAcoes.empilhar(Acao(ACAO_CHEGADA, novo));
        return id;
}

bool SistemaUPA::chamarProximo(RegistroAtendimento registroGerado) {
    if (this->filaTriagem.estaVazio()) {
        return false;
    }
    Paciente chamado = this->filaTriagem.removerTopo();
    RegistroAtendimento registro(chamado, this->relogioMinutos);

    this->historicoAtendidos.enfileirar(registro);
    this->historicoAcoes.limpar();

    registroGerado = registro;
    return true;
}

bool SistemaUPA::reclassificarPaciente(int id, int novaPrioridae) {
    if (novaPrioridae < 1 || novaPrioridae > 5) {
        return false;
    }
    Paciente antes = this->filaTriagem.buscarPorId(id);
    int prioridadeAntiga = antes.getPrioridade();

    if (prioridadeAntiga == novaPrioridae) {
        return false;
    }

    if (!this->filaTriagem.reclassificar(id, novaPrioridae)) {
        return false;
    }
    Paciente depois = this->filaTriagem.buscarPorId(id);
    this->historicoAcoes.empilhar(Acao(ACAO_RECLASSIFICACAO, depois, prioridadeAntiga));
    return true;
}

bool SistemaUPA::registrarDesistencia(int id) {
    if (!this->filaTriagem.contem(id)) {
        return false;
    }
    Paciente desistente = this->filaTriagem.removerPorId(id);
    this->listaDesistentes.inserir(desistente);
    this->historicoAcoes.empilhar(Acao(ACAO_DESISTENCIA, desistente));
    return true;
}

bool SistemaUPA::avancarRelogio(int minutos) {
    if (minutos <= 0) {
        return false;
    }
    this->relogioMinutos += minutos;
    return true;
}

bool SistemaUPA::desfazerUltimaAcao(Acao& acaoDesfeita) {
    if (this->historicoAcoes.estaVazia()) {
        return false;
    }
    Acao ultima = this->historicoAcoes.desempilhar();
    acaoDesfeita = ultima;

    int id = ultima.getPaciente().getId();
    
    if (ultima.getTipo() == ACAO_CHEGADA) {
        if (this->filaTriagem.contem(id)) {
            this->filaTriagem.removerPorId(id);
            return true;
        }
        return false;
    }

    if (ultima.getTipo() == ACAO_RECLASSIFICACAO) {
        if (this->filaTriagem.contem(id)) {
            this->filaTriagem.reclassificar(id, ultima.getPrioridadeAnterior());
        }
        return false;
    }

    if (ultima.getTipo() == ACAO_DESISTENCIA) {
        this->listaDesistentes.removerPorId(id);
        return this->filaTriagem.inserir(ultima.getPaciente());
    }
    return false;
}

int SistemaUPA::getRelogio() const {
    return this->relogioMinutos;
}
    
bool SistemaUPA::filaEstaVazia() const {
    return this->filaTriagem.estaVazio();
}
    
int SistemaUPA::getTotalNaFila() const {
    return this->filaTriagem.getTamanho();
}
    
int SistemaUPA::getTotalAtendidos() const {
    return this->historicoAtendidos.getTamanho();
}
    
int SistemaUPA::getTotalDesistentes() const {
    return this->listaDesistentes.getTamanho();
}

Paciente SistemaUPA::consultarProximo() const {
    return this->filaTriagem.consultarProximo();
}
    
vector<Paciente> SistemaUPA::listarFilaEspera() const {
    return this->filaTriagem.listarEmOrdem();
}
    
vector<RegistroAtendimento> SistemaUPA::listarAtendidos() const {
    return this->historicoAtendidos.listarTodos();
}
    
vector<Paciente> SistemaUPA::listarDesistentes() const{
    return this->listaDesistentes.listarTodos();
}

double SistemaUPA::calcularTempoMedioEspera() const {
    vector<RegistroAtendimento> registros = this->historicoAtendidos.listarTodos();
    if (registros.empty()) {
        return 0.0;
    }
    int somaEspera = 0;
    for (int i = 0; i < (int)registros.size(); i++ ) {
        somaEspera += registros[i].getTempoEspera();  
    }
    return (double)somaEspera / (double)registros.size();
}
    
int SistemaUPA::contarEstourosDePrazo() const {
    vector<RegistroAtendimento> registros = this->historicoAtendidos.listarTodos();
    int total = 0;

    for (int i = 0; i < (int)registros.size(); i++) {
        if (registros[i].estourouTempoLimite()) {
            total++;
        }
    }
    return total;
}
    
int SistemaUPA::contarAtendidosPorPrioridade(int prioridade) const {
    vector<RegistroAtendimento> registros = this->historicoAtendidos.listarTodos();
    int total = 0;

    for (int i = 0; i < (int)registros.size(); i++) {
        if (registros[i].getPaciente().getPrioridade() == prioridade) {
            total++;
        }
    }
    return total;
}

