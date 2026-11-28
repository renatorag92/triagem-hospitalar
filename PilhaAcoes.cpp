#include "PilhaAcoes.hpp"

PilhaAcoes::PilhaAcoes() {
    this->topo = nullptr;
    this->quantidade = 0;
}

bool PilhaAcoes::estaVazia() const {
    return this->topo == nullptr;
}

int PilhaAcoes::getTamanho() const {
    return this->quantidade;
}

void PilhaAcoes::empilhar(const Acao& acao) {
    NoAcao* novo = new NoAcao();
    novo->dado = acao;
    novo->proximo = this->topo;
    this->topo = novo;
    this->quantidade++;
}

Acao PilhaAcoes::desempilhar() {
    if (estaVazia()) {
        return Acao();
    }
    NoAcao* removido = this->topo;
    Acao dado = removido->dado;

    this->topo = this->topo->proximo;

    delete removido;
    this->quantidade--;

    return dado;
}

Acao PilhaAcoes::consultarTopo() const {
     if (estaVazia()) {
        return Acao();
    }
    return this->topo->dado;
}

void  PilhaAcoes::limpar() {
    NoAcao* atual = this->topo;

    while (atual != nullptr) {
        NoAcao* proximo = atual->proximo;
        delete atual;
        atual = proximo;
    }
    this->topo = nullptr;
    this->quantidade = 0;
}

PilhaAcoes::~PilhaAcoes() {
    limpar();
}