// -----------------------------------------------------------------------------
// cursos.h
// -----------------------------------------------------------------------------

#ifndef CURSOS_H
#define CURSOS_H

#define MAX_CURSOS 50

typedef struct {
    int codigo;
    char nome[100];
    int horas;
    int vagas;
    int participantes;
} Curso;

void inicializarCursos();
void salvarCursos();
void menuCursos();
Curso* buscarCursoPorCodigo(int codigo);
void incrementarParticipantesCurso(int codigo);
void decrementarParticipantesCurso(int codigo);

extern Curso cursos[MAX_CURSOS];
extern int numCursos;

#endif
