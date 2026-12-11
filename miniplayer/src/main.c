
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#include "miniplayer.h"
#include "musica.h"
#include "lse.h"
#include "player.h"
#include "persistencia.h"

/* Le uma linha e trata entradas maiores que o limite. */
static int ler_texto(const char *mensagem, char *texto, int tamanho) {
    int c;

    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL) {
        return 0;
    }

    if (strchr(texto, '\n') == NULL) {
        c = getchar();

        if (c != '\n' && c != EOF) {
            while (c != '\n' && c != EOF) {
                c = getchar();
            }

            printf("Entrada muito longa.\n");
            return 0;
        }
    }

    texto[strcspn(texto, "\r\n")] = '\0';

    return 1;
}

/* Le um numero inteiro e valida a entrada. */
static int ler_inteiro(const char *mensagem, int *valor) {
    char texto[100];
    char *fim;
    long numero;

    if (!ler_texto(mensagem, texto, sizeof(texto))) {
        return 0;
    }

    errno = 0;
    numero = strtol(texto, &fim, 10);
    if (fim == texto) {
    printf("Numero invalido.\n");
    return 0;
}

    while (*fim == ' ' || *fim == '\t') {
        fim++;
    }

    if (fim == texto || *fim != '\0' ||
        errno == ERANGE || numero < INT_MIN ||
        numero > INT_MAX) {
        printf("Numero invalido.\n");
        return 0;
    }

    *valor = (int)numero;
    return 1;
}

/* Exibe os dados de uma musica. */
static void exibir_musica(void *carga) {
    t_musica *m = carga;

    if (m == NULL) {
        printf("Nenhuma musica disponivel.\n");
        return;
    }

    printf("ID: %d | Titulo: %s | Artista: %s | Duracao: %d s\n",
           m->id, m->titulo, m->artista, m->duracao);
}

/* Compara uma musica com um identificador. */
static int comparar_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    const int *id = chave;

    if (m->id < *id) {
        return -1;
    }

    if (m->id > *id) {
        return 1;
    }

    return 0;
}

/* Busca a primeira musica com o ID informado. */
static t_musica *buscar_musica(t_lse *biblioteca) {
    int id;
    t_musica *m;

    if (!ler_inteiro("Informe o ID: ", &id)) {
        return NULL;
    }

    m = lse_buscar(biblioteca, &id, comparar_id);

    if (m == NULL) {
        printf("Musica nao encontrada.\n");
    }

    return m;
}

/* Cadastra uma musica na biblioteca. */
static void cadastrar_musica(t_lse *biblioteca) {
    int id;
    int duracao;
    char titulo[80];
    char artista[80];
    t_musica *m;

    if (!ler_inteiro("ID: ", &id) || id <= 0) {
        printf("ID invalido.\n");
        return;
    }

    if (!ler_texto("Titulo: ", titulo, sizeof(titulo)) ||
        titulo[0] == '\0') {
        printf("Titulo invalido.\n");
        return;
    }

    if (!ler_texto("Artista: ", artista, sizeof(artista)) ||
        artista[0] == '\0') {
        printf("Artista invalido.\n");
        return;
    }

    if (!ler_inteiro("Duracao em segundos: ", &duracao) ||
        duracao <= 0) {
        printf("Duracao invalida.\n");
        return;
    }

    m = musica_criar(id, titulo, artista, duracao);

    if (m == NULL) {
        printf("Erro ao criar musica.\n");
        return;
    }

    if (!lse_inserir_fim(biblioteca, m)) {
        musica_destruir(m);
        printf("Erro ao cadastrar musica.\n");
        return;
    }

    printf("Musica cadastrada com sucesso.\n");
}

/* Salva a biblioteca utilizando a persistencia da M10. */
static void salvar_biblioteca(t_lse *biblioteca) {
    char caminho[256];

    if (!ler_texto("Nome do arquivo: ", caminho, sizeof(caminho)) ||
        caminho[0] == '\0') {
        printf("Caminho invalido.\n");
        return;
    }

    if (biblioteca_salvar(biblioteca, caminho)) {
        printf("Biblioteca salva com sucesso.\n");
    } else {
        printf("Erro ao salvar biblioteca.\n");
    }
}

