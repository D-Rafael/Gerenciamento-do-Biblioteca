// ===============================
// ARQUIVO: main.c
// ===============================
// Função principal e menus do Sistema de Biblioteca
// ===============================

#include <stdio.h>      // printf, scanf
#include <stdlib.h>     // system, malloc, free
#include <locale.h>     // setlocale
#include <time.h>       // time, localtime
#include "biblioteca.h" // Header com structs, constantes e protótipos

// ===============================
// VARIÁVEIS GLOBAIS
// ===============================
// Vetores principais para armazenar dados no sistema

Livro livros[MAX_LIVROS];
Usuario usuarios[MAX_USUARIOS];
Emprestimo emprestimos[MAX_EMPRESTIMOS];

// Contadores para cada tipo de dado
int totalLivros = 0;
int totalUsuarios = 0;
int totalEmprestimos = 0;

// ===============================
// PROTÓTIPOS DOS MENUS
// ===============================
void menu_livro();
void menu_usuario();
void menu_emprestimo();
Data data_atual(); // função auxiliar de data atual

// ===============================
// FUNÇÃO PRINCIPAL
// ===============================
int main() {
    setlocale(LC_ALL, "Portuguese"); // Permite acentuação no terminal
	carregarLivros();
    int opcao;

    do {
        system("cls"); // Limpa a tela (funciona no Windows)
        printf("#=================================#\n");
        printf("#\tSISTEMA DE BIBLIOTECA\n");
        printf("#=================================#\n");
        printf("#\t1 - Gerenciar Livros\n");
        printf("#\t2 - Gerenciar Usuários\n");
        printf("#\t3 - Gerenciar Empréstimos\n");
        printf("#\t0 - Sair\n");
        printf("#=================================#\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                menu_livro();
                break;
            case 2:
                menu_usuario();
                break;
            case 3:
                menu_emprestimo();
                break;
            case 0:
                printf("\nSaindo do sistema...\n");
                system("pause");
                break;
            default:
                printf("\nOpção inválida!\n");
                system("pause");
                break;
        }

    } while (opcao != 0);

    return 0;
}

// ===============================
// MENU DE LIVROS
// ===============================
void menu_livro() {
    int opcao;

    do {
        system("cls");
        printf("#=================================#\n");
        printf("#\tMENU - LIVROS\n");
        printf("#=================================#\n");
        printf("# 1 - Cadastrar Livro\n");
        printf("# 2 - Listar Todos os Livros\n");
        printf("# 3 - Pesquisar Livro\n");
        printf("# 4 - Atualizar Dados\n");
        printf("# 0 - Voltar\n");
        printf("#=================================#\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarLivro(); // chama a função do arquivo livros.c
                system("pause");
                break;
            case 2:
            	 printf("Função de busca ainda não implementada.\n");
                //listarLivros(); // (ainda será criada no passo seguinte)
                system("pause");
                break;
            case 3:
                printf("Função de pesquisa ainda não implementada.\n");
                system("pause");
                break;
            case 4:
                printf("Função de atualização ainda não implementada.\n");
                system("pause");
                break;
            case 0:
                printf("\nVoltando ao menu principal...\n");
                system("pause");
                break;
            default:
                printf("\nOpção inválida!\n");
                system("pause");
                break;
        }

    } while (opcao != 0);
}

// ===============================
// MENU DE USUÁRIOS
// ===============================
void menu_usuario() {
    int opcao;

    do {
        system("cls");
        printf("#=================================#\n");
        printf("#\tMENU - USUÁRIOS\n");
        printf("#=================================#\n");
        printf("# 1 - Cadastrar Usuário\n");
        printf("# 2 - Listar Usuários\n");
        printf("# 3 - Buscar Usuário\n");
        printf("# 4 - Atualizar Dados\n");
        printf("# 0 - Voltar\n");
        printf("#=================================#\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
            	 printf("Função de busca ainda não implementada.\n");
                //cadastrarUsuario(); // será feita em usuarios.c
                system("pause");
                break;
            case 2:
            	 printf("Função de busca ainda não implementada.\n");
                //listarUsuarios(); // será feita em usuarios.c
                system("pause");
                break;
            case 3:
                printf("Função de busca ainda não implementada.\n");
                system("pause");
                break;
            case 4:
                printf("Função de atualização ainda não implementada.\n");
                system("pause");
                break;
            case 0:
                printf("\nVoltando ao menu principal...\n");
                system("pause");
                break;
            default:
                printf("\nOpção inválida!\n");
                system("pause");
                break;
        }

    } while (opcao != 0);
}

// ===============================
// MENU DE EMPRÉSTIMOS
// ===============================
void menu_emprestimo() {
    int opcao;

    do {
        system("cls");
        printf("#=================================#\n");
        printf("#\tMENU - EMPRÉSTIMOS\n");
        printf("#=================================#\n");
        printf("# 1 - Realizar Empréstimo\n");
        printf("# 2 - Registrar Devolução\n");
        printf("# 3 - Listar Empréstimos Ativos\n");
        printf("# 0 - Voltar\n");
        printf("#=================================#\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
            	 printf("Função de busca ainda não implementada.\n");
                //realizarEmprestimo(); // será feita em emprestimos.c
                system("pause");
                break;
            case 2:
            	 printf("Função de busca ainda não implementada.\n");
                //realizarDevolucao(); // será feita em emprestimos.c
                system("pause");
                break;
            case 3:
            	 printf("Função de busca ainda não implementada.\n");
                //listarEmprestimos(); // será feita em emprestimos.c
                system("pause");
                break;
            case 0:
                printf("\nVoltando ao menu principal...\n");
                system("pause");
                break;
            default:
                printf("\nOpção inválida!\n");
                system("pause");
                break;
        }

    } while (opcao != 0);
}

// ===============================
// FUNÇÃO AUXILIAR - PEGAR DATA ATUAL
// ===============================
// Retorna a data atual do sistema no formato struct Data
Data data_atual() {
    Data dataA;
    time_t agora = time(NULL);           // pega o tempo atual em segundos
    struct tm *info = localtime(&agora); // converte pra data/hora local

    dataA.dia = info->tm_mday;
    dataA.mes = info->tm_mon + 1;
    dataA.ano = info->tm_year + 1900;

    return dataA;
}
