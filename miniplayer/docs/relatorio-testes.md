# Relatório de Testes

**Projeto:** MiniPlayer
**Disciplina:** Algoritmos e Estruturas de Dados I

**Integrantes:**

- Luiza dos Santos Costa
- Rafaelly Barreto dos Anjos

## 1. Objetivo

Registrar os testes realizados nas missões M01 a M04 do projeto MiniPlayer, verificando o cumprimento dos contratos dos TADs, a manutenção das invariantes da Lista Simplesmente Encadeada (LSE) e o gerenciamento correto da memória.

Os testes utilizam asserções (`assert`) para comparar os resultados obtidos com os resultados esperados, contemplando situações normais e casos-limite.

## 2. Tabela de testes

| ID  | Missão | Função/contrato                    | Entrada/cenário                       | Resultado esperado                          | Resultado obtido                           | Status   |
| --- | ------ | ---------------------------------- | ------------------------------------- | ------------------------------------------- | ------------------------------------------ | -------- |
| T01 | M01    | `musica_criar`                     | Dados válidos de uma música           | Ponteiro não nulo e campos corretos         | `test_musica: OK`                          | Aprovado |
| T02 | M01    | `musica_destruir`                  | Destruição de música criada           | Liberação da estrutura                      | `test_musica: OK`                          | Aprovado |
| T03 | M02    | `lse_criar`                        | Criação de lista vazia                | Lista válida, tamanho zero e início nulo    | Contrato M02 aprovado                      | Aprovado |
| T04 | M02    | `lse_tamanho`                      | Lista vazia                           | Retornar `0`                                | Contrato M02 aprovado                      | Aprovado |
| T05 | M02    | `lse_primeiro`                     | Lista vazia                           | Retornar `NULL`                             | Contrato M02 aprovado                      | Aprovado |
| T06 | M02    | `lse_destruir`                     | Lista vazia sem callback              | Liberar a estrutura da lista                | Contrato M02 aprovado                      | Aprovado |
| T07 | M03    | `lse_inserir_inicio`               | Inserção de três inteiros             | Retornar `1` e atualizar o tamanho          | Ordem e tamanho conferidos pelas asserções | Aprovado |
| T08 | M03    | `lse_percorrer`                    | Percurso após inserções               | Visitar todos os nós na ordem correta       | Três visitas verificadas                   | Aprovado |
| T09 | M03    | `lse_tamanho`                      | Lista nula                            | Retornar `0`                                | Retorno esperado verificado                | Aprovado |
| T10 | M03    | `lse_percorrer`                    | Lista ou callback nulo                | Não realizar visitas                        | Comportamento verificado                   | Aprovado |
| T11 | M03    | `lse_inserir_inicio`               | Registros de músicas e carga `NULL`   | Armazenar três nós corretamente             | Três nós contabilizados                    | Aprovado |
| T12 | M03    | `lse_destruir`                     | Quatro inteiros alocados com `malloc` | Executar quatro chamadas ao destrutor       | Contador igual a `4`                       | Aprovado |
| T13 | M03    | `lse_inserir_inicio`               | Lista `NULL`                          | Retornar `0`                                | Retorno esperado verificado                | Aprovado |
| T14 | M04    | `lse_inserir_fim`                  | Inserção de `10`, `20` e `30`         | Preservar ordem e tamanho                   | Ordem e tamanho conferidos                 | Aprovado |
| T15 | M04    | `lse_buscar`                       | Busca no início, meio e fim           | Retornar a carga correspondente             | Ponteiros esperados verificados            | Aprovado |
| T16 | M04    | `lse_buscar`                       | Chave inexistente (`99`)              | Retornar `NULL`                             | Retorno esperado verificado                | Aprovado |
| T17 | M04    | `lse_remover`                      | Remoção do meio, fim e início         | Remover o nó correto e ajustar ligações     | Ordem e tamanho conferidos                 | Aprovado |
| T18 | M04    | `lse_remover`                      | Remoção do único elemento             | Lista voltar ao estado vazio                | Tamanho zero verificado                    | Aprovado |
| T19 | M04    | `lse_inserir_fim`                  | Reinserção após esvaziamento          | Lista voltar a conter um elemento           | Tamanho e ordem conferidos                 | Aprovado |
| T20 | M04    | `lse_remover`                      | Dois elementos com valor `5`          | Remover somente a primeira ocorrência       | Retorno de `&a` verificado                 | Aprovado |
| T21 | M04    | `lse_remover_inicio`               | Remoções sucessivas                   | Retornar cargas na ordem e ajustar tamanho  | Retornos e tamanhos conferidos             | Aprovado |
| T22 | M04    | `lse_buscar`                       | Música com identificador `22`         | Retornar a música correspondente            | Ponteiro de `b` verificado                 | Aprovado |
| T23 | M04    | `lse_remover`                      | Música com identificador `22`         | Remover a música correspondente             | Ponteiro de `b` retornado                  | Aprovado |
| T24 | M04    | Operações com argumentos inválidos | Lista ou comparador `NULL`            | Retornar `0` ou `NULL`, conforme o contrato | Retornos esperados verificados             | Aprovado |

