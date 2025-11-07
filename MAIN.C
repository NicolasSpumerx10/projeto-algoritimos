#include <stdio.h>
#include <string.h>
#include <stdbool.h> // Para usar booleanos em C

#define MAX_ALUNOS 100 

typedef struct{
    char nome[100];
    int idade;
    char sala[10];
    int presenca;
    float nota_1, nota_2, nota_3;
    char situacao[30];
} Aluno;

Aluno alunos[MAX_ALUNOS]; // Array principal para armazenar os alunos
int num_alunos = 0;       // Contador para rastrear quantos alunos estão cadastrados

/*
    calcularMediaFrequencia

    Função para calcular a média ponderada das notas do aluno e Frequência.
    Retorna um código inteiro representando a situação:
    1 - Aprovado
    2 - Recuperacao
    3 - Reprovado (por nota ou frequência)
    ---
    Desde: 03/11/2025
    Autor: Nicolas - Arthur
    Versão: 1.0
*/
int calcularMediaFrequencia(int frequencia, float nota1, float nota2, float nota3){
    float media = ((nota1 * 2) + (nota2 * 3) + (nota3 * 5)) / 10;
    
    if (frequencia < 75){
        return 3; // Reprovado por frequência
    } else {
        if (media >= 60.0){
            return 1; // Aprovado
        } else if (media >= 50.0){
            return 2; // Recuperação
        } else {
            return 3; // Reprovado por nota
        }
    }
}

/*
    pegarNota

    Função para pegar nota do aluno.
    Irá validar se a nota está entre 0 e 100.
    Retorna a nota como float.
    ---
    Desde: 03/11/2025
    Autor: Nicolas - Arthur
    Versão: 1.0
*/
float pegarNota(int numeroNota){ 
    float nota;
    while (true){
        printf("Digite a nota %d (0 a 100): ", numeroNota);
        scanf("%f", &nota);
        
        
        getchar();
        
        if (nota >= 0.0 && nota <= 100.0){
            return nota;
        } else {
            printf("Nota invalida! Tente novamente (entre 0 e 100).\n");
        }
    }
}

/*
    armazenarAluno

    Função para armazenar o aluno na próxima posição disponível do array global.
    ---
    Desde: 03/11/2025
    Autor: Nicolas - Arthur
    Versão: 1.1 (Revisado para armazenamento em array)
*/
void armazenarAluno(Aluno aluno){
    if (num_alunos < MAX_ALUNOS) {
        alunos[num_alunos] = aluno;
        num_alunos++;
        printf("\nAluno %s cadastrado com sucesso! (Total: %d)\n", aluno.nome, num_alunos);
    } else {
        printf("\nErro: O limite maximo de %d alunos foi atingido.\n", MAX_ALUNOS);
    }
}

/*
    cadastrarAluno

    Função para cadastrar aluno.
    Pede os dados do aluno, valida notas, calcula situação e armazena.
    ---
    Desde: 03/11/2025
    Autor: Nicolas - Arthur
    Versão: 1.1 (Revisado)
*/
void cadastrarAluno(){
    Aluno novoAluno;
    int situacao_codigo;

    printf("\n------ Cadastro de Aluno ------\n\n");
    printf("Digite o nome do aluno: ");
    fgets(novoAluno.nome, sizeof(novoAluno.nome), stdin);

    printf("Digite a idade do aluno: ");
    scanf("%d", &novoAluno.idade);
    getchar();

    printf("Digite a sala do aluno: ");
    fgets(novoAluno.sala, sizeof(novoAluno.sala), stdin);

    printf("Digite a presenca do aluno (em porcentagem e apenas o numero): ");
    scanf("%d", &novoAluno.presenca);
    getchar();

    novoAluno.nota_1 = pegarNota(1);
    novoAluno.nota_2 = pegarNota(2);
    novoAluno.nota_3 = pegarNota(3);


    situacao_codigo = calcularMediaFrequencia(novoAluno.presenca, novoAluno.nota_1, novoAluno.nota_2, novoAluno.nota_3);

    switch (situacao_codigo) {
        case 1:
            strcpy(novoAluno.situacao, "Aprovado");
            break;
        case 2:
            strcpy(novoAluno.situacao, "Recuperacao");
            break;
        case 3:
        	strcpy(novoAluno.situacao, "Reprovado");
            break;
        default:
            strcpy(novoAluno.situacao, "Reprovado");
            break;
    }

    armazenarAluno(novoAluno);
}

/*
    listarAlunos

    Função para listar os alunos armazenados no array em memória.
    ---
    Desde: 03/11/2025
    Autor: Nicolas - Arthur
    Versão: 1.1 (Implementado)
*/
void listarAlunos(){
    printf("\n------ Lista de Alunos Cadastrados (%d/%d) ------\n", num_alunos, MAX_ALUNOS);

    if (num_alunos == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }

    printf("| Nome                  | Sala | Presenca | Nota 1 | Nota 2 | Nota 3 | Situacao      |\n");
    printf("|-----------------------|------|----------|--------|--------|--------|---------------|\n");

    for (int i = 0; i < num_alunos; i++) {
        printf("| %s | %s | %d | %.2f | %.2f | %.2f | %s |\n",
            alunos[i].nome,
            alunos[i].sala,
            alunos[i].presenca,
            alunos[i].nota_1,
            alunos[i].nota_2,
            alunos[i].nota_3,
            alunos[i].situacao
        );
    }
    printf("|-----------------------|------|----------|--------|--------|--------|---------------|\n");
}


/*
    main

    Função principal para pegar funcionalidade desejada.
    Menu com as opções cadastrar e listar alunos.
    ---
    Desde: 03/11/2025
    Autor: Nicolas - Arthur
    Versão: 1.1 (Revisado)
*/
int main() {
    printf("------ Bem-Vindo(a) ao Gestao Escolar Virtual ------\n\n");

    while(true){
        int opcao;
        
        printf("\nEscolha uma das opcoes abaixo:\n");
        printf("1 - Cadastrar Aluno e notas\n");
        printf("2 - Listar Alunos\n");
        printf("3 - Sair\n");
        printf("-> ");
        
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                cadastrarAluno();
                break;
            case 2:
                listarAlunos();
                break;
            case 3:
                printf("\nSaindo do sistema...\n");
                return 0; // Sai do main
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    }

    return 0;
}
