#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include "SistemaUPA.hpp"

// Funcoes auxiliares de entrada
int lerInteiro(const string& mensagem) {
    int valor = 0;

    while (true) {
        cout << mensagem;
        if (cin >> valor) {
            cin.ignore(10000, '\n');
            return valor;
        }

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Entrada invalida. Digite um numero inteiro.\n";
    }
}

string lerTexto(const string& mensagem) {
    string texto;
    cout << mensagem;
    getline(cin, texto);
    return texto;
}

string nomeCorPrioridade(int prioridade) {
    switch (prioridade) {
        case 1: return "1 - Vermelho (Emergencia)";
        case 2: return "2 - Laranja (Muito Urgente)";
        case 3: return "3 - Amarelo (Urgente)";
        case 4: return "4 - Verde (Pouco Urgente)";
        case 5: return "5 - Azul (Nao Urgente)";
        default: return "Desconhecida";
    }
}

void exibirRelatorio(const SistemaUPA& sistema) {
    cout << "\n=============================================\n";
    cout << "           RELATORIO DA UNIDADE (UPA)        \n";
    cout << "=============================================\n";
    cout << "Relogio atual: " << sistema.getRelogio() << " min\n";
    cout << "Paciente aguardando na fila: " << sistema.getTotalNaFila() << "\n";
    cout << "Total de registrados: " << sistema.getTotalRegistrados() << "\n";
    cout << "Total de atendidos: " << sistema.getTotalAtendidos() << "\n";
    cout << "Total de desistentes: " << sistema.getTotalDesistentes() << "\n";
    cout << "Tempo medio de espera geral (atendidos): " << sistema.calcularTempoMedioEspera() << " min\n";

    int maiorEspera = 0;
    Paciente pacMaiorEspera;
    if (sistema.getMaiorTempoEspera(maiorEspera, pacMaiorEspera)) {
        cout << "Maior tempo de espera: " << maiorEspera << " min "
             << "(Paciente #" << pacMaiorEspera.getId() << " - " << pacMaiorEspera.getNome() << ")\n";
    } else {
        cout << "Maior tempo de espera: N/A (nenhum atendimento registrado)\n";
    }

    cout << "Atendimentos fora do prazo maximo: " << sistema.contarEstourosDePrazo() << " paciente(s)\n\n";

    cout << "--- Atendidos e tempo medio de espera por classificacao de risco ---\n";
    for (int p = 1; p <= 5; p++) {
        int qtd = sistema.contarAtendidosPorPrioridade(p);
        cout << nomeCorPrioridade(p)
             << " | Atendidos: " << qtd
             << " | Media de espera: ";
        if (qtd > 0) {
            cout << sistema.calcularTempoMedioPorPrioridade(p) << " min\n";
        } else {
            cout << "sem atendidos\n";
        }
    }

    vector<RegistroAtendimento> atendidos = sistema.listarAtendidos();
    cout << "\n--- Historico de Atendidos (ordem de chamada) ---\n";
    if (atendidos.empty()) {
        cout << "Nenhum paciente atendido ate o momento.\n";
    } else {
        for (int i = 0; i < (int)atendidos.size(); i++) {
            Paciente paciente = atendidos[i].getPaciente();
            cout << " #" << paciente.getId() << " | " << paciente.getNome()
                 << " | " << nomeCorPrioridade(paciente.getPrioridade())
                 << " | Chegada: minuto " << paciente.getChegada() << "\n"
                 << " | Atendido: minuto " << atendidos[i].getMinutoAtendimento() << "\n"
                 << " | Espera: " << atendidos[i].getTempoEspera() << " min";
            if (atendidos[i].estourouTempoLimite()) {
                cout << " [PRAZO ESTOURADO]";
            }
            cout << "\n";
        }
    }

    vector<Paciente> desistentes = sistema.listarDesistentes();
    cout << "\n--- Lista de Desistentes ---\n";
    if (desistentes.empty()) {
        cout << "Nenhuma desistencia registrada.\n";
    } else {
        for (int i = 0; i < (int)desistentes.size(); i++) {
            Paciente paciente = desistentes[i];
            cout << " #" << paciente.getId() << " | " << paciente.getNome()
                 << " | " << nomeCorPrioridade(paciente.getPrioridade())
                 << " | Chegada: minuto " << paciente.getChegada() << "\n";
        }
    }
    cout << "=============================================\n";
}

void exibirMenu(const SistemaUPA& sistema) {
    cout << "\n------------------------------------------------------------\n";
    cout << "SISTEMA UPA | Relogio: " << sistema.getRelogio();
    cout << " min | Na fila: " << sistema.getTotalNaFila() << " paciente(s)\n";
    cout << "------------------------------------------------------------\n";
    cout << "1. Registrar chegada de paciente\n";
    cout << "2. Consultar proximo paciente\n";
    cout << "3. Chamar proximo paciente para atendimento\n";
    cout << "4. Reclassificar risco de paciente\n";
    cout << "5. Registrar desistencia de paciente\n";
    cout << "6. Listar fila de espera\n";
    cout << "7. Avancar relogio\n";
    cout << "8. Desfazer ultima acao\n";
    cout << "9. Exibir relatorio\n";
    cout << "0. Encerrar plantao\n";
    cout << "-----------------------------------------------------------\n";    
}

