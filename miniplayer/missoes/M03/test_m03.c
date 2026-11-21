/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"

typedef struct { int id; char titulo[32]; } t_musica;

static const void *esperados[8];
static int visitas;
static int destruidas;

/* Callback de percurso: confere se a carga visitada e a esperada nessa posicao. */
static void verificar_ordem(void *carga) {
    assert(visitas < 8);
    assert(carga == esperados[visitas]);
    visitas++;
}

/* Callback destrutor: libera a carga alocada no heap e conta as chamadas. */
static void destruir_int(void *carga) {
    free(carga);
    destruidas++;
}

/* Confere tamanho, primeiro e percurso de uma vez. */
static void conferir(t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    visitas = 0;
    lse_percorrer(l, verificar_ordem);
    assert(visitas == n);
    if (n > 0) assert(lse_primeiro(l) == esperados[0]);
    else assert(lse_primeiro(l) == NULL);
}

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    conferir(l, 0);                    /* tamanho 0, primeiro NULL, sem visitas */
    lse_percorrer(l, NULL);            /* callback NULL: nao faz nada */
    lse_percorrer(NULL, verificar_ordem); /* lista NULL: nao faz nada */
    assert(lse_tamanho(NULL) == 0);
    lse_destruir(l, NULL);
}

static void teste_encadeamento_e_percurso(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar();
    assert(l != NULL);

    assert(lse_inserir_inicio(l, &a) == 1);
    esperados[0] = &a;
    conferir(l, 1);

    assert(lse_inserir_inicio(l, &b) == 1);
    esperados[0] = &b; esperados[1] = &a;
    conferir(l, 2);

    assert(lse_inserir_inicio(l, &c) == 1);
    esperados[0] = &c; esperados[1] = &b; esperados[2] = &a;
    conferir(l, 3);                    /* ordem inversa a insercao (LIFO) */

    lse_destruir(l, NULL);             /* cargas automaticas: nao liberar */
}

static void teste_carga_generica(void) {
    /* Mesmo codigo da lista, outro tipo de carga. */
    t_musica m1 = {11, "A"}, m2 = {22, "B"};
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_inserir_inicio(l, &m1) == 1);
    assert(lse_inserir_inicio(l, &m2) == 1);
    esperados[0] = &m2; esperados[1] = &m1;
    conferir(l, 2);

    /* Decisao da dupla: carga NULL e permitida. */
    assert(lse_inserir_inicio(l, NULL) == 1);
    esperados[0] = NULL; esperados[1] = &m2; esperados[2] = &m1;
    visitas = 0;
    lse_percorrer(l, verificar_ordem);
    assert(visitas == 3);
    assert(lse_tamanho(l) == 3);
    lse_destruir(l, NULL);
}

static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    for (int i = 0; i < 4; i++) {
        int *p = malloc(sizeof(int));
        assert(p != NULL);
        *p = i;
        assert(lse_inserir_inicio(l, p) == 1);
    }
    destruidas = 0;
    lse_destruir(l, destruir_int);
    assert(destruidas == 4);           /* uma chamada por carga */
}

int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    puts("M03: todos os testes passaram.");
    return 0;
}