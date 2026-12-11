#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao interna: NAO mover para lse.h. */
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

/* Invariantes:
   - vazia: inicio == NULL, fim == NULL, tamanho == 0
   - nao vazia: inicio e fim nao nulos, fim->prox == NULL, nos == tamanho
   - um no: inicio == fim */
struct lse {
    t_elem *inicio;
    t_elem *fim;      /* M08: ultimo no */
    int tamanho;
};

/* ---------- M02 ---------- */

t_lse *lse_criar(void) {

    // Aloca memória para a estrutura de controle.
    t_lse *l = malloc(sizeof(t_lse));

    // Verifica se foi possível alocar memória.
    if (l == NULL) {
        return NULL;
    }

    // Inicializa o ponteiro de início, indica que 
    //nao existe primeiro nó
    l->inicio = NULL;
    l->fim = NULL;

    // Inicializa a quantidade de elementos.
    l->tamanho = 0;

    // Retorna o endereço da lista.
    return l;
}
/*t_lse controla a lista
t_elem representa cada nó

*/



/* ---------- M03 ---------- */

int lse_tamanho(const t_lse *l) {
    if (l == NULL) return 0;   /* contrato: lista NULL tem tamanho 0 */
    return l->tamanho;
}

void *lse_primeiro(const t_lse *l) {
    if (l == NULL || l->inicio == NULL) return NULL;
    return l->inicio->carga;
}

int lse_inserir_inicio(t_lse *l, void *c) {
    if (l == NULL) return 0;
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) return 0;
    novo->carga = c;           /* carga NULL e permitida na M03 */
    novo->prox = l->inicio;
    if (l->inicio == NULL) {   /* M08: lista vazia, o novo no tambem e o ultimo */
        l->fim = novo;
    }
    l->inicio = novo;
    l->tamanho++;
    return 1;
}

void lse_percorrer(const t_lse *l, t_lse_visitar visitar) {
    if (l == NULL || visitar == NULL) return;
    for (t_elem *p = l->inicio; p != NULL; p = p->prox) {
        visitar(p->carga);
    }
}

void lse_destruir(t_lse *l, void (*destruir)(void *)) {
    if (l == NULL) return;
    t_elem *p = l->inicio;
    while (p != NULL) {
        t_elem *prox = p->prox;    /* guarda antes de liberar */
        if (destruir != NULL) destruir(p->carga);
        free(p);
        p = prox;
    }
    free(l);
}

/* ---------- M04 ---------- */

/* M08: agora O(1), sem percorrer a lista */
int lse_inserir_fim(t_lse *l, void *c) {
    if (l == NULL) return 0;
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) return 0;
    novo->carga = c;
    novo->prox = NULL;
    if (l->inicio == NULL) {   /* lista vazia: inicio == fim == novo */
        l->inicio = novo;
        l->fim = novo;
    } else {
        l->fim->prox = novo;   /* liga direto ao ultimo */
        l->fim = novo;
    }
    l->tamanho++;
    return 1;
}

void *lse_remover_inicio(t_lse *l) {
    if (l == NULL || l->inicio == NULL) return NULL;
    t_elem *alvo = l->inicio;
    void *carga = alvo->carga;
    l->inicio = alvo->prox;
    if (l->inicio == NULL) {   /* M08: removeu o unico no, lista vazia */
        l->fim = NULL;
    }
    free(alvo);                /* libera so o no, nunca a carga */
    l->tamanho--;
    return carga;
}

void *lse_buscar(const t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) return NULL;
    for (t_elem *p = l->inicio; p != NULL; p = p->prox) {
        if (cmp(p->carga, ch) == 0) return p->carga;   /* primeira ocorrencia */
    }
    return NULL;
}

void *lse_remover(t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) return NULL;
    t_elem *anterior = NULL;
    t_elem *atual = l->inicio;
    while (atual != NULL) {
        if (cmp(atual->carga, ch) == 0) {
            void *carga = atual->carga;
            if (anterior == NULL) l->inicio = atual->prox;
            else anterior->prox = atual->prox;
            if (atual == l->fim) {     /* M08: removeu o ultimo (ou o unico) */
                l->fim = anterior;     /* anterior e NULL se era o unico */
            }
            free(atual);       /* so o no */
            l->tamanho--;
            return carga;      /* so a primeira ocorrencia */
        }
        anterior = atual;
        atual = atual->prox;
    }
    return NULL;
}

/* ---------- M05: Insercao ordenada ---------- */

int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp) {
  // Valida a lista e o comparador.
    if (l == NULL || cmp == NULL) {
        return 0;
    }
   // Aloca um novo nó.
    t_elem *novo = malloc(sizeof(t_elem));

    if (novo == NULL) {
        return 0;
    }

    novo->carga = c;

    t_elem *anterior = NULL;
    t_elem *atual = l->inicio;

    while (atual != NULL && cmp(atual->carga, c) <= 0) {
        anterior = atual;
        atual = atual->prox;
    }

    novo->prox = atual;

    if (anterior == NULL) {
        l->inicio = novo;
    } else {
        anterior->prox = novo;
    }

    if (atual == NULL) {       /* M08: entrou no final (inclusive em empates) */
        l->fim = novo;
    }

    l->tamanho++;

    return 1;
}