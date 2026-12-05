#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "musica.h"
#include "lse.h"
#include "player.h"

static void exibir_estado(const char *acao, t_player *p) {
    t_musica *atual = player_atual(p);
    t_musica *proxima = player_proxima(p);

    printf("\nAcao: %s\n", acao);
    printf("Musica atual: %s\n",
           atual != NULL ? atual->titulo : "Nenhuma");
    printf("Proxima da fila: %s\n",
           proxima != NULL ? proxima->titulo : "Fila vazia");
}

int main(void) {
    t_lse *biblioteca = lse_criar();
    assert(biblioteca != NULL);

    t_musica *a = musica_criar(1, "Musica A", "Artista A", 180);
    t_musica *b = musica_criar(2, "Musica B", "Artista B", 200);
    t_musica *c = musica_criar(3, "Musica C", "Artista C", 220);

    assert(a != NULL && b != NULL && c != NULL);

    assert(lse_inserir_fim(biblioteca, a) == 1);
    assert(lse_inserir_fim(biblioteca, b) == 1);
    assert(lse_inserir_fim(biblioteca, c) == 1);

    t_player *p = player_criar();
    assert(p != NULL);

    printf("=== DEMONSTRACAO M09 ===\n");

    assert(player_reproduzir(p, a) == 1);
    exibir_estado("Reproduzir A", p);

    assert(player_enfileirar(p, b) == 1);
    assert(player_enfileirar(p, c) == 1);
    exibir_estado("Enfileirar B e C", p);

    assert(player_proximo(p) == 1);
    exibir_estado("Proximo", p);

    assert(player_anterior(p) == 1);
    exibir_estado("Anterior", p);

    assert(player_proximo(p) == 1);
    exibir_estado("Proximo", p);

    assert(player_avancar(p) == 0);
    exibir_estado("Avancar - falha esperada", p);

    player_destruir(p);

    assert(lse_tamanho(biblioteca) == 3);
    printf("\nMusicas preservadas na biblioteca: %d\n",
           lse_tamanho(biblioteca));

    lse_destruir(biblioteca, musica_destruir);

    printf("\nM09: demonstracao concluida com sucesso.\n");

    return 0;
}