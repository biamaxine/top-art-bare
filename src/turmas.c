// -----------------------------------------------------------------------------
// turmas.c
// -----------------------------------------------------------------------------

// Pelo que entendi, o desafio configura cada Registro de Turma como uma relação
// N:M entre um Discente e um Curso.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "turmas.h"
#include "discentes.h"
#include "cursos.h"
#include "utils.h"

Turma turmas[MAX_TURMAS];
int numTurmas = 0;

extern int incrementarParticipantesCurso(int codigo);
extern void decrementarParticipantesCurso(int codigo);

void inicializarTurmas() {
    FILE *f = fopen("turmas.txt", "r");
    if (!f) return;
    numTurmas = 0;

    while (numTurmas < MAX_TURMAS &&
           fscanf(f, "%d;%14[^;];%d;%d;%f;%d", &turmas[numTurmas].numero,
                  turmas[numTurmas].cpf, &turmas[numTurmas].codigo,
                  &turmas[numTurmas].ano, &turmas[numTurmas].nota,
                  &turmas[numTurmas].horas_participacao) == 6) {
        numTurmas++;
    }

    fclose(f);
}

void salvarTurmas() {
    FILE *f = fopen("turmas.txt", "w");
    if (!f) {
        printf("Erro ao salvar turmas.\n");
        return;
    }

    for (int i = 0; i < numTurmas; i++) {
        fprintf(f, "%d;%s;%d;%d;%.2f;%d\n", turmas[i].numero, turmas[i].cpf,
                turmas[i].codigo, turmas[i].ano, turmas[i].nota,
                turmas[i].horas_participacao);
    }

    fclose(f);
}

void listarTurmas() {
    if (numTurmas == 0) {
        printf("Nenhuma turma cadastrada.\n");
        return;
    }

    printf("\n%-5s %-6s %-15s %-6s %-5s %-6s %-5s\n", "Idx", "Número", "CPF", "Código", "Ano", "Nota", "Horas");

    for (int i = 0; i < numTurmas; i++) {
        printf("%-5d %-6d %-15s %-6d %-5d %-6.2f %-5d\n", i, turmas[i].numero, turmas[i].cpf,
               turmas[i].codigo, turmas[i].ano, turmas[i].nota, turmas[i].horas_participacao);
    }
}

int turmaDuplicada(int numero, const char* cpf, int codigo, int excetoIndice) {
    for (int i = 0; i < numTurmas; i++) {
        if (i == excetoIndice) continue;
        if (turmas[i].numero == numero && strcmp(turmas[i].cpf, cpf) == 0 && turmas[i].codigo == codigo)
            return 1;
    }

    return 0;
}

void inserirTurma() {
    if (numTurmas >= MAX_TURMAS) {
        printf("Limite de turmas atingido!\n");
        return;
    }

    Turma nova;
    capturarInteiro("Número da turma: ", &nova.numero);
    capturarString("CPF do discente: ", nova.cpf, 15);
    if (!buscarDiscentePorCpf(nova.cpf)) {
        printf("Discente não encontrado.\n");
        return;
    }

    capturarInteiro("Código do curso: ", &nova.codigo);
    if (!buscarCursoPorCodigo(nova.codigo)) {
        printf("Curso não encontrado.\n");
        return;
    }

    if (turmaDuplicada(nova.numero, nova.cpf, nova.codigo, -1)) {
        printf("Este discente já está matriculado nessa turma/curso.\n");
        return;
    }

    capturarInteiro("Ano: ", &nova.ano);
    capturarFlutuante("Nota (0-10): ", &nova.nota);
    if (nova.nota < 0 || nova.nota > 10) {
        printf("Nota inválida.\n");
        return;
    }

    capturarInteiro("Horas de participação: ", &nova.horas_participacao);
    if (nova.horas_participacao < 0) {
        printf("Horas inválidas.\n");
        return;
    }

    turmas[numTurmas++] = nova;
    if (!incrementarParticipantesCurso(nova.codigo)) {
      printf("Curso sem vagas disponíveis.\n");
      return;
    }
    salvarTurmas();
    salvarCursos();
    printf("Turma inserida com sucesso!\n");
}

