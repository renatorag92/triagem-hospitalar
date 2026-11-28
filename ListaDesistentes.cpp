#include "ListaDesistentes.hpp"

ListaDesistentes::ListaDesistentes() {
    this->inicio = nullptr;
    this->fim = nullptr;
    this->quantidade = 0;
}

bool ListaDesistentes::estaVazia() const {
    return this->inicio == nullptr;
}
    
int ListaDesistentes::getTamanho() const {
    return this->quantidade;
}

void ListaDesistentes::inserir(const Paciente& paciente) {
    NoPaciente* novo = new NoPaciente();
    novo->dado = paciente;
    novo->proximo = nullptr;

    if (estaVazia()) {
        this->inicio = novo;
        this->fim = novo;
    } else {
        this->fim->proximo = novo;
        this->fim = novo;
    }
    this->quantidade++;
}
   
bool ListaDesistentes::removerPorId(int id) {
    NoPaciente* atual = this->inicio;
    NoPaciente* anterior = nullptr;
    
    while (atual != nullptr) {
        if (atual->dado.getId() == id) {
            if (anterior == nullptr) {
                this->inicio = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }

            if (atual == this->fim) {
                this->fim = anterior;
            } 
            
            delete atual;
            this->quantidade--;
            return true;
        }

        anterior = atual;
        atual = atual->proximo;
    }
    return false;
}

vector<Paciente> ListaDesistentes::listarTodos() const {
    vector<Paciente> resultado;
    NoPaciente* atual = this->inicio;

    while (atual != nullptr) {
        resultado.push_back(atual->dado);
        atual = atual->proximo;
    }
    return resultado;
}

ListaDesistentes::~ListaDesistentes() {
    NoPaciente* atual = this->inicio;

    while (atual != nullptr) {
        NoPaciente* proximo = atual->proximo;
        delete atual;
        atual = proximo;
    }
    this->inicio = nullptr;
    this->fim = nullptr;
    this->quantidade = 0;
}

void ListaDesistentes::limpar() {
    NoPaciente* atual = this->inicio;

    while (atual != nullptr) {
        NoPaciente* proximo = atual->proximo;
        delete atual;
        atual = proximo;
    }
    this->inicio = nullptr;
    this->fim = nullptr;
    this->quantidade = 0;
}

ListaDesistentes::~ListaDesistentes() {
    limpar();
}

