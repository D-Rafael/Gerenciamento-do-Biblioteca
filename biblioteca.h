#ifndef BIBLIOTECA_H // Evita que o arquivo seja incluído mais de uma vez
#define BIBLIOTECA_H

#include <stdio.h>          // Biblioteca padrão de entrada e saída (printf, scanf)
#include <stdlib.h>         // Funções gerais (malloc, free, system)
#include <string.h>         // Manipulação de strings (strcpy, strcmp, strlen)
#include <time.h>           // Manipulação de datas (calcular datas de empréstimo)

// =======================
// CONSTANTES DO SISTEMA
// =======================

#define MAX_LIVROS 100       // Limite de livros cadastrados
#define MAX_USUARIOS 100     // Limite de usuários cadastrados
#define MAX_EMPRESTIMOS 200  // Limite máximo de empréstimos cadastrados

// =======================
// ENUMS E STRUCTS AUXILIARES
// =======================

// Estado do empréstimo
typedef enum {
    ATIVO,
    DEVOLVIDO
} StatusEmprestimo;

// Estado do livro
typedef enum {
    DISPONIVEL,
    EMPRESTADO
} StatusLivro;

// Estrutura para armazenar uma data (dia/mês/ano)
typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

// =======================
// STRUCTS PRINCIPAIS
// =======================

// Armazenando os dados de um livro
typedef struct {
    int codigo;
    char titulo[100];
    char autor[80];
    char editora[60];
    int ano;
    int exemplares;
    StatusLivro status;
} Livro;

// Armazenando os dados de um usuário
typedef struct {
    int matricula;
    char nome[100];
    char curso[50];
    char telefone[15];
    Data dataCadastro;
} Usuario;

// Armazenando os dados de um empréstimo
typedef struct {
    int codigo;
    int matriculaUsuario;
    int codigoLivro;
    Data dataEmprestimo;
    Data dataPrevistaDevolucao;
    StatusEmprestimo status;
} Emprestimo;

// =======================
// PROTÓTIPOS DE FUNÇÕES
// =======================
// aqui só declarei as funções, o código delas será escrito nos arquivos .c
void inicializarSistema(); //Inicializa o Sistema
void menuPrincipal(); //Mostra o menu principal e gerencia as opções

// Livros
void cadastrarLivro(); //Cadastra um novo livro
void listarLivros(); // Lista todos os livros cadastrados
void salvarLivros(); // Salva os livros no arquivo "livros.txt"
void carregarLivros(); // Carrega os livros do arquivo "livros.txt"

// Usuários
void cadastrarUsuario(); // Cadastra um novo usuário
void listarUsuarios(); // Lista todos os usuários cadastrados
void salvarUsuarios(); // Salva os usuários no arquivo "usuarios.txt"
void carregarUsuarios(); // Carrega os usuários do arquivo "usuarios.txt"

// Empréstimos
void realizarEmprestimo(); // Realiza um novo empréstimo
void realizarDevolucao(); // Marca um empréstimo como devolvido
void listarEmprestimos(); // Lista todos os empréstimos ativos
void salvarEmprestimos(); // Salva os empréstimos no arquivo "emprestimos.txt"
void carregarEmprestimos(); // Carrega os empréstimos do arquivo "emprestimos.txt"

#endif // Fecha a proteção contra inclusão duplicada
