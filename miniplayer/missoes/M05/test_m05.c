/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}

static void teste_vazia_inicio_meio_fim(void) {
    t_lse *l = lse_criar();
    assert(l);

    int a = 20;
    int b = 10;
    int c = 40;
    int d = 30;

    /* Insercao em lista vazia */
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &a);

    /* Insercao no inicio */
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == &b);

    /* Insercao no fim */
    assert(lse_inserir_ordenado(l, &c, comparar_int) == 1);
    assert(lse_tamanho(l) == 3);

    /* Insercao no meio */
    assert(lse_inserir_ordenado(l, &d, comparar_int) == 1);
    assert(lse_tamanho(l) == 4);

    /* Verificacao da ordem */
    assert(lse_remover_inicio(l) == &b);
    assert(lse_remover_inicio(l) == &a);
    assert(lse_remover_inicio(l) == &d);
    assert(lse_remover_inicio(l) == &c);

    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    lse_destruir(l, NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a = {10, "primeira"};
    musica_t b = {10, "segunda"};
    musica_t c = {5, "menor"};
    musica_t d = {10, "terceira"};

    t_lse *l = lse_criar();
    assert(l);

    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);

    assert(lse_tamanho(l) == 4);
    assert(lse_primeiro(l) == &c);

    /* Verificacao da ordem e estabilidade */
    assert(lse_remover_inicio(l) == &c);
    assert(lse_remover_inicio(l) == &a);
    assert(lse_remover_inicio(l) == &b);
    assert(lse_remover_inicio(l) == &d);

    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    lse_destruir(l, NULL);
}
static void teste_invalido_e_reinsercao(void) {
    t_lse *l = lse_criar();
    assert(l);

    int a = 10;
    int b = 20;

    /* Teste com lista invalida */
    assert(lse_inserir_ordenado(NULL, &a, comparar_int) == 0);

    /* Teste com comparador invalido */
    assert(lse_inserir_ordenado(l, &a, NULL) == 0);
    assert(lse_tamanho(l) == 0);

    /* Insercao valida */
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_tamanho(l) == 1);

    /* Comparador invalido em lista nao vazia */
    assert(lse_inserir_ordenado(l, &b, NULL) == 0);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &a);

    /* Remocao do elemento */
    assert(lse_remover_inicio(l) == &a);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    /* Reinsercao apos esvaziamento */
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &b);

    lse_destruir(l, NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
