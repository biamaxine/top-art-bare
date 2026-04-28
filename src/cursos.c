// -----------------------------------------------------------------------------
// cursos.c
// -----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cursos.h"
#include "utils.h"

Curso cursos[MAX_CURSOS];
int numCursos = 0;

static int indicePorCodigo(int codigo) {
    for (int i = 0; i < numCursos; i++) {
        if (cursos[i].codigo == codigo) return i;
    }

    return -1;
}

Curso* buscarCursoPorCodigo(int codigo) {
    int idx = indicePorCodigo(codigo);
    if (idx == -1) return NULL;
    return &cursos[idx];
}

int incrementarParticipantesCurso(int codigo) {
    Curso* c = buscarCursoPorCodigo(codigo);
    if (!c) {
        return 0;
    }
    if (c->participantes >= c->vagas) {
        return 0;
    }
    c->participantes++;
    return 1;
}

void decrementarParticipantesCurso(int codigo) {
    Curso* c = buscarCursoPorCodigo(codigo);
    if (c && c->participantes > 0) c->participantes--;
}

void inicializarCursos() {
    FILE *f = fopen("cursos.txt", "r");
    if (!f) return;
    numCursos = 0;

    while (numCursos < MAX_CURSOS &&
           fscanf(f, "%d;%99[^;];%d;%d;%d", &cursos[numCursos].codigo,
                  cursos[numCursos].nome, &cursos[numCursos].horas,
                  &cursos[numCursos].vagas, &cursos[numCursos].participantes) == 5) {
        numCursos++;
    }

    fclose(f);
}

void salvarCursos() {
    FILE *f = fopen("cursos.txt", "w");
    if (!f) {
        printf("Erro ao salvar cursos.\n");
        return;
    }

    for (int i = 0; i < numCursos; i++) {
        fprintf(f, "%d;%s;%d;%d;%d\n", cursos[i].codigo, cursos[i].nome,
                cursos[i].horas, cursos[i].vagas, cursos[i].participantes);
    }

    fclose(f);
}

void listarCursos() {
    if (numCursos == 0) {
        printf("Nenhum curso cadastrado.\n");
        return;
    }

    printf("\n%-5s %-10s %-30s %-6s %-6s %-13s\n", "Idx", "Código", "Nome", "Horas", "Vagas", "Participantes");

    for (int i = 0; i < numCursos; i++) {
        printf("%-5d %-10d %-30s %-6d %-6d %-13d\n", i, cursos[i].codigo, cursos[i].nome,
               cursos[i].horas, cursos[i].vagas, cursos[i].participantes);
    }
}

void inserirCurso() {
    if (numCursos >= MAX_CURSOS) {
        printf("Limite de cursos atingido!\n");
        return;
    }

    Curso novo;
    capturarInteiro("Código: ", &novo.codigo);
    if (indicePorCodigo(novo.codigo) != -1) {
        printf("Código já existe!\n");
        return;
    }

    capturarString("Nome: ", novo.nome, 100);

    capturarInteiro("Horas: ", &novo.horas);
    if (novo.horas <= 0) { printf("Horas inválidas.\n"); return; }

    capturarInteiro("Vagas: ", &novo.vagas);
    if (novo.vagas <= 0) { printf("Vagas inválidas.\n"); return; }

    novo.participantes = 0;

    cursos[numCursos++] = novo;
    salvarCursos();
    printf("Curso inserido com sucesso!\n");
}

void editarCurso() {
    listarCursos();
    if (numCursos == 0) return;

    int idx;
    capturarInteiro("Índice do curso a editar: ", &idx);
    if (idx < 0 || idx >= numCursos) {
        printf("Índice inválido.\n");
        return;
    }

    printf("Deixe em branco para manter o valor atual.\n");
    char novoNome[100];
    capturarString("Novo nome: ", novoNome, 100);
    if (strlen(novoNome) > 0) strcpy(cursos[idx].nome, novoNome);

    int novoHoras;
    capturarInteiro("Novas horas (-1 para manter): ", &novoHoras);
    if (novoHoras != -1) {
        if (novoHoras > 0)
            cursos[idx].horas = novoHoras;
        else
            printf("Horas devem ser positivas. Mantido o valor atual.\n");
    }

    int novasVagas;
    capturarInteiro("Novas vagas (-1 para manter): ", &novasVagas);
    if (novasVagas != -1) {
        if (novasVagas > 0) {
            if (novasVagas < cursos[idx].participantes) {
                printf("Novo número de vagas (%d) é menor que o número atual de participantes (%d).\n"
                      "Mantido o valor atual.\n", novasVagas, cursos[idx].participantes);
            } else {
                cursos[idx].vagas = novasVagas;
            }
        } else {
            printf("Vagas devem ser positivas. Mantido o valor atual.\n");
        }
    }

    salvarCursos();
    printf("Curso editado com sucesso!\n");
}

void excluirCurso() {
    listarCursos();
    if (numCursos == 0) return;

    int idx;
    capturarInteiro("Índice do curso a excluir: ", &idx);
    if (idx < 0 || idx >= numCursos) {
        printf("Índice inválido.\n");
        return;
    }

    int codigoRemovido = cursos[idx].codigo;

    // Remove turmas relacionadas (cascade)
    extern void removerTurmasPorCodigo(int codigo);
    removerTurmasPorCodigo(codigoRemovido);

    for (int i = idx; i < numCursos - 1; i++) {
        cursos[i] = cursos[i + 1];
    }

    numCursos--;
    salvarCursos();
    printf("Curso excluído com sucesso!\n");
}

void pesquisarCurso() {
    char termo[100];
    capturarString("Código ou parte do nome: ", termo, 100);
    printf("\n%-10s %-30s %-6s %-6s %-13s\n", "Código", "Nome", "Horas", "Vagas", "Participantes");
    int encontrou = 0;

    for (int i = 0; i < numCursos; i++) {
        char codStr[12];
        sprintf(codStr, "%d", cursos[i].codigo);
        if (strstr(codStr, termo) || strstr(cursos[i].nome, termo)) {
            printf("%-10d %-30s %-6d %-6d %-13d\n", cursos[i].codigo, cursos[i].nome,
                   cursos[i].horas, cursos[i].vagas, cursos[i].participantes);
            encontrou = 1;
        }
    }

    if (!encontrou) printf("Nenhum resultado.\n");
}

void menuCursos() {
    int opcao;
    do {
        exibirSubMenu("Cursos");
        capturarInteiro("", &opcao);
        switch (opcao) {
            case 1: inserirCurso(); break;
            case 2: editarCurso(); break;
            case 3: excluirCurso(); break;
            case 4: pesquisarCurso(); break;
            case 5: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 5);
}
