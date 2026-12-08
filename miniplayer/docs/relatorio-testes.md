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
---

## M09 — Relatório de testes

### Objetivo

Verificar o funcionamento da integração do TAD Fila ao controlador de reprodução do MiniPlayer, garantindo o cumprimento dos contratos estabelecidos na missão M09.

Os testes avaliam a política FIFO, a independência entre fila e navegação, o tratamento de argumentos inválidos, o consumo de referências duplicadas e a preservação da propriedade das músicas pela biblioteca.

Também foram realizados testes de regressão para verificar a compatibilidade com as funcionalidades desenvolvidas nas missões anteriores.

**Arquivo de teste:** `missoes/M09/test_m09.c`.

### Tabela de testes

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T45 | M09 | `player_criar` | Criação do controlador | Retornar ponteiro válido | Criação confirmada | Aprovado |
| T46 | M09 | `player_proxima` | Fila inicialmente vazia | Retornar NULL | Retorno esperado verificado | Aprovado |
| T47 | M09 | `player_proximo` | Fila vazia | Retornar 0 | Retorno esperado verificado | Aprovado |
| T48 | M09 | `player_enfileirar` | Inserção das músicas B e C | Retornar 1 nas duas inserções | Inserções confirmadas | Aprovado |
| T49 | M09 | `player_enfileirar` | Enfileiramento enquanto A é reproduzida | Preservar a música atual | Música A preservada | Aprovado |
| T50 | M09 | `player_proxima` | Consultas consecutivas | Retornar B sem removê-la | Referência preservada | Aprovado |
| T51 | M09 | `player_proximo` | Fila contendo B e C | Reproduzir B e manter C na fila | Ordem FIFO confirmada | Aprovado |
| T52 | M09 | `player_anterior` | Retornar de B para A | Preservar C na fila | Fila preservada | Aprovado |
| T53 | M09 | `player_avancar` | Avançar de A para B | Preservar C na fila | Fila preservada | Aprovado |
| T54 | M09 | `player_proximo` | Reprodução de C após retornar para A | Reproduzir C e invalidar o avanço | Comportamento confirmado | Aprovado |
| T55 | M09 | `player_avancar` | Avanço vazio após nova reprodução | Retornar 0 | Retorno esperado verificado | Aprovado |
| T56 | M09 | `player_enfileirar` | Player NULL | Retornar 0 | Retorno esperado verificado | Aprovado |
| T57 | M09 | `player_enfileirar` | Música NULL | Retornar 0 | Retorno esperado verificado | Aprovado |
| T58 | M09 | `player_proxima` | Player NULL | Retornar NULL | Retorno esperado verificado | Aprovado |
| T59 | M09 | `player_proximo` | Player NULL | Retornar 0 | Retorno esperado verificado | Aprovado |
| T60 | M09 | Referências duplicadas | Enfileirar duas referências de A | Aceitar ambas as inserções | Inserções confirmadas | Aprovado |
| T61 | M09 | Primeira reprodução | Player sem música atual e fila contendo A | Reproduzir A sem empilhar NULL | Comportamento confirmado | Aprovado |
| T62 | M09 | Reprodução da mesma referência | A atual e A na frente da fila | Consumir uma entrada sem alterar o histórico | Comportamento confirmado | Aprovado |
| T63 | M09 | `player_reproduzir` | Seleção direta de B, já enfileirada | Reproduzir B sem consumir a fila | Referência preservada | Aprovado |
| T64 | M09 | Independência | Dois players com filas distintas | Não compartilhar estado | Independência confirmada | Aprovado |
| T65 | M09 | `player_destruir` | Destruição do controlador | Não destruir as músicas referenciadas | Identificadores das músicas preservados | Aprovado |
| T66 | M09 | `player_destruir` | Destruição de uma instância | Preservar a outra instância | Independência confirmada | Aprovado |
| T67 | M09 | Demonstração com biblioteca | Destruição do player antes da biblioteca | Manter três elementos na biblioteca | Demonstração concluída | Aprovado |

### Testes executados

| Teste | O que verifica |
|---|---|
| `integracao` | Integração entre fila, reprodução, histórico e avanço, preservação das referências e política FIFO. |
| `limites` | Argumentos nulos, fila vazia, referências duplicadas, primeira reprodução, seleção direta e independência entre players. |
| `demo_m09.c` | Integração prática dos TADs utilizando uma biblioteca de músicas alocadas dinamicamente. |

Os testes incrementais utilizam a biblioteca `assert.h` para verificar os valores retornados pelas funções e os estados observáveis do controlador.

O arquivo de teste incremental fornecido na missão foi preservado, sem alterações em suas asserções.

### Casos-limite

#### Fila vazia

