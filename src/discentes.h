// -----------------------------------------------------------------------------
// discentes.h
// -----------------------------------------------------------------------------

#ifndef DISCENTES_H
#define DISCENTES_H

#define MAX_DISCENTES 100

typedef struct {
    char cpf[15];
    char nome[100];
    int idade;
} Discente;

void inicializarDiscentes();
void salvarDiscentes();
void menuDiscentes();
Discente* buscarDiscentePorCpf(const char* cpf);

extern Discente discentes[MAX_DISCENTES];
extern int numDiscentes;

#endif
