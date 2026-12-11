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
 for (int i = 0; i < totalClientes; i++) {
        if (clientes[i].numeroConta == conta && strcmp(clientes[i].senha, senha) == 0) {
            printf("\nBem-vindo, %s!\n", clientes[i].nome);
            return i; // Retorna a posição do cliente no vetor
        }
    }

    printf("\nConta ou senha incorretas!\n");
    return -1;
}

// ==========================================
// OPERAÇÕES BANCÁRIAS
// ==========================================
void consultarSaldo(int i) {
    printf("\nSaldo atual: R$ %.2f\n", clientes[i].saldo);
}

void realizarDeposito(int i) {
    float valor;
    printf("Valor do deposito: R$ ");
    scanf("%f", &valor);

    if (valor > 0) {
        clientes[i].saldo += valor;
        printf("Deposito realizado com sucesso!\n");
    } else {
        printf("Valor invalido!\n");
    }
}

void realizarSaque(int i) {
    float valor;
    printf("Valor do saque: R$ ");
    scanf("%f", &valor);

    if (valor > 0 && valor <= clientes[i].saldo) {
        clientes[i].saldo -= valor;
        printf("Saque realizado com sucesso!\n");
    } else {
        printf("Saldo insuficiente ou valor invalido!\n");
    }
}

    // ==========================================
// MENU DA CONTA
// ==========================================
void menuCliente(int indice) {
    int opcao;
    do {
        printf("\n--- MENU DA CONTA (%d) ---\n", clientes[indice].numeroConta);
        printf("1. Consultar Saldo\n");
        printf("2. Depositar\n");
        printf("3. Sacar\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: consultarSaldo(indice); break;
            case 2: realizarDeposito(indice); break;
            case 3: realizarSaque(indice); break;
            case 0: printf("Saindo da conta...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}
  
// PARTE KAUÃ
// ==========================================
// PROGRAMA PRINCIPAL
// ==========================================
int main() {
    int opcao;
        do {
                printf("\n=== BANCO DIGITAL ===\n");
                        printf("1. Criar Conta\n");
                                printf("2. Fazer Login\n");
                                        printf("0. Sair\n");
                                                printf("Escolha: ");
                                                        scanf("%d", &opcao);

                                                                switch (opcao) {
                                                                            case 1:
                                                                                            cadastrarCliente();
                                                                                                            break;
                                                                                                                        case 2: {
                                                                                                                                        int indice = realizarLogin();
                                                                                                                                                        if (indice != -1) {
                                                                                                                                                                            menuCliente(indice);
                                                                                                                                                                                            }
                                                                                                                                                                                                            break;
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                    case 0:
                                                                                                                                                                                                                                                    printf("Encerrando sistema...\n");
                                                                                                                                                                                                                                                                    break;
                                                                                                                                                                                                                                                                                default:
                                                                                                                                                                                                                                                                                                printf("Opcao invalida!\n");
                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                            } while (opcao != 0);

                                                                                                                                                                                                                                                                                                                return 0;
                                                                                                                                                                                                                                                                                                                }PARTE DO KAUA 


                                                                                                                                                                                                                                                                                                                // ==========================================
                                                                                                                                                                                                                                                                                                                // PROGRAMA PRINCIPAL
                                                                                                                                                                                                                                                                                                                // ==========================================
                                                                                                                                                                                                                                                                                                                int main() {
                                                                                                                                                                                                                                                                                                                    int opcao;
                                                                                                                                                                                                                                                                                                                        do {
                                                                                                                                                                                                                                                                                                                                printf("\n=== BANCO DIGITAL ===\n");
                                                                                                                                                                                                                                                                                                                                        printf("1. Criar Conta\n");
                                                                                                                                                                                                                                                                                                                                                printf("2. Fazer Login\n");
                                                                                                                                                                                                                                                                                                                                                        printf("0. Sair\n");
                                                                                                                                                                                                                                                                                                                                                                printf("Escolha: ");
                                                                                                                                                                                                                                                                                                                                                                        scanf("%d", &opcao);

                                                                                                                                                                                                                                                                                                                                                                                switch (opcao) {
                                                                                                                                                                                                                                                                                                                                                                                            case 1:
                                                                                                                                                                                                                                                                                                                                                                                                            cadastrarCliente();
                                                                                                                                                                                                                                                                                                                                                                                                                            break;
                                                                                                                                                                                                                                                                                                                                                                                                                                        case 2: {
                                                                                                                                                                                                                                                                                                                                                                                                                                                        int indice = realizarLogin();
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        if (indice != -1) {
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            menuCliente(indice);
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            break;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case 0:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    printf("Encerrando sistema...\n");
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    break;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                default:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                printf("Opcao invalida!\n");
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            } while (opcao != 0);

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                return 0;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                }