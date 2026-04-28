// -----------------------------------------------------------------------------
// relatorios.c
// -----------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>
#include "relatorios.h"
#include "discentes.h"
#include "cursos.h"
#include "turmas.h"
#include "utils.h"

void relatorioA() {
    printf("\n--- RELATÓRIO A: Discentes ---\n");
    if (numDiscentes == 0) {
        printf("Nenhum discente cadastrado.\n");
        return;
    }

    printf("%-15s %-30s %-5s\n", "CPF", "Nome", "Idade");
    for (int i = 0; i < numDiscentes; i++) {
        printf("%-15s %-30s %-5d\n", discentes[i].cpf, discentes[i].nome, discentes[i].idade);
    }
}

void relatorioB() {
    printf("\n--- RELATÓRIO B: Cursos ---\n");
    if (numCursos == 0) {
        printf("Nenhum curso cadastrado.\n");
        return;
    }

    printf("%-10s %-30s %-6s %-6s\n", "Código", "Nome", "Horas", "Vagas");
    for (int i = 0; i < numCursos; i++) {
        printf("%-10d %-30s %-6d %-6d\n", cursos[i].codigo, cursos[i].nome,
               cursos[i].horas, cursos[i].vagas);
    }
}

void relatorioC() {
    char palavra[100];
    capturarString("Digite uma palavra para buscar no nome: ", palavra, 100);
    printf("\n--- RELATÓRIO C: Discentes com '%s' no nome ---\n", palavra);
    printf("%-15s %-30s %-5s\n", "CPF", "Nome", "Idade");
    int encontrou = 0;

    for (int i = 0; i < numDiscentes; i++) {
        if (strstr(discentes[i].nome, palavra)) {
            printf("%-15s %-30s %-5d\n", discentes[i].cpf, discentes[i].nome, discentes[i].idade);
            encontrou = 1;
        }
    }

    if (!encontrou) printf("Nenhum discente encontrado.\n");
}

void relatorioD() {
    printf("\n--- RELATÓRIO D: Turma, CPF, Nome e Nota ---\n");
    if (numTurmas == 0) {
        printf("Nenhuma turma cadastrada.\n");
        return;
    }

    printf("%-6s %-15s %-30s %-6s\n", "Turma", "CPF", "Nome", "Nota");
    for (int i = 0; i < numTurmas; i++) {
        Discente* d = buscarDiscentePorCpf(turmas[i].cpf);
        printf("%-6d %-15s %-30s %-6.2f\n", turmas[i].numero, turmas[i].cpf,
               d ? d->nome : "DESCONHECIDO", turmas[i].nota);
    }
}

void relatorioE() {
    printf("\n--- RELATÓRIO E: Turma, CPF, Nome, Nota, Código e Nome Curso ---\n");
    if (numTurmas == 0) {
        printf("Nenhuma turma cadastrada.\n");
        return;
    }

    printf("%-6s %-15s %-30s %-6s %-6s %-30s\n", "Turma", "CPF", "Nome", "Nota", "Cód.", "Nome Curso");
    for (int i = 0; i < numTurmas; i++) {
        Discente* d = buscarDiscentePorCpf(turmas[i].cpf);
        Curso* c = buscarCursoPorCodigo(turmas[i].codigo);
        printf("%-6d %-15s %-30s %-6.2f %-6d %-30s\n", turmas[i].numero, turmas[i].cpf,
               d ? d->nome : "DESCONHECIDO", turmas[i].nota,
               turmas[i].codigo, c ? c->nome : "DESCONHECIDO");
    }
}

void relatorioF() {
    int numTurma;
    capturarInteiro("Número da turma: ", &numTurma);
    printf("\n--- RELATÓRIO F: Discentes da turma %d ---\n", numTurma);
    printf("%-15s %-30s %-6s\n", "CPF", "Nome", "Nota");
    int encontrou = 0;

    for (int i = 0; i < numTurmas; i++) {
        if (turmas[i].numero == numTurma) {
            Discente* d = buscarDiscentePorCpf(turmas[i].cpf);
            printf("%-15s %-30s %-6.2f\n", turmas[i].cpf,
                   d ? d->nome : "DESCONHECIDO", turmas[i].nota);
            encontrou = 1;
        }
    }

    if (!encontrou) printf("Turma não encontrada ou sem discentes.\n");
}

void relatorioG() {
    printf("\n--- RELATÓRIO G: Média de notas por turma ---\n");
    if (numTurmas == 0) {
        printf("Nenhuma turma cadastrada.\n");
        return;
    }

    typedef struct {
        int numero;
        float soma;
        int cont;
    } Estatistica;
    Estatistica stats[MAX_TURMAS];
    int numStats = 0;

    for (int i = 0; i < numTurmas; i++) {
        int num = turmas[i].numero;
        int j;
        for (j = 0; j < numStats; j++) {
            if (stats[j].numero == num) {
                stats[j].soma += turmas[i].nota;
                stats[j].cont++;
                break;
            }
        }
        if (j == numStats) {
            stats[numStats].numero = num;
            stats[numStats].soma = turmas[i].nota;
            stats[numStats].cont = 1;
            numStats++;
        }
    }

    printf("%-6s %-10s\n", "Turma", "Média");
    for (int i = 0; i < numStats; i++) {
        float media = stats[i].cont ? stats[i].soma / stats[i].cont : 0;
        printf("%-6d %-10.2f\n", stats[i].numero, media);
    }
}

void menuRelatorios() {
    int opcao;
    do {
        exibirMenuRelatorios();
        capturarInteiro("", &opcao);
        switch (opcao) {
            case 1: relatorioA(); break;
            case 2: relatorioB(); break;
            case 3: relatorioC(); break;
            case 4: relatorioD(); break;
            case 5: relatorioE(); break;
            case 6: relatorioF(); break;
            case 7: relatorioG(); break;
            case 8: break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 8);
}