Foram verificadas as operações de consulta e reprodução quando não existem músicas enfileiradas.

**Resultado esperado:**

- `player_proxima` retorna NULL.
- `player_proximo` retorna 0.
- O estado do controlador permanece inalterado.

**Resultado obtido:** retornos esperados verificados pelas asserções.

**Status:** Aprovado.

#### Argumentos nulos

Foram avaliadas as chamadas:

```c
player_enfileirar(NULL, &a);
player_enfileirar(p, NULL);
player_proxima(NULL);
player_proximo(NULL);
```

**Resultado esperado:** retornar 0 ou NULL, conforme o contrato de cada operação.

**Resultado obtido:** todos os retornos esperados foram verificados.

**Status:** Aprovado.

#### Referências duplicadas

Foi considerada a inserção de duas referências para uma mesma música na fila de reprodução.

**Resultado esperado:**

- As duas inserções devem ser aceitas.
- Cada execução bem-sucedida de `player_proximo` deve consumir somente uma entrada.
- Quando a referência consumida corresponde à música atual, não deve ser criada uma nova entrada no histórico.

**Resultado obtido:** comportamento confirmado pelas asserções.

**Status:** Aprovado.

#### Primeira reprodução

Foi considerado um player recém-criado, sem música atual e com uma música disponível na fila.

**Resultado esperado:** reproduzir a primeira música sem inserir uma referência NULL no histórico.

**Resultado obtido:** primeira reprodução realizada com sucesso, sem histórico anterior disponível.

**Status:** Aprovado.

#### Independência entre instâncias

Foram criados dois players, identificados como `p` e `q`, com filas de reprodução distintas.

**Resultado esperado:** as operações realizadas em uma instância não devem modificar a outra.

**Resultado obtido:** a fila e a música atual da segunda instância permaneceram preservadas após as operações e a destruição da primeira.

**Status:** Aprovado.

### Teste de integração entre fila e navegação

O cenário de integração utiliza três músicas, identificadas como A, B e C.

As pilhas são representadas da base para o topo, enquanto a fila é representada da frente para o final.

| Operação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | — | A | — | — |
| Enfileirar B e C | — | A | — | B, C |
| Consultar próxima | — | A | — | B, C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Avançar | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar | A | C | — | — |
| Próximo | A | C | — | — |
| Anterior | — | A | C | — |

A tentativa de avançar após a reprodução de C retorna 0, pois a reprodução de uma música diferente invalida o avanço anterior.

A tentativa de consumir a fila vazia também retorna 0.

Os estados internos apresentados na tabela correspondem ao comportamento esperado dos contratos. Os testes verificam esses comportamentos por meio das operações públicas do player, preservando seu encapsulamento.

**Resultado:** teste de integração aprovado.

### Comando de compilação e execução

O teste incremental da M09 foi executado utilizando o seguinte comando:

```bash
make -B -f missoes/M09/Makefile.incremental test_m09
```

O parâmetro `-B` força a recompilação dos arquivos, evitando a utilização de executáveis desatualizados.

### Evidência de execução

```text
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M09/test_m09.c src/player.c src/pilha.c src/fila.c src/lse.c -o build/test_m09_incremental
./build/test_m09_incremental
M09: testes aprovados.
```

**Status:** Aprovado.

### Testes de regressão

Após a integração da fila ao player, foram executados novamente os testes das missões anteriores.

O objetivo foi verificar se as alterações realizadas na M09 comprometeram funcionalidades já implementadas.

| Missão | Funcionalidade avaliada | Resultado |
|---|---|---|
| M01 | Criação e destruição de músicas | Aprovado |
| M02 | Criação e contratos iniciais da LSE | Aprovado |
| M03 | Inserção no início, consultas e percurso | Aprovado |
| M04 | Inserção no fim, busca e remoção | Aprovado |
| M05 | Inserção ordenada e estabilidade | Aprovado |
| M06 | TAD Pilha e política LIFO | Aprovado |
| M07 | Histórico e navegação do player | Aprovado |
| M08 | TAD Fila e otimização da LSE | Aprovado |
| M09 | Integração da fila de reprodução | Aprovado |

### Comandos utilizados nos testes de regressão

**M01:**

```bash
make -B build/test_musica
```

Execução no PowerShell:

```powershell
.\build\test_musica.exe
```

**M02 a M08:**

```bash
make -B -f missoes/M02/Makefile.incremental test_m02
make -B -f missoes/M03/Makefile.incremental test_m03
make -B -f missoes/M04/Makefile.incremental test_m04
make -B -f missoes/M05/Makefile.incremental test_m05
make -B -f missoes/M06/Makefile.incremental test_m06
make -B -f missoes/M07/Makefile.incremental test_m07
make -B -f missoes/M08/Makefile.incremental test_m08
```

