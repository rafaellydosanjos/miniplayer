
#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

struct pilha {
    t_lse *lista;
};

/* Criar uma pilha */
t_pilha *pilha_criar(void) {
    // Aloca a estrutura da pilha.
    t_pilha *p = malloc(sizeof(t_pilha));

    if (p == NULL) {
        return NULL;
    }
     // Cria a lista interna.
    p->lista = lse_criar();
     // Trata uma possível falha parcial.
    if (p->lista == NULL) {
        free(p);
        return NULL;
    }

    return p;
}

/* Empilhar um elemento */
int pilha_empilhar(t_pilha *p, void *c) {

    if (p == NULL) {
        return 0;
    }
 // Insere no início da lista.
    return lse_inserir_inicio(p->lista, c);
}

/* Desempilhar um elemento */
void *pilha_desempilhar(t_pilha *p) {

    if (p == NULL) {
        return NULL;
    }
// Remove o primeiro nó e devolve a carga.
    return lse_remover_inicio(p->lista);
}

/* Consultar o topo da pilha */
void *pilha_topo(const t_pilha *p) {

    if (p == NULL) {
        return NULL;
    }
// Consulta o primeiro elemento sem remover.
    return lse_primeiro(p->lista);
}

/* Destruir a pilha */
void pilha_destruir(t_pilha *p, void (*d)(void *)) {

    if (p == NULL) {
        return;
    }

    lse_destruir(p->lista, d);
    // Destrói a estrutura da pilha.
    free(p);
}
