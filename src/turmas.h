// -----------------------------------------------------------------------------
// turmas.h
// -----------------------------------------------------------------------------

#ifndef TURMAS_H
#define TURMAS_H

#define MAX_TURMAS 200

typedef struct {
    int numero;
    char cpf[15];
    int codigo;
    int ano;
    float nota;
    int horas_participacao;
} Turma;

void inicializarTurmas();
void salvarTurmas();
void menuTurmas();
void removerTurmasPorCpf(const char* cpf);
void removerTurmasPorCodigo(int codigo);

extern Turma turmas[MAX_TURMAS];
extern int numTurmas;

#endif
