#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "lse.h"

/* Devolve 1 se todas as escritas e o fechamento tiverem sucesso; 0 em erro. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);

/* Devolve uma nova lista (dona das musicas) ou NULL em qualquer erro. */
t_lse *biblioteca_carregar(const char *caminho);

#endif