/* Carrega uma nova biblioteca sem comprometer a sessao atual. */
static void carregar_biblioteca(t_lse **biblioteca, t_player **player) {
    char caminho[256];
    t_lse *nova_biblioteca;
    t_player *novo_player;

    if (!ler_texto("Nome do arquivo: ", caminho, sizeof(caminho)) ||
        caminho[0] == '\0') {
        printf("Caminho invalido.\n");
        return;
    }

    nova_biblioteca = biblioteca_carregar(caminho);

    if (nova_biblioteca == NULL) {
        printf("Erro ao carregar. Sessao atual preservada.\n");
        return;
    }

    novo_player = player_criar();

    if (novo_player == NULL) {
        lse_destruir(nova_biblioteca, musica_destruir);
        printf("Erro ao criar player. Sessao atual preservada.\n");
        return;
    }

    player_destruir(*player);
    lse_destruir(*biblioteca, musica_destruir);

    *biblioteca = nova_biblioteca;
    *player = novo_player;

    printf("Biblioteca carregada com sucesso.\n");
    printf("Player reiniciado.\n");
}

/* Exibe as opcoes disponiveis. */
static void exibir_menu(void) {
    printf("\n========== MINIPLAYER ==========\n");
    printf("1. Cadastrar musica\n");
    printf("2. Listar musicas\n");
    printf("3. Buscar musica por ID\n");
    printf("4. Reproduzir musica\n");
    printf("5. Consultar musica atual\n");
    printf("6. Adicionar musica a fila\n");
    printf("7. Consultar proxima da fila\n");
    printf("8. Reproduzir proxima da fila\n");
    printf("9. Voltar a musica anterior\n");
    printf("10. Avancar no historico\n");
    printf("11. Salvar biblioteca\n");
    printf("12. Carregar biblioteca\n");
    printf("0. Sair\n");
    printf("================================\n");
}

int main(void) {
    t_lse *biblioteca;
    t_player *player;
    t_musica *m;
    int opcao = -1;

    miniplayer_exibir_apresentacao();

    biblioteca = lse_criar();

    if (biblioteca == NULL) {
        printf("Erro ao criar biblioteca.\n");
        return 1;
    }

    player = player_criar();

    if (player == NULL) {
        lse_destruir(biblioteca, musica_destruir);
        printf("Erro ao criar player.\n");
        return 1;
    }

    while (opcao != 0) {
        exibir_menu();

        if (!ler_inteiro("Escolha uma opcao: ", &opcao)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }

            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                cadastrar_musica(biblioteca);
                break;

            case 2:
                if (lse_tamanho(biblioteca) == 0) {
                    printf("Biblioteca vazia.\n");
                } else {
                    lse_percorrer(biblioteca, exibir_musica);
                    printf("Total: %d musica(s).\n",
                           lse_tamanho(biblioteca));
                }
                break;

            case 3:
                m = buscar_musica(biblioteca);

                if (m != NULL) {
                    exibir_musica(m);
                }
                break;

            case 4:
                m = buscar_musica(biblioteca);

                if (m != NULL) {
                    if (player_reproduzir(player, m)) {
                        printf("Reproduzindo:\n");
                        exibir_musica(player_atual(player));
                    } else {
                        printf("Erro na reproducao.\n");
                    }
                }
                break;

            case 5:
                printf("Musica atual:\n");
                exibir_musica(player_atual(player));
                break;

            case 6:
                m = buscar_musica(biblioteca);

                if (m != NULL) {
                    if (player_enfileirar(player, m)) {
                        printf("Musica adicionada a fila.\n");
                    } else {
                        printf("Erro ao enfileirar musica.\n");
                    }
                }
                break;

            case 7:
                m = player_proxima(player);

                if (m == NULL) {
                    printf("Fila vazia.\n");
                } else {
                    printf("Proxima da fila:\n");
                    exibir_musica(m);
                }
                break;

            case 8:
                if (player_proximo(player)) {
                    printf("Reproduzindo:\n");
                    exibir_musica(player_atual(player));
                } else {
                    printf("Fila vazia ou erro na reproducao.\n");
                }
                break;

            case 9:
                if (player_anterior(player)) {
                    printf("Musica anterior:\n");
                    exibir_musica(player_atual(player));
                } else {
                    printf("Nao foi possivel voltar.\n");
                }
                break;

            case 10:
                if (player_avancar(player)) {
                    printf("Musica seguinte do historico:\n");
                    exibir_musica(player_atual(player));
                } else {
                    printf("Nao foi possivel avancar.\n");
                }
                break;

            case 11:
                salvar_biblioteca(biblioteca);
                break;

            case 12:
                carregar_biblioteca(&biblioteca, &player);
                break;

            case 0:
                printf("Encerrando MiniPlayer...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }
    }

    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);

    return 0;
}
