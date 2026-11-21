
#include "musica.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

/* M01: criar uma musica na memoria */
t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {

    // Verifica se o titulo e o artista foram informados
    if (titulo == NULL || artista == NULL) {
        return NULL;
    }

    // Reserva memoria para uma musica
    t_musica *nova = malloc(sizeof(t_musica));

    // Verifica se a memoria foi reservada
    if (nova == NULL) {
        return NULL;
    }

    // Guarda o ID e a duracao
    nova->id = id;
    nova->duracao = duracao;

    // Copia o titulo com seguranca
    snprintf(nova->titulo, sizeof(nova->titulo), "%s", titulo);

    // Copia o artista com seguranca
    snprintf(nova->artista, sizeof(nova->artista), "%s", artista);

    // Retorna o endereco da musica criada
    return nova;
}

/* M01: destruir uma musica */
void musica_destruir(void *carga) {

    // Libera a memoria reservada
    free(carga);
}