Os testes foram executados individualmente, pois o alvo agregado `test_missoes` ainda não estava configurado no Makefile principal.

Todos os testes individuais executados apresentaram resultados positivos.

### Problema identificado durante a regressão da M07

Durante a execução inicial do teste incremental da M07, ocorreram erros de ligação referentes às funções dos módulos `musica` e `fila`.

O arquivo `missoes/M07/Makefile.incremental` não possuía todas as dependências necessárias para a compilação do teste com a implementação atualizada do player.

Foram identificadas referências indefinidas para funções como:

- `musica_criar`.
- `musica_destruir`.
- `fila_criar`.
- `fila_destruir`.
- `fila_enfileirar`.
- `fila_frente`.
- `fila_desenfileirar`.

A solução consistiu em acrescentar as seguintes dependências ao Makefile incremental da M07:

- `src/musica.c`.
- `src/fila.c`.
- `include/fila.h`.

Após a correção, o teste da M07 foi recompilado e executado com sucesso.

Nenhuma asserção do teste precisou ser removida ou modificada para obter a aprovação.

### Demonstração com a biblioteca de músicas

**Arquivo:** `missoes/M09/demo_m09.c`.

A demonstração utiliza uma Lista Simplesmente Encadeada como biblioteca de músicas.

Foram criadas três músicas dinamicamente:

| ID | Título | Artista | Duração |
|---|---|---|---|
| 1 | Musica A | Artista A | 180 segundos |
| 2 | Musica B | Artista B | 200 segundos |
| 3 | Musica C | Artista C | 220 segundos |

A biblioteca é responsável pelo armazenamento e pela posterior destruição das músicas.

O player utiliza referências emprestadas para executar as operações de reprodução e navegação.

### Cenário da demonstração

| Ação | Música atual | Próxima da fila |
|---|---|---|
| Reproduzir A | Musica A | Fila vazia |
| Enfileirar B e C | Musica A | Musica B |
| Próximo | Musica B | Musica C |
| Anterior | Musica A | Musica C |
| Próximo | Musica C | Fila vazia |
| Avançar — falha esperada | Musica C | Fila vazia |

Ao final, o player é destruído e a quantidade de músicas presentes na biblioteca é consultada.

O resultado esperado é que a biblioteca continue contendo três elementos.

Posteriormente, a biblioteca é destruída utilizando `musica_destruir` como callback.