int main() {
    SistemaUPA sistema;
    int opcao = -1;

    while (opcao != 0) {
        exibirMenu(sistema);
        opcao = lerInteiro("Escolha uma opcao: ");

        if (opcao == 1) {
            string nome = lerTexto("Nome do paciente: ");
            int idade = lerInteiro("Idade: ");
            string queixa  = lerTexto("Queixa principal: ");

            cout << "Prioridades: 1-Vermelho | 2-Laranja | 3-Amarelo | 4-Verde | 5-Azul\n";
            int prioridade = lerInteiro("Prioridade (1 a 5): ");
            
            int idGerado  = sistema.registrarChegada(nome, idade, queixa, prioridade);
            if (idGerado == -1) {
                cout << "Erro: prioridade invalida. Use um valor entre 1 e 5.\n";
            } else {
                cout << "Paciente cadastrado(a) com sucesso! Senha #" << idGerado << " (Chegada: minuto " << sistema.getRelogio() << ").\n";
            }
        } else if (opcao == 2) {
            if (sistema.filaEstaVazia()) {
                cout << "A fila de espera está vazia.\n";
             } else {
                Paciente paciente = sistema.consultarProximo();
                int esperaAtual = sistema.getRelogio() - paciente.getChegada();
                cout << "Proximo paciente: #" << paciente.getId() << " | " << paciente.getNome()
                     << " (" << paciente.getIdade() << " anos)"
                     << " | " << nomeCorPrioridade(paciente.getPrioridade())
                     << " | Queixa: " << paciente.getQueixa()
                     << " | Espera atual: " << esperaAtual << " min\n";
             }
        } else if (opcao == 3) {
            RegistroAtendimento registro;
            if (sistema.chamarProximo(registro)) {
                Paciente paciente = registro.getPaciente();
                cout << "Chamando paciente #" << paciente.getId() << " - " << paciente.getNome()
                     << " (" << nomeCorPrioridade(paciente.getPrioridade()) << ").\n";
                cout << "Tempo de espera: " << registro.getTempoEspera() << " min";
                if (registro.estourouTempoLimite()) {
                    cout << " [PRAZO ESTOURADO]";
                }
                cout << "\n";
            } else {
                cout << "Nao ha pacientes na fila para chamar.\n";
            }
        } else if (opcao == 4) {
            int id  = lerInteiro("Digite a senha (ID) do paciente: ");
            cout << "Prioridades: 1-Vermelho | 2-Laranja | 3-Amarelo | 4-Verde | 5-Azul\n";
            int novaPrioridade = lerInteiro("Nova prioridade (1 a 5): ");

            if (sistema.reclassificarPaciente(id, novaPrioridade)) {
                cout << "Prioridade do(a) paciente #" << id << " atualizada com sucesso.\n";

            } else {
                cout << "Nao foi possivel reclassificar. Verifique o ID e a prioridade informada.\n";
            }
        } else if (opcao == 5) {
            int id = lerInteiro("Digite a senha (ID) do paciente desistente: ");
            if (sistema.registrarDesistencia(id)) {
                cout << "Desistencia do(a) paciente #" << id << " registrada.\n";

            } else {
                cout << "Paciente #" << id << " nao encontrado na fila de espera.\n";
            }
        } else if (opcao == 6) {
            vector<Paciente> fila = sistema.listarFilaEspera();
            if (fila.empty()) {
                cout << "A fila de espera esta vazia.\n";
            } else {
                cout << "\n--- Fila de Espera (ordem de prioridade) ---\n";
                for (int i = 0; i < (int)fila.size(); i++) {
                    Paciente paciente = fila[i];
                    int esperaAtual = sistema.getRelogio() - paciente.getChegada();
                    cout << (i + 1) << ". #" << paciente.getId() << " | " << paciente.getNome()
                         << " | " << nomeCorPrioridade(paciente.getPrioridade())
                         << " | Espera: " << esperaAtual << " min";
                    if (esperaAtual > paciente.tempoMaximoEspera()) {
                        cout << " [PRAZO ESTOURADO]";
                    }
                    cout << "\n";
                }
            }
        } else if (opcao == 7) {
            int minutos = lerInteiro("Quantos minutos deseja avançar? ");
            vector<string> alertas;
            if (sistema.avancarRelogio(minutos, alertas)) {
                cout << "Relogio atualizado para " << sistema.getRelogio() << " min.\n";
                for (int i = 0; i < (int)alertas.size(); i++) {
                    cout << " " << alertas[i] << "\n";
                }
            } else {
                cout << "Informe uma quantidade de minutos maior que zero.\n";
            }
        } else if (opcao == 8) {
            Acao acaoDesfeita;
            if (sistema.desfazerUltimaAcao(acaoDesfeita)) {
                cout << "Acao desfeita: " << acaoDesfeita.descricaoTipo()
                     << " (Paciente #" << acaoDesfeita.getPaciente().getId()
                     << " - " << acaoDesfeita.getPaciente().getNome() << ").\n";
            } else {
                cout << "Nao ha acoes disponiveis para desfazer.\n";
            }
        } else if (opcao == 9) {
            exibirRelatorio(sistema);
        } else if (opcao == 0) {
            cout << "\nEncerrando plantao...\n";
            exibirRelatorio(sistema);
        } else {
            cout << "Opcao invalida. Tente novamente.\n";
        }
    }
    return 0;
}