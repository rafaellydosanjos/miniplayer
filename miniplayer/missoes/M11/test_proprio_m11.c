
#include <stdio.h>
#include <assert.h>
#include <stddef.h>

#include "player.h"

int main(void) {
    t_player *p = player_criar();

    assert(p != NULL);

    /* Verifica se o player inicia vazio. */
    assert(player_atual(p) == NULL);

    /* Verifica a consulta de uma fila vazia. */
    assert(player_proxima(p) == NULL);

    /* Tenta reproduzir com a fila vazia. */
    assert(player_proximo(p) == 0);

    /* Tenta voltar sem historico. */
    assert(player_anterior(p) == 0);

    /* Tenta avancar sem historico. */
    assert(player_avancar(p) == 0);

    /* Tenta reproduzir e enfileirar uma musica nula. */
    assert(player_reproduzir(p, NULL) == 0);
    assert(player_enfileirar(p, NULL) == 0);

    /* Confirma que o estado permanece vazio. */
    assert(player_atual(p) == NULL);
    assert(player_proxima(p) == NULL);

    /* Libera a memoria do player. */
    player_destruir(p);

    printf("M11: teste proprio de caso limite aprovado.\n");

    return 0;
}
