// -----------------------------------------------------------------------------
// utils.h
// -----------------------------------------------------------------------------

#ifndef UTILS_H
#define UTILS_H

void limparBuffer();
void capturarInteiro(const char *message, int *var);
void capturarFlutuante(const char *message, float *var);
void capturarString(const char *message, char *var, int size);
void exibirMenuPrincipal();
void exibirSubMenu(const char *entidade);
void exibirMenuRelatorios();

#endif
