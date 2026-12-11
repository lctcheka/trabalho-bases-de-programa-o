#include <stdio.h>  // Inclui a biblioteca padrão de entrada e saída para usar printf e scanf
#include <string.h> // Inclui a biblioteca de manipulação de strings para usar strcmp

#define MAX_CLIENTES 100 // Define uma constante global indicando o limite máximo de 100 clientes

// Define uma estrutura (struct) para agrupar as informações de cada cliente
typedef struct {
    int numeroConta;     // Variável inteira para armazenar o número identificador da conta
    char nome[50];       // Vetor de caracteres para armazenar o nome do titular (até 49 caracteres + \0)
    char senha[20];      // Vetor de caracteres para armazenar a senha de acesso da conta
    float saldo;         // Variável do tipo float para armazenar o saldo monetário da conta
} Cliente;               // Nome do novo tipo de dado criado

// Declaração de variáveis globais acessíveis por todo o programa
Cliente clientes[MAX_CLIENTES]; // Vetor estático que armazena a lista de todos os clientes cadastrados
int totalClientes = 0;          // Variável inteira que controla quantos clientes já foram cadastrados
int proximaConta = 1001;        // Variável inteira que define o número da próxima conta a ser gerada (começa em 1001)

// ==========================================
// CADASTRAR CLIENTE
// ==========================================
void cadastrarCliente() { // Declara a função responsável por cadastrar um novo cliente
    if (totalClientes >= MAX_CLIENTES) { // Verifica se o total de clientes atingiu o limite máximo permitido
        printf("\nLimite de clientes atingido!\n"); // Exibe mensagem informando que o vetor está cheio
        return; // Interrompe e encerra a execução da função imediatamente
    }

    Cliente novo; // Declara uma variável temporária do tipo Cliente para receber os dados
    novo.numeroConta = proximaConta++; // Atribui o número atual da conta para o novo cliente e incrementa a variável global
    novo.saldo = 0.0; // Inicializa o saldo da nova conta com o valor zero

    printf("\n--- NOVO CADASTRO ---\n"); // Exibe o cabeçalho da seção de cadastro
    printf("Nome: "); // Exibe o texto solicitando o nome do usuário
    scanf(" %[^\n]", novo.nome); // Lê o nome digitado pelo usuário, permitindo espaços em branco
    printf("Senha: "); // Exibe o texto solicitando a senha do usuário
    scanf(" %[^\n]", novo.senha); // Lê a senha digitada pelo usuário, permitindo espaços em branco

    clientes[totalClientes] = novo; // Salva o novo cliente dentro do vetor global na posição correspondente ao total atual
    totalClientes++; // Incrementa em 1 a quantidade total de clientes cadastrados no sistema

    printf("\nConta criada com sucesso! Numero da conta: %d\n", novo.numeroConta); // Confirma a criação informando o número da conta
}

// ==========================================
// REALIZAR LOGIN
// ==========================================
int realizarLogin() { // Declara a função de login que retorna um número inteiro (o índice do cliente ou -1)
    int conta; // Declara uma variável inteira para armazenar o número da conta digitado
    char senha[20]; // Declara um vetor de caracteres para armazenar a senha digitada

    printf("\n--- LOGIN ---\n"); // Exibe o cabeçalho da tela de login
    printf("Numero da conta: "); // Solicita o número da conta ao usuário
    scanf("%d", &conta); // Lê o número inteiro digitado e armazena na variável conta
    printf("Senha: "); // Solicita a senha ao usuário
    scanf(" %[^\n]", senha); // Lê a senha digitada permitindo espaços

    for (int i = 0; i < totalClientes; i++) { // Inicia um loop para percorrer todos os clientes cadastrados até o momento
        if (clientes[i].numeroConta == conta && strcmp(clientes[i].senha, senha) == 0) { // Verifica se o número da conta e a senha conferem exatamente
            printf("\nBem-vindo, %s!\n", clientes[i].nome); // Exibe mensagem de boas-vindas personalizada com o nome do cliente
            return i; // Retorna a posição (índice) exata do cliente no vetor global
        }
    }

    printf("\nConta ou senha incorretas!\n"); // Exibe mensagem de erro caso o loop termine sem encontrar correspondência
    return -1; // Retorna o valor -1 para indicar que o login falhou
}

// ==========================================
// OPERAÇÕES BANCÁRIAS
// ==========================================

void consultarSaldo(int i) { // Declara a função para consultar o saldo, recebendo o índice do cliente como parâmetro
    printf("\nSaldo atual: R$ %.2f\n", clientes[i].saldo); // Exibe na tela o saldo atual formatado com duas casas decimais
}

void realizarDeposito(int i) { // Declara a função de depósito, recebendo o índice do cliente como parâmetro
    float valor; // Declara uma variável para armazenar o valor monetário do depósito
    printf("Valor do deposito: R$ "); // Solicita o valor do depósito ao usuário
    scanf("%f", &valor); // Lê o valor digitado e armazena na variável valor

    if (valor > 0) { // Verifica se o valor informado é estritamente maior que zero
        clientes[i].saldo += valor; // Adiciona o valor informado ao saldo atual da conta do cliente
        printf("Deposito realizado com sucesso!\n"); // Exibe mensagem de sucesso
    } else { // Caso o valor seja menor ou igual a zero
        printf("Valor invalido!\n"); // Exibe mensagem de erro informando que o valor não é permitido
    }
}

