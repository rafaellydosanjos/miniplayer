#include "player.h"
#include "pilha.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao privada. As musicas pertencem a quem as criou. */
struct player {
    t_musica *atual;       /* referencia emprestada; NULL se nao ha musica */
    t_pilha *historico;    /* musicas ja tocadas (topo = a mais recente) */
    t_pilha *avanco;       /* musicas para as quais ainda se pode avancar */
};

/* Esvazia uma pilha sem liberar as musicas. Nunca ha NULL nas pilhas. */
static void esvaziar(t_pilha *pilha) {
    while (pilha_topo(pilha) != NULL) {
        pilha_desempilhar(pilha);
    }
}

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(struct player));
    if (p == NULL) return NULL;

    p->atual = NULL;

    p->historico = pilha_criar();
    if (p->historico == NULL) {
        free(p);
        return NULL;
    }

    p->avanco = pilha_criar();
    if (p->avanco == NULL) {             /* falha parcial: libera o que ja existe */
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }

    return p;
}

int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) return 0;

    if (p->atual == m) return 1;         /* mesma referencia: nada muda, avanco preservado */

    if (p->atual != NULL) {              /* a primeira reproducao nao empilha NULL */
        if (!pilha_empilhar(p->historico, p->atual)) {
            return 0;                    /* falhou antes de alterar qualquer coisa */
        }
    }

    p->atual = m;
    esvaziar(p->avanco);                 /* ramificacao: o avanco antigo some, O(k) */
    return 1;
}

int player_anterior(t_player *p) {
    if (p == NULL || p->atual == NULL) return 0;

    t_musica *anterior = pilha_topo(p->historico);   /* consulta antes de remover */
    if (anterior == NULL) return 0;                  /* historico vazio */

    if (!pilha_empilhar(p->avanco, p->atual)) {      /* se falhar, nada foi alterado */
        return 0;
    }

    pilha_desempilhar(p->historico);     /* so remove depois da insercao ter dado certo */
    p->atual = anterior;
    return 1;
}

int player_avancar(t_player *p) {
    if (p == NULL || p->atual == NULL) return 0;

    t_musica *proxima = pilha_topo(p->avanco);       /* operacao simetrica */
    if (proxima == NULL) return 0;                   /* nao ha para onde avancar */

    if (!pilha_empilhar(p->historico, p->atual)) {
        return 0;
    }

    pilha_desempilhar(p->avanco);
    p->atual = proxima;
    return 1;
}

t_musica *player_atual(const t_player *p) {
    if (p == NULL) return NULL;
    return p->atual;
}

void player_destruir(t_player *p) {
    if (p == NULL) return;
    pilha_destruir(p->historico, NULL);  /* callback NULL: nunca libera as musicas */
    pilha_destruir(p->avanco, NULL);
    free(p);
}