## 3. Casos-limite

### 3.1. Estrutura vazia

Foram considerados os comportamentos da lista quando não possui elementos.

**Cenários:**

- Criação da lista com tamanho zero.
- Consulta ao primeiro elemento.
- Percurso sem elementos.
- Busca por chave inexistente.
- Remoção no início de lista vazia.
- Destruição de lista vazia.

**Resultado esperado:** As operações devem respeitar os contratos, retornando `0` ou `NULL` quando aplicável, sem modificar indevidamente a estrutura.

**Resultado obtido:** Comportamento conforme os testes das missões M02, M03 e M04.

**Status:** Aprovado.

### 3.2. Estrutura com um elemento

Foi considerado o comportamento da lista contendo apenas um nó.

**Cenários:**

- Inserção do primeiro elemento.
- Consulta ao tamanho e à primeira carga.
- Remoção do único elemento.
- Reinserção após esvaziamento.

**Resultado esperado:** Após a inserção, a lista deve conter um nó. Após a remoção, deve retornar ao estado vazio, com `inicio == NULL` e `tamanho == 0`.

**Resultado obtido:** Tamanho e percurso conferidos pelos testes incrementais.

**Status:** Aprovado.

### 3.3. Chave inexistente

Foi considerada a busca e a remoção de uma chave que não corresponde a nenhuma carga armazenada.

**Cenários:**

- Busca pelo valor `99`.
- Remoção de chave inexistente.
- Busca em lista vazia.

**Resultado esperado:** Retorno `NULL`, sem alteração no tamanho ou no encadeamento.

**Resultado obtido:** Retornos verificados pelas asserções da M04.

**Status:** Aprovado.

###

### 4.1. Gerenciamento de memória

A implementação utiliza alocação dinâmica por meio de `malloc` e liberação por meio de `free`.

A estrutura da lista e seus nós são gerenciados pelo módulo `lse`.

As cargas armazenadas são recebidas por ponteiros genéricos (`void *`), sem cópia dos dados.

As operações `lse_remover` e `lse_remover_inicio` liberam apenas o nó removido e retornam o ponteiro para a carga.

A função `lse_destruir` libera os nós e a estrutura de controle. Quando recebe um callback destrutor, também permite liberar as cargas armazenadas.

### 4.2. Testes de destruição

Na M03, foram alocados quatro inteiros dinamicamente e inseridos na lista.

Durante a destruição, o callback `destruir_int` foi utilizado para liberar as cargas e incrementar um contador.

O teste verifica:

`assert(destruidas == 4);`

Esse cenário confirma a quantidade esperada de chamadas ao callback destrutor.

Nos testes com variáveis locais, foi utilizada a destruição sem callback, evitando a liberação de memória que não foi alocada dinamicamente.

### 4.3. Comandos de compilação e testes

Os comandos de teste do projeto são executados no terminal, a partir da raiz do repositório.

**Teste geral:**

```bash
make test
```

**Teste incremental M02:**

```bash
make -f missoes/M02/Makefile.incremental test_m02
```

**Teste incremental M03:**

```bash
make -f missoes/M03/Makefile.incremental test_m03
```

**Teste incremental M04:**

```bash
make -f missoes/M04/Makefile.incremental test_m04
```

### 4.4. Ferramentas utilizadas

