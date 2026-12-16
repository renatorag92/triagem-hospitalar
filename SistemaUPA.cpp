#include "SistemaUPA.hpp"

SistemaUPA::SistemaUPA(){
    this->relogioMinutos = 0;
    this->proximoId = 1;
}

int SistemaUPA::registrarChegada(const string& nome, int idade, const string& queixa, int prioridade) {
    if (prioridade < 1 || prioridade > 5) {
        return -1;
    }
    int id = this->proximoId;
    Paciente novo(id, nome, idade, queixa, prioridade, this->relogioMinutos);

    if (!this->filaTriagem.inserir(novo)) {
        return -1;
    }
    this->proximoId++;

    this->historicoAcoes.empilhar(Acao(ACAO_CHEGADA, novo));
        return id;
}

bool SistemaUPA::chamarProximo(RegistroAtendimento& registroGerado) {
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

bool SistemaUPA::reclassificarPaciente(int id, int novaPrioridade) {
    if (novaPrioridade < 1 || novaPrioridade > 5) {
        return false;
    }
    Paciente antes = this->filaTriagem.buscarPorId(id);
    int prioridadeAntiga = antes.getPrioridade();

    if (prioridadeAntiga == novaPrioridade) {
        return false;
    }

    if (!this->filaTriagem.reclassificar(id, novaPrioridade)) {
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

bool SistemaUPA::avancarRelogio(int minutos, vector<string>& alertas) {
    alertas.clear();
    if (minutos <= 0) {
        return false;
    }
    this->relogioMinutos += minutos;

    vector<Paciente> pacientesNaFila = this->filaTriagem.listarEmOrdem();

    for (int i = 0; i < (int)pacientesNaFila.size(); i++) {
        Paciente paciente = pacientesNaFila[i];
        int tempoEspera = this->relogioMinutos - paciente.getChegada();

        if (tempoEspera > paciente.tempoMaximoEspera()) {
            int prioridadeAtual = paciente.getPrioridade();

            if (prioridadeAtual > 1) {
                int novaPrioridade = prioridadeAtual - 1;
                this->filaTriagem.reclassificar(paciente.getId(), novaPrioridade);

                alertas.push_back(
                    "ALERTA: Paciente #" + to_string(paciente.getId()) + " (" + paciente.getNome() +
                    ") excedeu o limite (" + to_string(tempoEspera) +
                    " min) e subiu da prioridade " + to_string(prioridadeAtual) +
                    " para " + to_string(novaPrioridade) + ".");
            } else {
                alertas.push_back(
                    "ALERTA: Paciente #" + to_string(paciente.getId()) + " (" + paciente.getNome() +
                    ") excedeu o limite (" + to_string(tempoEspera) + 
                    " min) e ja esta na prioridade maxima (1 - Vermelho).");
            }  
        } 
    }
    this->historicoAcoes.limpar();
    return true;
}

bool SistemaUPA::desfazerUltimaAcao(Acao& acaoDesfeita) {
    if (this->historicoAcoes.estaVazia()) {
        return false;
    }
    Acao ultima = this->historicoAcoes.desempilhar();

    int id = ultima.getPaciente().getId();
    
    if (ultima.getTipo() == ACAO_CHEGADA) {
        if (this->filaTriagem.contem(id)) {
            this->filaTriagem.removerPorId(id);
            acaoDesfeita = ultima;
            return true;
        }
        return false;
    }

    if (ultima.getTipo() == ACAO_RECLASSIFICACAO) {
        if (this->filaTriagem.contem(id)) {
            this->filaTriagem.reclassificar(id, ultima.getPrioridadeAnterior());
            acaoDesfeita = ultima;
            return true;
        }
        return false;
    }

    if (ultima.getTipo() == ACAO_DESISTENCIA) {
        this->listaDesistentes.removerPorId(id);
        if (this->filaTriagem.inserir(ultima.getPaciente())) {
            acaoDesfeita = ultima;
            return true;
        }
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

int SistemaUPA::getTotalRegistrados() const {
    return this->proximoId - 1;
}

double SistemaUPA::calcularTempoMedioPorPrioridade(int prioridade) const {
    vector<RegistroAtendimento> registros = this->historicoAtendidos.listarTodos();
    int somaEspera = 0;
    int quantidade = 0;

    for (int i = 0 ; i < (int)registros.size(); i++) {
        if (registros[i].getPaciente().getPrioridade() == prioridade) {
            somaEspera += registros[i].getTempoEspera();
            quantidade++;
        }
    }
    
    if (quantidade == 0) {
        return 0.0;
    }
    return (double)somaEspera / (double)quantidade;
}

bool SistemaUPA::getMaiorTempoEspera(int& maiorEspera, Paciente& pacienteMaiorEspera) const {
    vector<RegistroAtendimento> registros = this->historicoAtendidos.listarTodos();
    if (registros.empty()) {
        maiorEspera = 0;
        return false;
    }

    maiorEspera = registros[0].getTempoEspera();
    pacienteMaiorEspera = registros[0].getPaciente();

    for (int i = 0; i < (int)registros.size(); i++) {
        if (registros[i].getTempoEspera() > maiorEspera) {
            maiorEspera = registros[i].getTempoEspera();
            pacienteMaiorEspera = registros[i].getPaciente();
        }
    }
    return true;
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

