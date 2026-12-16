#include "HeapTriagem.hpp"

HeapTriagem::HeapTriagem() {

}

HeapTriagem::HeapTriagem(const HeapTriagem& outro) {
    this->dados = outro.dados;
    this->posicao = outro.posicao;
}

void HeapTriagem::trocar(int i, int j) {
    if (i == j) {
        return;
    }

    Paciente temp  = this->dados[i];
    this->dados[i] = this->dados[j];
    this->dados[j] = temp;

    int idI = this->dados[i].getId();
    int idJ = this->dados[j].getId();
    this->posicao[idI] = i;
    this->posicao[idJ] = j;
}

void HeapTriagem::subir(int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;

        if (this->dados[i].temPrecedenciaSobre(this->dados[pai])) {
            trocar(i, pai);
            i = pai;
        }
        else {
            break;
        }
    }
}

void HeapTriagem::descer(int i) {
    int total = this->getTamanho();

    while (true) {
        int esquerdo = 2 * i + 1;
        int direito = 2 * i + 2;
        int menor = i;

        if (esquerdo < total && this->dados[esquerdo].temPrecedenciaSobre(this->dados[menor])) {
            menor = esquerdo;
        }
        if (direito < total && this->dados[direito].temPrecedenciaSobre(dados[menor])) {
            menor = direito;
        }
        if (menor != i) {
            trocar(i, menor);
            i = menor;
        }
        else {
            break;
        }
    }
}

bool HeapTriagem::estaVazio() const {
    return this->dados.empty();
}

int HeapTriagem::getTamanho() const {
    return this->dados.size();
}

bool HeapTriagem::contem(int id) const {
    if (id < 0 || id >= (int)this->posicao.size()) {
        return false;
    }
    return this->posicao[id] != -1;
}

bool HeapTriagem::inserir(const Paciente& paciente) {
    int id = paciente.getId();
    if (id < 0 || contem(id)) {
        return false;
    }

    while ((int)this->posicao.size() <= id) {
        this->posicao.push_back(-1);
    }
    this->dados.push_back(paciente);
    int ultimo = this->getTamanho() - 1;
    this->posicao[id] = ultimo;

    subir(ultimo);
    return true;
}

Paciente HeapTriagem::consultarProximo() const {
    if (estaVazio()) {
        return Paciente(0, "", 0, "", 5, 0);
    }
    return this->dados[0];
}

Paciente HeapTriagem::buscarPorId(int id) const {
    if (!contem(id)) {
        return Paciente(0, "", 0, "", 5, 0);
    }
    return this->dados[this->posicao[id]];
}

Paciente HeapTriagem::removerPorId(int id) {
     if (!contem(id)) {
        return Paciente(0, "", 0, "", 5, 0);
    }
    int i = this->posicao[id];
    Paciente removido = this->dados[i];
    int ultimo = this->getTamanho() - 1;

    if (i != ultimo) {
        trocar(i, ultimo);
    }
    this->posicao[id] = -1;
    this->dados.pop_back();
    
    if (i < this->getTamanho()) {
        int pai = (i - 1) / 2;
        if (i > 0 && this->dados[i].temPrecedenciaSobre(this->dados[pai])) {
            subir(i);            
        }
        else {
            descer(i);
        }
    }
    return removido;
}

Paciente HeapTriagem::removerTopo() {
    if (estaVazio()) {
        return Paciente(0, "", 0, "", 5, 0);
    }

    Paciente topo = this->dados[0];
    this->posicao[topo.getId()] = -1;

    int ultimoIndice = (int)this->dados.size() - 1;

    if (ultimoIndice > 0) {
        this->dados[0] = this->dados[ultimoIndice];
        this->posicao[this->dados[0].getId()] = 0;
    }

    this->dados.pop_back();

    if (!estaVazio()) {
        descer(0);
    }

    return topo;
}

bool HeapTriagem::reclassificar(int id, int novaPrioridade) {
     if (!contem(id)) {
        return false;
    }
    int i = this->posicao[id];
    int prioridadeAntiga = this->dados[i].getPrioridade();
    
    if (!this->dados[i].setPrioridade(novaPrioridade)) {
        return false;
    }

    if (novaPrioridade < prioridadeAntiga) {
        subir(i);
    }
    else if (novaPrioridade > prioridadeAntiga) {
        descer(i);
    }
    return true;
}

vector<Paciente> HeapTriagem::listarEmOrdem() const {
    vector<Paciente> resultado;
    HeapTriagem copia(*this);

    while(!copia.estaVazio()) {
        resultado.push_back(copia.removerTopo());
    }
    return resultado;
}