void realizarSaque(int i) { // Declara a função de saque, recebendo o índice do cliente como parâmetro
    float valor; // Declara uma variável para armazenar o valor monetário do saque
    printf("Valor do saque: R$ "); // Solicita o valor do saque ao usuário
    scanf("%f", &valor); // Lê o valor digitado e armazena na variável valor

    if (valor > 0 && valor <= clientes[i].saldo) { // Verifica se o valor é positivo e se o cliente possui saldo suficiente
        clientes[i].saldo -= valor; // Subtrai o valor sacado do saldo atual da conta do cliente
        printf("Saque realizado com sucesso!\n"); // Exibe mensagem de sucesso
    } else { // Caso o valor seja inválido ou o saldo seja insuficiente
        printf("Saldo insuficiente ou valor invalido!\n"); // Exibe mensagem de erro correspondente
    }
}

// ==========================================
// MENU DA CONTA
// ==========================================
void menuCliente(int indice) { // Declara a função que exibe o menu interno da conta, recebendo o índice do cliente logado
    int opcao; // Declara uma variável inteira para armazenar a opção escolhida no menu
    do { // Inicia um loop do-while para manter o menu da conta aberto até o usuário decidir sair
        printf("\n--- MENU DA CONTA (%d) ---\n", clientes[indice].numeroConta); // Exibe o título contendo o número da conta logada
        printf("1. Consultar Saldo\n"); // Exibe a opção 1
        printf("2. Depositar\n"); // Exibe a opção 2
        printf("3. Sacar\n"); // Exibe a opção 3
        printf("0. Sair\n"); // Exibe a opção 0 para voltar ao menu principal
        printf("Escolha: "); // Solicita que o usuário digite uma das opções
        scanf("%d", &opcao); // Lê o número da opção escolhida

        switch (opcao) { // Inicia uma estrutura de decisão baseada na variável opcao
            case 1: consultarSaldo(indice); break; // Se for 1, chama a função para consultar saldo e interrompe o bloco com break
            case 2: realizarDeposito(indice); break; // Se for 2, chama a função de depósito e interrompe o bloco
            case 3: realizarSaque(indice); break; // Se for 3, chama a função de saque e interrompe o bloco
            case 0: printf("Saindo da conta...\n"); break; // Se for 0, exibe mensagem de saída e interrompe o bloco
            default: printf("Opcao invalida!\n"); // Se for qualquer outro número, exibe mensagem de opção inválida
        }
    } while (opcao != 0); // O loop continua rodando enquanto a opção escolhida for diferente de 0
}

// ==========================================
// PROGRAMA PRINCIPAL
// ==========================================
int main() { // Função principal onde a execução do programa em C obrigatoriamente começa

    int executar = 0; // Variável que controla se o usuário quer rodar o programa (1 = sim, 2 = não)

    while (1) { // Laço externo que controla se o programa deve iniciar ou encerrar
        printf("\nDeseja abrir sua conta bancaria ? 1=Sim, 2=Não: "); // Pergunta inicial para executar o programa
        scanf("%d", &executar); // Lê a escolha do usuário

        if (executar == 2) { // Se o usuário escolheu não rodar
            printf("Encerrando programa...\n"); // Exibe mensagem de encerramento
            return 0; // Encerra o programa imediatamente retornando 0
        }

        if (executar != 1) { // Caso o usuário digite algo diferente de 1 e 2
            printf("Opcao invalida! Digite 1 para sim ou 2 para nao.\n"); // Avisa sobre a entrada inválida
            continue; // Volta para o início do while externo
        }
    int opcao; // Declara uma variável inteira para armazenar a opção escolhida no menu principal
    do { // Inicia um loop do-while para manter o sistema rodando até o usuário decidir encerrar
        printf("\n=== BANCO DIGITAL ===\n"); // Exibe o cabeçalho principal do sistema
        printf("1. Criar Conta\n"); // Exibe a opção de criar uma nova conta
        printf("2. Fazer Login\n"); // Exibe a opção de fazer login em uma conta existente
        printf("0. Sair\n"); // Exibe a opção para encerrar o programa completo
        printf("Escolha: "); // Solicita que o usuário escolha uma opção
        scanf("%d", &opcao); // Lê o número da opção digitada

        if (opcao == 1) { // Primeira condição: criar uma nova conta
                cadastrarCliente(); // Chama a função para cadastrar um novo cliente
            } else if (opcao == 2) { // Segunda condição: fazer login em uma conta existente
                int indice = realizarLogin(); // Chama a função de login e armazena o resultado na variável indice
                if (indice != -1) { // Verifica se o login foi bem-sucedido (índice diferente de -1)
                    menuCliente(indice); // Abre o menu interno do cliente passando o índice correspondente
                }
            } else if (opcao == 0) { // Terceira condição: sair do menu do banco
                printf("Saindo do sistema bancario...\n"); // Exibe mensagem de saída do sistema bancário
            } else if (opcao != 1 && opcao != 2 && opcao != 0) { // Quarta condição: qualquer outra opção inválida
                printf("Opcao invalida!\n"); // Exibe mensagem de opção inválida
            }
    } while (opcao != 0); // O loop principal repete todas as operações enquanto a opção for diferente de 0

    return 0; // Retorna 0 para o sistema operacional, indicando que o programa finalizou corretamente sem erros
}
}