- Linguagem C.
- Compilador C, por meio do processo de compilação definido nos Makefiles.
- Make para automatização da compilação e execução dos testes.
- Biblioteca `<assert.h>` para verificação dos resultados.
- Biblioteca `<stdlib.h>` para gerenciamento de memória dinâmica.
- Biblioteca `<stdio.h>` para exibição das mensagens dos testes.

### 4.5. Problemas corrigidos

Durante o desenvolvimento incremental, foram considerados os seguintes cuidados de implementação:

- Inicialização correta da lista vazia.
- Preservação dos ponteiros durante as inserções.
- Atualização do tamanho após inserções e remoções.
- Tratamento de listas e callbacks nulos.
- Preservação da ordem dos elementos.
- Ajuste do encadeamento após remoções em diferentes posições.
- Separação entre a liberação dos nós e das cargas.

## M05 — Relatório de testes

### Objetivo

Verificar o funcionamento da função `lse_inserir_ordenado`, garantindo a ordenação das cargas, a estabilidade entre elementos com chaves iguais, a preservação das invariantes da LSE e o tratamento de argumentos inválidos.

**Arquivo de teste:** `missoes/M05/test_m05.c`.

### Tabela de testes

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T25 | M05 | `lse_inserir_ordenado` | Inserção de 20 em lista vazia | Retornar 1 e inserir o primeiro elemento | Inserção confirmada | Aprovado |
| T26 | M05 | `lse_inserir_ordenado` | Inserção de 10 antes de 20 | Atualizar o início da lista | Ordem correta | Aprovado |
| T27 | M05 | `lse_inserir_ordenado` | Inserção de 40 após 20 | Inserir no final da lista | Ordem correta | Aprovado |
| T28 | M05 | `lse_inserir_ordenado` | Inserção de 30 entre 20 e 40 | Ordem final: 10, 20, 30, 40 | Ordem conferida pelas remoções | Aprovado |
| T29 | M05 | `lse_inserir_ordenado` | Músicas com identificadores iguais | Preservar a ordem de chegada | Estabilidade verificada | Aprovado |
| T30 | M05 | `lse_tamanho` | Quatro inserções ordenadas | Retornar 4 | Tamanho conferido | Aprovado |
| T31 | M05 | `lse_inserir_ordenado` | Lista NULL | Retornar 0 | Retorno esperado verificado | Aprovado |
| T32 | M05 | `lse_inserir_ordenado` | Comparador NULL | Retornar 0 sem modificar a lista | Estado preservado | Aprovado |
| T33 | M05 | `lse_inserir_ordenado` | Reinserção após remoção | Inserir corretamente após esvaziamento | Comportamento verificado | Aprovado |

### Testes implementados

| Teste | O que verifica |
|---|---|
| `teste_vazia_inicio_meio_fim` | Inserções ordenadas em diferentes posições utilizando números inteiros. |
| `teste_duplicados_estaveis` | Preservação da ordem relativa de músicas com identificadores iguais. |
| `teste_invalido_e_reinsercao` | Argumentos inválidos, preservação da estrutura e reinserção após remoção. |

### Casos-limite

- Inserção em lista vazia.
- Inserção antes do primeiro elemento.
- Inserção após o último elemento.
- Inserção entre elementos existentes.
- Inserção de elementos com chaves iguais.
- Lista ou comparador NULL.
- Reinserção após esvaziamento.

### Comando de compilação e execução

```bash id="m5t01"
make -f missoes/M05/Makefile.incremental test_m05
```

### Resultado registrado

```text id="m5t02"
M05: todos os testes passaram.
```

### Gerenciamento de memória

A função `lse_inserir_ordenado` utiliza `malloc` para alocar um novo nó. A carga é armazenada por referência, sem cópia dos dados.

Em caso de falha de alocação, a função retorna 0 antes de modificar o encadeamento da lista.

Nos testes com variáveis locais, a lista é destruída sem callback destrutor, evitando a liberação indevida das cargas.

A falha de alocação foi considerada na implementação, mas não foi simulada diretamente nos testes incrementais realizados.

### Complexidade

A inserção ordenada apresenta complexidade de tempo O(n) no pior caso e espaço auxiliar O(1).

A complexidade foi determinada pela análise da implementação, e não pelos resultados dos testes funcionais.

**Status da missão M05:** Aprovada.

---

## M06 — Relatório de testes

### Objetivo

