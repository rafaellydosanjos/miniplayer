#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXTO 79      /* titulo e artista: 1 a 79 bytes */
#define TAM_LINHA 256     /* comporta qualquer registro valido */

/* ====================== SALVAR ====================== */

/* Contexto privado e temporario, porque o callback da LSE so recebe a carga.
   Solucao sequencial: nao e reentrante nem thread-safe. */
static struct {
    FILE *arq;
    int erro;
} ctx;

/* Titulo/artista: terminado em NUL, 1 a 79 bytes, sem ';', CR ou LF. */
static int texto_salvavel(const char *s, size_t cap) {
    const char *fim = memchr(s, '\0', cap);
    if (fim == NULL) return 0;
    size_t len = (size_t)(fim - s);
    if (len < 1 || len > MAX_TEXTO) return 0;
    for (size_t i = 0; i < len; i++) {
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') return 0;
    }
    return 1;
}

/* Percurso de validacao: roda antes de abrir o arquivo. */
static void validar_musica(void *carga) {
    const t_musica *m = carga;
    if (ctx.erro) return;
    if (m == NULL || m->duracao < 0 ||
        !texto_salvavel(m->titulo, sizeof m->titulo) ||
        !texto_salvavel(m->artista, sizeof m->artista)) {
        ctx.erro = 1;
    }
}

static void escrever_musica(void *carga) {
    const t_musica *m = carga;
    if (ctx.erro) return;
    if (fprintf(ctx.arq, "%d;%s;%s;%d\n",
                m->id, m->titulo, m->artista, m->duracao) < 0) {
        ctx.erro = 1;
    }
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') return 0;

    ctx.arq = NULL;               /* reinicializa a cada chamada */
    ctx.erro = 0;

    lse_percorrer(biblioteca, validar_musica);
    if (ctx.erro) return 0;       /* nada foi aberto: o arquivo antigo fica intacto */

    ctx.arq = fopen(caminho, "w");
    if (ctx.arq == NULL) return 0;

    lse_percorrer(biblioteca, escrever_musica);

    int ok = !ctx.erro;
    if (fclose(ctx.arq) != 0) ok = 0;
    ctx.arq = NULL;
    return ok;
}

/* ====================== CARREGAR ====================== */

enum { LINHA_ERRO = -1, LINHA_FIM = 0, LINHA_OK = 1 };

/* Le uma linha caractere a caractere (detecta NUL e excesso de tamanho).
   Aceita LF, CRLF e ultima linha sem quebra. A linha vazia volta como LINHA_OK
   com buf[0] == '\0'; quem interpreta a rejeita. */
static int ler_linha(FILE *arq, char *buf, size_t cap) {
    size_t n = 0;
    int c;

    while ((c = fgetc(arq)) != EOF) {
        if (c == '\0') return LINHA_ERRO;           /* NUL embutido */
        if (c == '\n') {
            if (n > 0 && buf[n - 1] == '\r') n--;   /* aceita CRLF */
            buf[n] = '\0';
            return LINHA_OK;
        }
        if (n + 1 >= cap) return LINHA_ERRO;        /* linha longa demais */
        buf[n++] = (char)c;
    }

    if (ferror(arq)) return LINHA_ERRO;
    if (n == 0) return LINHA_FIM;                   /* fim do arquivo, sem texto pendente */
    buf[n] = '\0';                                  /* ultima linha sem quebra */
    return LINHA_OK;
}

/* Inteiro decimal: sinal opcional e digitos, sem espacos, dentro do intervalo de int. */
static int converter_int(const char *s, int *saida) {
    size_t i = (s[0] == '+' || s[0] == '-') ? 1 : 0;
    if (s[i] < '0' || s[i] > '9') return 0;   /* exige digito: rejeita vazio e espacos */

    errno = 0;
    char *resto;
    long v = strtol(s, &resto, 10);
    if (errno == ERANGE || *resto != '\0') return 0;   /* fora do intervalo ou sobra texto */
#if LONG_MAX > INT_MAX
    if (v < INT_MIN || v > INT_MAX) return 0;           /* long maior que int */
#endif

    *saida = (int)v;
    return 1;
}

/* Titulo/artista lidos do arquivo: 1 a 79 bytes e sem CR
   (';', LF e NUL ja foram excluidos antes). */
static int texto_carregavel(const char *s) {
    size_t len = strlen(s);
    return len >= 1 && len <= MAX_TEXTO && strchr(s, '\r') == NULL;
}

/* Separa os 4 campos sem perder campos vazios, valida e cria a musica. */
static t_musica *interpretar_linha(char *linha) {
    char *campo[4];
    char *p = linha;

    campo[0] = p;
    for (int i = 1; i < 4; i++) {
        p = strchr(p, ';');
        if (p == NULL) return NULL;         /* campos ausentes */
        *p = '\0';
        p++;
        campo[i] = p;
    }
    if (strchr(campo[3], ';') != NULL) return NULL;   /* campos extras */

    int id, duracao;
    if (!converter_int(campo[0], &id)) return NULL;
    if (!converter_int(campo[3], &duracao) || duracao < 0) return NULL;
    if (!texto_carregavel(campo[1]) || !texto_carregavel(campo[2])) return NULL;

    return musica_criar(id, campo[1], campo[2], duracao);
}

/* Limpeza em erro: fecha o arquivo e destroi a lista parcial com as musicas. */
static t_lse *falhar(FILE *arq, t_lse *lista) {
    fclose(arq);
    lse_destruir(lista, musica_destruir);
    return NULL;
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') return NULL;

    FILE *arq = fopen(caminho, "r");
    if (arq == NULL) return NULL;           /* inclui arquivo inexistente */

    t_lse *lista = lse_criar();
    if (lista == NULL) {
        fclose(arq);
        return NULL;
    }

    char linha[TAM_LINHA];
    int estado;

    while ((estado = ler_linha(arq, linha, sizeof linha)) == LINHA_OK) {
        t_musica *m = interpretar_linha(linha);
        if (m == NULL) return falhar(arq, lista);

        if (!lse_inserir_fim(lista, m)) {
            musica_destruir(m);             /* ainda nao pertencia a lista */
            return falhar(arq, lista);
        }
    }

    if (estado == LINHA_ERRO || ferror(arq)) return falhar(arq, lista);

    if (fclose(arq) != 0) {                 /* arq ja foi fechado: nao fechar de novo */
        lse_destruir(lista, musica_destruir);
        return NULL;
    }

    return lista;                           /* arquivo vazio valido: lista vazia */
}