// -----------------------------------------------------------------------------
// discentes.c
// -----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "discentes.h"
#include "utils.h"

Discente discentes[MAX_DISCENTES];
int numDiscentes = 0;

static int indicePorCpf(const char* cpf) {
    for (int i = 0; i < numDiscentes; i++) {
        if (strcmp(discentes[i].cpf, cpf) == 0)
            return i;
    }

    return -1;
}

Discente* buscarDiscentePorCpf(const char* cpf) {
    int idx = indicePorCpf(cpf);
    if (idx == -1) return NULL;
    return &discentes[idx];
}

void inicializarDiscentes() {
    FILE *f = fopen("discentes.txt", "r");
    if (!f) return;
    numDiscentes = 0;

    while (numDiscentes < MAX_DISCENTES &&
           fscanf(f, "%14[^;];%99[^;];%d", discentes[numDiscentes].cpf,
                  discentes[numDiscentes].nome, &discentes[numDiscentes].idade) == 3) {
        numDiscentes++;
    }

    fclose(f);
}

void salvarDiscentes() {
    FILE *f = fopen("discentes.txt", "w");
    if (!f) {
        printf("Erro ao salvar discentes.\n");
        return;
    }

    for (int i = 0; i < numDiscentes; i++) {
        fprintf(f, "%s;%s;%d\n", discentes[i].cpf, discentes[i].nome, discentes[i].idade);
    }

    fclose(f);
}

void listarDiscentes() {
    if (numDiscentes == 0) {
        printf("Nenhum discente cadastrado.\n");
        return;
    }

    printf("\n%-5s %-15s %-30s %-5s\n", "Idx", "CPF", "Nome", "Idade");

    for (int i = 0; i < numDiscentes; i++) {
        printf("%-5d %-15s %-30s %-5d\n", i, discentes[i].cpf, discentes[i].nome, discentes[i].idade);
    }
}

void inserirDiscente() {
    if (numDiscentes >= MAX_DISCENTES) {
        printf("Limite de discentes atingido!\n");
        return;
    }

    Discente novo;
    capturarString("CPF: ", novo.cpf, 15);
    if (indicePorCpf(novo.cpf) != -1) {
        printf("CPF já cadastrado!\n");
        return;
    }

    capturarString("Nome: ", novo.nome, 100);

    capturarInteiro("Idade: ", &novo.idade);
    if (novo.idade <= 0) {
        printf("Idade inválida.\n");
        return;
    }

    discentes[numDiscentes++] = novo;
    salvarDiscentes();
    printf("Discente inserido com sucesso!\n");
}

void editarDiscente() {
    listarDiscentes();
    if (numDiscentes == 0) return;

    int idx;
    capturarInteiro("Índice do discente a editar: ", &idx);
    if (idx < 0 || idx >= numDiscentes) {
        printf("Índice inválido.\n");
        return;
    }

    printf("Deixe em branco para manter o valor atual.\n");
    char novoNome[100];
    capturarString("Novo nome: ", novoNome, 100);
    if (strlen(novoNome) > 0) {
        strcpy(discentes[idx].nome, novoNome);
    }

    int novaIdade;
    capturarInteiro("Nova idade (-1 para manter): ", &novaIdade);
    if (novaIdade != -1) {
        if (novaIdade > 0)
            discentes[idx].idade = novaIdade;
        else
            printf("Idade mantida (inválida).\n");
    }

    salvarDiscentes();
    printf("Discente editado com sucesso!\n");
}

void excluirDiscente() {
    listarDiscentes();
    if (numDiscentes == 0) return;

    int idx;
    capturarInteiro("Índice do discente a excluir: ", &idx);
    if (idx < 0 || idx >= numDiscentes) {
        printf("Índice inválido.\n");
        return;
    }

    char cpfRemovido[15];
    strcpy(cpfRemovido, discentes[idx].cpf);

    // Remove turmas relacionadas (cascade)
    extern void removerTurmasPorCpf(const char* cpf);
    removerTurmasPorCpf(cpfRemovido);

    for (int i = idx; i < numDiscentes - 1; i++) {
        discentes[i] = discentes[i + 1];
    }

    numDiscentes--;
    salvarDiscentes();
    printf("Discente excluído com sucesso!\n");
}

void pesquisarDiscente() {
    char termo[100];
    capturarString("CPF ou parte do nome: ", termo, 100);
    printf("\n%-15s %-30s %-5s\n", "CPF", "Nome", "Idade");
    int encontrou = 0;

    for (int i = 0; i < numDiscentes; i++) {
        if (strstr(discentes[i].cpf, termo) || strstr(discentes[i].nome, termo)) {
            printf("%-15s %-30s %-5d\n", discentes[i].cpf, discentes[i].nome, discentes[i].idade);
            encontrou = 1;
        }
    }

    if (!encontrou) printf("Nenhum resultado.\n");
}

void menuDiscentes() {
    int opcao;
    do {
        exibirSubMenu("Discentes");
        capturarInteiro("", &opcao);
        switch (opcao) {
            case 1: inserirDiscente(); break;
            case 2: editarDiscente(); break;
            case 3: excluirDiscente(); break;
            case 4: pesquisarDiscente(); break;
            case 5: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 5);
}
