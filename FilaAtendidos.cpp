#include "FilaAtendidos.hpp"

FilaAtendidos::FilaAtendidos() {
    this->inicio = nullptr;
    this->fim = nullptr;
    this->quantidade = 0;
}

bool FilaAtendidos::estavazia() const {
    return this->inicio == nullptr;
}

int FilaAtendidos::getTamanho() const {
    return this->quantidade;
}

void FilaAtendidos::enfileirar(const RegistroAtendimento& registro) {
    NoAtendimento* novo = new NoAtendimento();
    novo->dado = registro;
    novo->proximo = nullptr;

    if (estavazia()) {
        this->inicio = novo;
        this->fim = novo;
    } else {
        this->fim->proximo = novo;
        this->fim = novo;
    }
    this->quantidade++;
}

RegistroAtendimento FilaAtendidos::desenfileirar() {
    if (estavazia()) {
        return RegistroAtendimento();
    }

    NoAtendimento* removido = this->inicio;
    RegistroAtendimento dado = removido->dado;

    this->inicio = inicio->proximo;

    if (this->inicio == nullptr) {
        this->fim = nullptr;
    }
    delete removido;
    this->quantidade--;
    return dado;
}

RegistroAtendimento FilaAtendidos::consultarInicio() const {
    if (estavazia()) {
        return RegistroAtendimento();
    }
    return this->inicio->dado;
}

vector<RegistroAtendimento> FilaAtendidos::listarTodos() const {
    vector<RegistroAtendimento> resultado;
    NoAtendimento* atual = this->inicio;

    while (atual != nullptr) {
        resultado.push_back(atual->dado);
        atual = atual->proximo;
}
return resultado;    
}

void FilaAtendidos::limpar() {
    NoAtendimento* atual = this->inicio;

    while (atual != nullptr) {
        NoAtendimento* proximo = atual->proximo;
        delete atual;
        atual = proximo;
    }
    this->inicio = nullptr;
    this->fim = nullptr;
    this->quantidade = 0;
}

FilaAtendidos::~FilaAtendidos() {
    limpar();
}