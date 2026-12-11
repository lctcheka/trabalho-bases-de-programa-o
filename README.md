# 🏦 Banco Digital em C

Sistema bancário simples de linha de comando, desenvolvido em linguagem C. Permite criar contas, fazer login e realizar operações básicas como consulta de saldo, depósito e saque.

## 📋 Funcionalidades

- **Criar conta**: cadastra um novo cliente com nome e senha, gerando automaticamente o número da conta (a partir de `1001`).
- **Login**: autenticação por número da conta e senha.
- **Consultar saldo**: exibe o saldo atual formatado em reais.
- **Depositar**: adiciona um valor positivo ao saldo.
- **Sacar**: retira um valor, desde que positivo e menor ou igual ao saldo disponível.

## 🧱 Estrutura do código

### Estrutura de dados

```c
typedef struct {
    int numeroConta;
    char nome[50];
    char senha[20];
    float saldo;
} Cliente;
```

### Variáveis globais

| Variável        | Descrição                                              |
|-----------------|--------------------------------------------------------|
| `clientes[]`    | Vetor estático com todos os clientes cadastrados       |
| `totalClientes` | Quantidade de clientes cadastrados                     |
| `proximaConta`  | Próximo número de conta a ser gerado (inicia em 1001)  |
| `MAX_CLIENTES`  | Constante com o limite de clientes (100)               |

### Funções

| Função                | Descrição                                                                 |
|-----------------------|---------------------------------------------------------------------------|
| `cadastrarCliente()`  | Cria uma nova conta, verificando se o limite de clientes foi atingido     |
| `realizarLogin()`     | Valida conta e senha; retorna o índice do cliente ou `-1` se falhar       |
| `consultarSaldo(i)`   | Mostra o saldo do cliente de índice `i`                                   |
| `realizarDeposito(i)` | Realiza depósito, validando se o valor é maior que zero                   |
| `realizarSaque(i)`    | Realiza saque, validando valor positivo e saldo suficiente                |
| `menuCliente(indice)` | Menu interno da conta, exibido após o login                               |
| `main()`              | Menu principal do sistema (criar conta, login e sair)                     |

## ⚙️ Requisitos

- Compilador C (GCC, Clang ou similar)
- Bibliotecas padrão: `stdio.h` e `string.h`

## ▶️ Como compilar e executar

```bash
# Compilar
gcc banco.c -o banco

# Executar (Linux/macOS)
./banco

# Executar (Windows)
banco.exe
```

> Substitua `banco.c` pelo nome do seu arquivo-fonte.

## 💻 Exemplo de uso

```
=== BANCO DIGITAL ===
1. Criar Conta
2. Fazer Login
0. Sair
Escolha: 1

--- NOVO CADASTRO ---
Nome: Maria Silva
Senha: 1234

Conta criada com sucesso! Numero da conta: 1001

=== BANCO DIGITAL ===
Escolha: 2

--- LOGIN ---
Numero da conta: 1001
Senha: 1234

Bem-vindo, Maria Silva!

--- MENU DA CONTA (1001) ---
1. Consultar Saldo
2. Depositar
3. Sacar
0. Sair
Escolha: 2
Valor do deposito: R$ 500
Deposito realizado com sucesso!
```

## 🔄 Fluxo do programa

```
Menu principal
 ├── 1. Criar Conta  → cadastrarCliente()
 ├── 2. Fazer Login  → realizarLogin() ── sucesso ──► Menu da conta
 │                                                     ├── 1. Consultar Saldo
 │                                                     ├── 2. Depositar
 │                                                     ├── 3. Sacar
 │                                                     └── 0. Sair (volta ao menu principal)
 └── 0. Sair         → encerra o programa
```

## ⚠️ Limitações conhecidas

- **Sem persistência**: os dados ficam apenas em memória e são perdidos ao encerrar o programa.
- **Senhas em texto puro**: não há criptografia ou hash das senhas.
- **Limite de 100 clientes** (`MAX_CLIENTES`).
- **Uso de `float`** para valores monetários, o que pode causar imprecisões de arredondamento (o ideal seria `double` ou inteiros em centavos).
- **Sem validação de entrada**: digitar letras onde se espera um número pode causar comportamento inesperado nos `scanf`.
- **Leitura sem limite de tamanho**: `scanf(" %[^\n]", ...)` não limita os caracteres lidos, o que pode causar estouro de buffer em `nome` e `senha`.

## 🚀 Possíveis melhorias

- Salvar e carregar clientes em arquivo (`fopen`, `fread`, `fwrite`).
- Implementar transferência entre contas.
- Limitar a leitura de strings (ex.: `scanf(" %49[^\n]", ...)`).
- Validar o retorno do `scanf` para evitar entradas inválidas.
- Adicionar extrato de movimentações.
- Limitar tentativas de login.

## 📄 Licença

Projeto de caráter acadêmico, de uso livre para estudo.