### Compilação da demonstração

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M09/demo_m09.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/demo_m09.exe
```

### Execução da demonstração

```powershell
.\build\demo_m09.exe
```

### Resultado da demonstração

A compilação e a execução foram concluídas com sucesso.

As asserções da demonstração foram satisfeitas, incluindo a verificação de que a biblioteca permanece com três elementos após a destruição do player.

**Status:** Aprovado.

### Gerenciamento de memória

A integração da fila ao player mantém a separação de responsabilidades entre as estruturas de controle e as músicas armazenadas.

O player é responsável pela liberação:

- Da estrutura de controle do player.
- Da pilha de histórico.
- Da pilha de avanço.
- Da fila de reprodução.
- Dos nós pertencentes a essas estruturas.

As músicas não são liberadas pelo player, pois pertencem à biblioteca ou ao componente responsável por sua criação.

Nos testes incrementais, foram utilizadas músicas declaradas como variáveis locais. A destruição do player não deve tentar liberar essas estruturas.

Na demonstração, foram utilizadas músicas alocadas dinamicamente por meio de `musica_criar`. A liberação dessas músicas é realizada posteriormente pela biblioteca.

### Tratamento de falhas de alocação

Os testes incrementais da M09 não simulam falhas de alocação de memória.

Entretanto, a implementação considera essas situações.

Na função `player_criar`, caso a criação da fila falhe, as duas pilhas anteriormente alocadas são destruídas e a estrutura de controle do player é liberada.

Na função `player_proximo`, a música da frente da fila é consultada antes de ser removida.

A função `player_reproduzir` é executada antes de `fila_desenfileirar`.

Caso ocorra falha na inserção da música atual no histórico, `player_reproduzir` retorna 0 antes de modificar o estado do controlador.

Consequentemente, a entrada da fila não é removida.

A preservação do estado nessas situações é fundamentada na análise da implementação, não em testes de injeção de falhas.

### Análise de complexidade

| Operação | Complexidade |
|---|---|
| `player_criar` | O(1) |
| `player_atual` | O(1) |
| `player_enfileirar` | O(1) |
| `player_proxima` | O(1) |
| `player_proximo` | O(k + 1) |
| `player_reproduzir` | O(k + 1) |
| `player_anterior` | O(1) |
| `player_avancar` | O(1) |
| `player_destruir` | O(h + a + q + 1) |

Onde:

- `k` representa a quantidade de entradas do avanço que precisam ser removidas.
- `h` representa a quantidade de entradas no histórico.
- `a` representa a quantidade de entradas no avanço.
- `q` representa a quantidade de entradas na fila.

As complexidades foram determinadas pela análise do código, considerando custo constante para as operações de alocação e liberação individuais.

Os testes funcionais não constituem uma comprovação experimental da complexidade assintótica.

### Ferramentas utilizadas

- Linguagem C.
- Compilador GCC.
- Padrão C11.
- GNU Make.
- Visual Studio Code.
- Terminal PowerShell.
- Ambiente MSYS2.
- Biblioteca `assert.h`.
- Biblioteca `stdio.h`.
- Biblioteca `stdlib.h`.
- Git e GitHub para controle de versão.

### Limitações dos testes

- Não foram simuladas falhas de alocação de memória.
- Não foram utilizadas ferramentas específicas de detecção de vazamentos de memória.
- Não foram realizadas medições experimentais de desempenho.
- Os testes de regressão foram executados individualmente, sem utilização do alvo agregado `test_missoes`.
- Os resultados positivos demonstram o cumprimento dos comportamentos avaliados pelas asserções, mas não garantem a ausência de todos os possíveis defeitos.

### Resultado final

| Critério | Resultado |
|---|---|
| Criação e destruição do player | Aprovado |
| Integração do TAD Fila | Aprovado |
| Política FIFO | Aprovado |
| Independência entre fila e navegação | Aprovado |
| Consulta sem remoção | Aprovado |
| Consumo de referências duplicadas | Aprovado |
| Tratamento de argumentos nulos | Aprovado |
| Tratamento de fila vazia | Aprovado |
| Independência entre instâncias | Aprovado |
| Propriedade das músicas | Verificada nos cenários testados |
| Preservação do estado em falha de alocação | Analisada pelo código |
| Testes de regressão M01 a M08 | Aprovados individualmente |
| Teste incremental M09 | Aprovado |
| Demonstração com biblioteca | Aprovada |

### Conclusão

A integração do TAD Fila ao controlador de reprodução foi implementada e validada por meio dos testes incrementais da M09, dos testes de regressão das missões anteriores e da demonstração prática com uma biblioteca de músicas.

Os resultados obtidos confirmam o comportamento esperado nos cenários testados, incluindo a política FIFO, a independência entre fila e navegação, o tratamento de referências duplicadas e a preservação da propriedade das músicas.

A implementação mantém o encapsulamento dos TADs e reutiliza as estruturas desenvolvidas nas missões anteriores.

**Status da implementação e dos testes da missão M09:** Aprovados.
### Atualização final — Testes agregados

Após a configuração do alvo `test_missoes` no Makefile principal, foi executado o comando:

```bash
make -B test_missoes
```

Resultados obtidos:

```text
M03: todos os testes passaram.
M04: todos os testes passaram.
M05: todos os testes passaram.
M06: todos os testes passaram.
M07: todos os testes passaram.
M08: testes aprovados
M09: testes aprovados.
```

Todos os testes incluídos no alvo agregado foram aprovados. As missões M01 e M02 foram validadas anteriormente por meio de execuções individuais.

Esta atualização complementa os registros anteriores, confirmando que o comando agregado foi configurado e executado com sucesso.

**Status final dos testes: aprovado.**

## M10 — Relatório de testes

Comando: gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/lse.c src/musica.c src/persistencia.c missoes/M10/test_m10.c -o test_m10

Resultado: "M10: testes passaram"

| Caso | O que verifica |
|---|---|
| lista vazia | salvar e carregar devolvem lista vazia |
| três músicas com duplicata | ordem preservada, primeira linha do arquivo exata, dados idênticos |
| CRLF e última linha sem quebra | aceitos no carregar |
| nove entradas inválidas | duração negativa, id não numérico, título vazio, campo extra, campo ausente, número fora do intervalo, linha vazia, número inválido no meio, lixo após o número |
| linha com 300 bytes | rejeitada por exceder o limite |
| NUL embutido | rejeitado |
| título com `;` | salvar devolve 0 e o arquivo antigo fica intacto |
| argumentos NULL | salvar e carregar rejeitam |
| arquivo inexistente | carregar devolve NULL |
| teste próprio | id negativo, título com 79 bytes e duração 0 sobrevivem à ida e volta sem truncar |

Demonstração: `demo_m10 salvar` seguido de `demo_m10 carregar` em outra execução reconstrói a mesma biblioteca.

Limitação: os testes não injetam falhas de alocação nem de escrita tardia.