Verificar o funcionamento do TAD Pilha implementado por composição com a LSE, garantindo a política LIFO, a independência entre instâncias, o tratamento de argumentos inválidos e o gerenciamento adequado das cargas.

**Arquivo de teste:** `missoes/M06/test_m06.c`.

### Tabela de testes

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T34 | M06 | `pilha_criar` | Criação de pilha | Retornar ponteiro válido | Criação confirmada | Aprovado |
| T35 | M06 | `pilha_empilhar` | Inserção de elementos | Retornar 1 | Inserções confirmadas | Aprovado |
| T36 | M06 | `pilha_topo` | Consulta após empilhamento | Retornar a última carga inserida | Ponteiro esperado verificado | Aprovado |
| T37 | M06 | `pilha_desempilhar` | Remoções sucessivas | Respeitar a política LIFO | Ordem correta | Aprovado |
| T38 | M06 | `pilha_desempilhar` | Pilha vazia | Retornar NULL | Retorno esperado verificado | Aprovado |
| T39 | M06 | `pilha_topo` | Pilha vazia | Retornar NULL | Retorno esperado verificado | Aprovado |
| T40 | M06 | Independência | Duas pilhas distintas | Não compartilhar estado | Independência confirmada | Aprovado |
| T41 | M06 | Propriedade das cargas | Operações de remoção e destruição | Respeitar a responsabilidade pela memória | Contrato verificado | Aprovado |
| T42 | M06 | Argumentos inválidos | Pilha NULL | Retornar 0 ou NULL, conforme a operação | Retornos esperados verificados | Aprovado |
| T43 | M06 | `pilha_destruir` | Destruição da pilha | Liberar a estrutura interna | Teste concluído | Aprovado |
| T44 | M06 | Operações intercaladas | Empilhar, consultar, desempilhar e reinserir | Preservar a política LIFO | Todas as asserções satisfeitas | Aprovado |

### Testes executados

| Teste | O que verifica |
|---|---|
| `lifo` | Ordem de remoção dos elementos segundo a política LIFO. |
| `independentes` | Independência entre diferentes instâncias da pilha. |
| `propriedade` | Responsabilidade pelo gerenciamento das cargas. |
| `invalidos` | Tratamento de argumentos inválidos. |
| `teste_intercalacao` | Comportamento da pilha durante operações intercaladas. |

### Teste próprio — Intercalação de operações

Foi acrescentado o teste `teste_intercalacao`, utilizando quatro variáveis inteiras: A = 10, B = 20, C = 30 e D = 40.

| Operação | Estado da pilha (base → topo) | Resultado esperado |
|---|---|---|
| Empilhar A | 10 | 1 |
| Empilhar B | 10, 20 | 1 |
| Empilhar C | 10, 20, 30 | 1 |
| Consultar topo | 10, 20, 30 | Endereço de C |
| Desempilhar | 10, 20 | Endereço de C |
| Empilhar D | 10, 20, 40 | 1 |
| Consultar topo | 10, 20, 40 | Endereço de D |
| Desempilhar | 10, 20 | Endereço de D |
| Desempilhar | 10 | Endereço de B |
| Desempilhar | Vazia | Endereço de A |
| Consultar topo |
## M07 — Relatório de testes

Comando: gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/lse.c src/pilha.c src/player.c src/musica.c missoes/M07/test_m07.c -o test_m07

Resultado: "M07: todos os testes passaram."

| Teste | O que verifica |
|---|---|
| navegacao | anterior e avançar nos limites, ramificação, repetição da mesma música |
| independentes | dois players não compartilham estado |
| invalidos | controlador NULL, música NULL, criar e destruir sem uso |
| teste_proprio | músicas no heap continuam válidas depois de `player_destruir` |

## M08 — Relatório de testes

Comando: gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/lse.c src/fila.c missoes/M08/test_m08.c -o test_m08

Resultado: "M08: testes aprovados" (antes e depois da otimização).

| Teste | O que verifica |
|---|---|
| fifo | ordem de saída, frente sem remover, duas filas independentes, entradas NULL |
| propriedade | desenfileirar não libera a carga; o destrutor libera só o que sobrou |
| lista_mista | sequência mista de operações da LSE, para detectar erro no ponteiro `fim` |

Observação: os testes funcionais não provam a complexidade O(1). Isso foi justificado por inspeção do código em arquitetura.md.
