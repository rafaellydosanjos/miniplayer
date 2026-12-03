#include "fila.h"
#include "lse.h"
#include <stdlib.h>

/* Representacao privada: a fila e uma LSE, por composicao. */
struct fila {
    t_lse *lista;
};

t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof(struct fila));
    if (f == NULL) return NULL;
    f->lista = lse_criar();
    if (f->lista == NULL) {      /* falha parcial: libera o que ja foi alocado */
        free(f);
        return NULL;
    }
    return f;
}

int fila_enfileirar(t_fila *fila, void *carga) {
    if (fila == NULL) return 0;
    return lse_inserir_fim(fila->lista, carga);
}

void *fila_desenfileirar(t_fila *fila) {
    if (fila == NULL) return NULL;
    return lse_remover_inicio(fila->lista);   /* devolve a carga, nao libera */
}

void *fila_frente(const t_fila *fila) {
    if (fila == NULL) return NULL;
    return lse_primeiro(fila->lista);         /* nao remove */
}

void fila_destruir(t_fila *fila, void (*destruir_carga)(void *)) {
    if (fila == NULL) return;
    lse_destruir(fila->lista, destruir_carga);
    free(fila);
}