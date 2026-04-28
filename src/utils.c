// -----------------------------------------------------------------------------
// utils.c
// -----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void capturarInteiro(const char *message, int *var) {
    int check;
    do {
        check = 0;
        printf("%s", message);
        check = scanf("%d", var);
        limparBuffer();
        if (check == EOF) {
            fprintf(stderr, "ERROR: Fim inesperado do arquivo.\nEncerrando aplicação...\n");
            exit(EXIT_FAILURE);
        }
        if (check != 1) printf("Entrada inválida.\nTente novamente\n\n");
    } while (check != 1);
}

void capturarFlutuante(const char *message, float *var) {
    int check;
    do {
        check = 0;
        printf("%s", message);
        check = scanf("%f", var);
        limparBuffer();
        if (check == EOF) {
            fprintf(stderr, "ERROR: Fim inesperado do arquivo.\nEncerrando aplicação...\n");
            exit(EXIT_FAILURE);
        }
        if (check != 1) printf("Entrada inválida.\nTente novamente\n\n");
    } while (check != 1);
}

void capturarString(const char *message, char *var, int size) {
    int check;
    var[0] = '\0';
    do {
        check = 0;
        printf("%s", message);
        if (fgets(var, size, stdin) != NULL) {
            check = 1;
            int i = 0, buffer = 1;
            while (var[i] != '\0') {
                if (var[i] == '\n') {
                    var[i] = '\0';
                    buffer = 0;
                    break;
                }
                i++;
            }
            if (buffer) limparBuffer();
        } else {
            if (feof(stdin)) {
                fprintf(stderr, "ERROR: Fim inesperado do arquivo.\nEncerrando aplicação...\n");
                exit(EXIT_FAILURE);
            }
            printf("Entrada inválida.\nTente novamente\n\n");
        }
    } while (check != 1);
}

void exibirMenuPrincipal() {
    printf("\n===== SISTEMA TOPARTBARÉ =====\n");
    printf("1. Discentes\n");
    printf("2. Cursos\n");
    printf("3. Turmas\n");
    printf("4. Relatórios\n");
    printf("5. Sair\n");
    printf("Escolha uma Opção: ");
}

void exibirSubMenu(const char *entidade) {
    printf("\n-- %s --\n", entidade);
    printf("1. Inserir\n");
    printf("2. Editar\n");
    printf("3. Excluir\n");
    printf("4. Pesquisar\n");
    printf("5. Voltar\n");
    printf("Escolha uma Opção: ");
}

void exibirMenuRelatorios() {
    printf("\n===== RELATÓRIOS =====\n");
    printf("1. Listagem do cpf, nome e idade dos discentes.\n");
    printf("2. Listagem dos códigos, nomes, horas e número de vagas dos cursos.\n");
    printf("3. Listagem de todos os discentes a partir de uma palavra do nome.\n");
    printf("4. Listagem do número da turma, cpf, nome e nota do discente.\n");
    printf("5. Listagem dos números das turmas, cpf, nome e nota do discente, bem como o código e nome do curso.\n");
    printf("6. Listagem do cpf, nome e nota do discente conforme o número da turma.\n");
    printf("7. Listagem de todas as turmas, bem como a média das notas dos discentes.\n");
    printf("8. Voltar\n");
    printf("Escolha uma Opção: ");
}
