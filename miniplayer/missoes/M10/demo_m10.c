#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"

#define ARQ "build/biblioteca.txt"

static void mostrar(void *carga) {
    const t_musica *m = carga;
    printf("  %d - %s (%s), %d s\n", m->id, m->titulo, m->artista, m->duracao);
}

/* Cria a musica e a insere no fim; se a insercao falhar, destroi a musica. */
static int adicionar(t_lse *b, int id, const char *titulo, const char *artista, int duracao) {
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL) return 0;
    if (!lse_inserir_fim(b, m)) {
        musica_destruir(m);
        return 0;
    }
    return 1;
}

/* Carrega a nova biblioteca ANTES de substituir a antiga. */
static int recarregar(t_lse **biblioteca, t_player **player, const char *caminho) {
    t_lse *nova = biblioteca_carregar(caminho);
    if (nova == NULL) return 0;              /* falhou: preserva biblioteca e player antigos */

    t_player *novo = player_criar();         /* prepara antes de descartar o antigo */
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        return 0;
    }

    player_destruir(*player);                /* player antes de liberar as musicas */
    lse_destruir(*biblioteca, musica_destruir);
    *biblioteca = nova;
    *player = novo;
    return 1;
}

/* Primeira execucao: monta a biblioteca e salva ao sair. */
static int sessao_salvar(void) {
    int ok = 0;
    t_lse *biblioteca = lse_criar();
    t_player *player = player_criar();

    if (biblioteca != NULL && player != NULL &&
        adicionar(biblioteca, 1, "Aquarela", "Toquinho", 240) &&
        adicionar(biblioteca, 2, "Asa Branca", "Luiz Gonzaga", 180) &&
        adicionar(biblioteca, 3, "Garota de Ipanema", "Tom Jobim", 200)) {

        player_reproduzir(player, lse_primeiro(biblioteca));
        printf("Biblioteca criada (%d musicas):\n", lse_tamanho(biblioteca));
        lse_percorrer(biblioteca, mostrar);

        ok = biblioteca_salvar(biblioteca, ARQ);
        if (ok) printf("Biblioteca salva em %s\n", ARQ);
        else printf("ERRO ao salvar em %s\n", ARQ);
    }

    player_destruir(player);                 /* player antes da biblioteca */
    lse_destruir(biblioteca, musica_destruir);
    return ok;
}

/* Segunda execucao: reconstroi a biblioteca a partir do arquivo. */
static int sessao_carregar(void) {
    int ok = 0;
    t_lse *biblioteca = lse_criar();
    t_player *player = player_criar();

    if (biblioteca != NULL && player != NULL) {
        ok = recarregar(&biblioteca, &player, ARQ);
        if (ok) {
            printf("Biblioteca carregada (%d musicas):\n", lse_tamanho(biblioteca));
            lse_percorrer(biblioteca, mostrar);

            player_reproduzir(player, lse_primeiro(biblioteca));
            const t_musica *atual = player_atual(player);
            if (atual != NULL) printf("Tocando agora: %s\n", atual->titulo);
        } else {
            printf("ERRO ao carregar %s (biblioteca e player antigos preservados)\n", ARQ);
        }
    }

    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    return ok;
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "salvar") == 0) return sessao_salvar() ? 0 : 1;
    if (argc == 2 && strcmp(argv[1], "carregar") == 0) return sessao_carregar() ? 0 : 1;
    printf("Uso: demo_m10 salvar   ou   demo_m10 carregar\n");
    return 1;
}