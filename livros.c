#include <stdio.h>          // Biblioteca padrão de entrada e saída (printf, scanf)
#include <stdlib.h>         // Funções gerais (malloc, free, system)
#include <string.h>         // Manipulação de strings (strcpy, strcmp, strlen)
#include <time.h>           // Manipulação de datas (calcular datas de empréstimo)
#include "biblioteca.h" 	//Incluindo a biblioteca que criei
#include <locale.h>

// Variáveis globais (declaradas normalmente no topo do arquivo)
extern Livro livros[MAX_LIVROS]; // Vetor de livros
extern int totalLivros;          // Contador de livros cadastrados

// ============================
// FUNÇÃO PARA CADASTRAR LIVROS
// ============================

void cadastrarLivro(){
 // Verifica se ainda há espaço para mais livros
	if(totalLivros >= MAX_LIVROS){
		printf("\nChegou ao limite máximo de livros cadastrados no Sistema!\n");
		return;
	}
	
	Livro novoLivro; // Cria uma variável temporária para o novo livro
	
	printf("\n=== Cadastro de Novo Livro ===\n");
	// Solicita os dados do livro
	printf("Código: ");
	scanf("%d", &novoLivro.codigo);
	
	// Verifica se já existe um livro com o mesmo código
	int i;
	for(i = 0; i < totalLivros; i++){
		if(livros[i].codigo == novoLivro.codigo){
		printf("\nJá existe um livro com esse código!\n");
		return;
		}
	}
	
	getchar(); // remove o \n deixado pelo scanf
	
	printf("Título: ");
	fgets(novoLivro.titulo, 100, stdin);
	novoLivro.titulo[strcspn(novoLivro.titulo, "\n")] = '\0';// Remove o \n
	
	printf("Autor: ");
	fgets(novoLivro.autor, 80, stdin);
	novoLivro.autor[strcspn(novoLivro.autor, "\n")] = '\0';
	
	printf("Editora: ");
	fgets(novoLivro.editora,60,stdin);
	novoLivro.editora[strcspn(novoLivro.editora,"\n")] = '\0';
	
	printf("Ano de publicação: ");
	scanf("%d", &novoLivro.ano);
	
	printf("Número de exemplares: ");
	scanf("%d", &novoLivro.exemplares);
	
	// Define o status inicial do livro
    novoLivro.status = DISPONIVEL;

    // Armazena o novo livro no vetor principal
    livros[totalLivros] = novoLivro;
    totalLivros++;

    // Salva os dados no arquivo
    salvarLivros();

    printf("\nLivro cadastrado com sucesso!\n");
}

// ============================================
// SALVAR LIVROS EM ARQUIVO (dados/livros.txt)
// ============================================

void salvarLivros() {
    FILE *arquivo = fopen("dados/livros.txt", "w"); // Abre o arquivo para escrita

    if (arquivo == NULL) { // Se não conseguir abrir o arquivo
        printf("\nErro ao abrir o arquivo de livros para salvar!\n");
        return;
    }

    // Percorre todos os livros cadastrados e grava cada um
    int i;
    for (i = 0; i < totalLivros; i++) {
        fprintf(arquivo, "%d;%s;%s;%s;%d;%d;%d\n",
            livros[i].codigo,
            livros[i].titulo,
            livros[i].autor,
            livros[i].editora,
            livros[i].ano,
            livros[i].exemplares,
            livros[i].status
        );
    }

    fclose(arquivo); // Fecha o arquivo
    printf("\nDados dos livros salvos com sucesso!\n");
}

// ======================================
// FUNÇÃO PARA CARREGAR OS LIVROS DO ARQUIVO .TXT
// ======================================

void carregarLivros(){
    FILE *arquivo = fopen("livros.txt", "r"); // abre o arquivo para leitura
    
    if(arquivo == NULL){
        printf("\nNenhum arquivo de livros encontrado. Será criado um novo ao salvar.\n");
        return;
    }

    totalLivros = 0; // zera o contador antes de carregar

    // lê cada linha e preenche o array de livros
    while(fscanf(arquivo, "%d;%99[^;];%99[^;];%99[^;];%d;%d\n",
        &livros[totalLivros].codigo,
        livros[totalLivros].titulo,
        livros[totalLivros].autor,
        livros[totalLivros].editora,
        &livros[totalLivros].ano,
        &livros[totalLivros].exemplares) == 6)
    {
        totalLivros++; // conta mais um livro lido
    }

    fclose(arquivo); // fecha o arquivo
    printf("\n%d livros carregados do arquivo com sucesso!\n", totalLivros);
}

/*--EXPLICAÇÕES
	======================================
	// strcspn(string, "caracteres")
	// Retorna a POSIÇÃO do PRIMEIRO caractere da lista que aparece na string
	// Ex: strcspn(nome, "\n") ? retorna o índice do \n
	// USO COMUM com fgets:
	//   - fgets deixa \n no final
	//   - strcspn encontra onde está o \n
	//   - Substituímos por \0 ? remove o Enter!
	=======================================
	// stdin = "standard input"
	// É o fluxo de entrada padrão do sistema (geralmente o TECLADO)
	// Usado com fgets(), scanf(), getchar(), etc.
	// Representa onde o usuário digita os dados	
	=======================================
	// fgets(string, tamanho_max, fonte)
	// Lê UMA LINHA inteira do fluxo (ex: stdin) até:
	//   - Encontrar \n (Enter)
	//   - Ou atingir (tamanho_max - 1) caracteres
	//   - Ou fim do arquivo
	// VANTAGENS:
	//   - NÃO causa buffer overflow (seguro!)
	//   - Lê ESPAÇOS e caracteres especiais
	//   - Inclui o \n no final da string (se couber)
	// DESVANTAGEM:
	//   - Pode deixar o \n no final ? use strcspn para remover!
*/
