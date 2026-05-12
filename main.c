// -----------------------------------------------------------------------------
// main.c
// -----------------------------------------------------------------------------

#include <stdio.h>
#include "src/utils.h"
#include "src/discentes.h"
#include "src/cursos.h"
#include "src/turmas.h"
#include "src/relatorios.h"

int main() {
    inicializarDiscentes();
    inicializarCursos();
    inicializarTurmas();

    int opcao;
    do {
        exibirMenuPrincipal();
        capturarInteiro("", &opcao);
        switch (opcao) {
            case 1: menuDiscentes(); break;
            case 2: menuCursos(); break;
            case 3: menuTurmas(); break;
            case 4: menuRelatorios(); break;
            case 5: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 5);

    salvarDiscentes();
    salvarCursos();
    salvarTurmas();
    printf("Sistema encerrado. Dados salvos.\n");
    return 0;
}