void editarTurma() {
    listarTurmas();
    if (numTurmas == 0) return;

    int idx;
    capturarInteiro("Índice da turma a editar: ", &idx);
    if (idx < 0 || idx >= numTurmas) {
        printf("Índice inválido.\n");
        return;
    }

    int codigoAntigo = turmas[idx].codigo;

    printf("Deixe em branco para manter o valor atual.\n");

    int novoNum;
    capturarInteiro("Novo número (-1 para manter): ", &novoNum);
    int finalNum = (novoNum != -1) ? novoNum : turmas[idx].numero;

    char novoCpf[15];
    capturarString("Novo CPF: ", novoCpf, 15);
    char finalCpf[15];
    if (strlen(novoCpf) > 0) {
        if (!buscarDiscentePorCpf(novoCpf)) {
            printf("CPF não encontrado.\n");
            return;
        }
        strcpy(finalCpf, novoCpf);
    } else {
        strcpy(finalCpf, turmas[idx].cpf);
    }

    int novoCodigo;
    capturarInteiro("Novo código de curso (-1 para manter): ", &novoCodigo);
    int finalCodigo = (novoCodigo != -1) ? novoCodigo : turmas[idx].codigo;

    if (turmaDuplicada(finalNum, finalCpf, finalCodigo, idx)) {
        printf("Duplicidade de matrícula detectada.\n");
        return;
    }


    int codigoMudou = (novoCodigo != -1 && novoCodigo != codigoAntigo);
    if (codigoMudou) {
        if (!incrementarParticipantesCurso(finalCodigo)) {
            printf("Curso sem vagas disponíveis ou inválido.\n");
            return;
        }
        decrementarParticipantesCurso(codigoAntigo);
    }

    // ---------- APLICAÇÃO DAS ALTERAÇÕES ----------
    turmas[idx].numero = finalNum;
    strcpy(turmas[idx].cpf, finalCpf);
    turmas[idx].codigo = finalCodigo;

    int novoAno;
    capturarInteiro("Novo ano (-1 para manter): ", &novoAno);
    if (novoAno != -1) turmas[idx].ano = novoAno;

    float novaNota;
    capturarFlutuante("Nova nota (-1 para manter): ", &novaNota);
    if (novaNota != -1.0f) {
        if (novaNota >= 0.0f && novaNota <= 10.0f) turmas[idx].nota = novaNota;
    }

    int novasHoras;
    capturarInteiro("Novas horas participação (-1 para manter): ", &novasHoras);
    if (novasHoras != -1) {
        if (novasHoras >= 0) turmas[idx].horas_participacao = novasHoras;
    }

    salvarTurmas();
    salvarCursos();
    printf("Turma editada com sucesso!\n");
}

void excluirTurma() {
    listarTurmas();
    if (numTurmas == 0) return;

    int idx;
    capturarInteiro("Índice da turma a excluir: ", &idx);
    if (idx < 0 || idx >= numTurmas) {
        printf("Índice inválido.\n");
        return;
    }

    decrementarParticipantesCurso(turmas[idx].codigo);
    for (int i = idx; i < numTurmas - 1; i++) {
        turmas[i] = turmas[i + 1];
    }

    numTurmas--;
    salvarTurmas();
    salvarCursos();
    printf("Turma excluída com sucesso!\n");
}

void pesquisarTurma() {
    char termo[100];
    capturarString("Número da turma ou CPF: ", termo, 100);
    printf("\n%-6s %-15s %-6s %-5s %-6s %-5s\n", "Número", "CPF", "Código", "Ano", "Nota", "Horas");
    int encontrou = 0;

    for (int i = 0; i < numTurmas; i++) {
        char numStr[12];
        sprintf(numStr, "%d", turmas[i].numero);
        if (strstr(numStr, termo) || strstr(turmas[i].cpf, termo)) {
            printf("%-6d %-15s %-6d %-5d %-6.2f %-5d\n", turmas[i].numero, turmas[i].cpf,
                   turmas[i].codigo, turmas[i].ano, turmas[i].nota, turmas[i].horas_participacao);
            encontrou = 1;
        }
    }

    if (!encontrou) printf("Nenhum resultado.\n");
}

void removerTurmasPorCpf(const char* cpf) {
    int i = 0;
    while (i < numTurmas) {
        if (strcmp(turmas[i].cpf, cpf) == 0) {
            decrementarParticipantesCurso(turmas[i].codigo);
            for (int j = i; j < numTurmas - 1; j++) {
                turmas[j] = turmas[j + 1];
            }
            numTurmas--;
        } else {
            i++;
        }
    }

    salvarTurmas();
    salvarCursos();
}

void removerTurmasPorCodigo(int codigo) {
    int i = 0;
    while (i < numTurmas) {
        if (turmas[i].codigo == codigo) {
            // decrementa o contador do curso (já será removido, mas por segurança)
            decrementarParticipantesCurso(codigo);
            for (int j = i; j < numTurmas - 1; j++) {
                turmas[j] = turmas[j + 1];
            }
            numTurmas--;
        } else {
            i++;
        }
    }

    salvarTurmas();
    salvarCursos();
}

void menuTurmas() {
    int opcao;
    do {
        exibirSubMenu("Turmas");
        capturarInteiro("", &opcao);
        switch (opcao) {
            case 1: inserirTurma(); break;
            case 2: editarTurma(); break;
            case 3: excluirTurma(); break;
            case 4: pesquisarTurma(); break;
            case 5: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 5);
}
