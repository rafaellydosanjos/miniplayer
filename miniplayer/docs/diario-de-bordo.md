# Diário de Bordo — MiniPlayer

**Projeto:** MiniPlayer  
**Disciplina:** Algoritmos e Estruturas de Dados I  
**Integrantes:**
- Luiza dos Santos Costa
- Rafaelly Barreto dos Anjos

**Organização da dupla:** As duas integrantes participaram conjuntamente da programação, dos testes e da elaboração da documentação técnica. Para organizar o acompanhamento das missões, os papéis de referência foram alternados, sem divisão exclusiva das atividades.

---

## Missão M01 — 11/11

### Integrantes e papéis

- **Luiza dos Santos Costa:** referência na organização da implementação e dos testes.
- **Rafaelly Barreto dos Anjos:** referência na revisão dos contratos e na organização da documentação.

Ambas participaram da programação, dos testes e da documentação.

### Objetivo

Implementar o TAD Música, responsável por representar os dados das músicas utilizadas no projeto MiniPlayer, aplicando conceitos de estruturas, ponteiros e alocação dinâmica de memória.

### O que implementamos

- Definição da estrutura `t_musica`.
- Implementação da função `musica_criar`.
- Inicialização dos campos `id`, `titulo`, `artista` e `duracao`.
- Armazenamento dos textos respeitando os limites dos vetores.
- Implementação da função `musica_destruir`.
- Organização dos contratos de criação e destruição.

### Decisão técnica e justificativa

Optamos por utilizar alocação dinâmica para criar os registros de músicas, permitindo que cada música possua seu próprio espaço de memória.

Também mantivemos o TAD Música separado da estrutura da lista, favorecendo a modularização e a reutilização dos dados nas etapas seguintes.

### Problema encontrado e solução

Um cuidado importante foi garantir a inicialização correta dos campos e o gerenciamento da memória alocada.

Para isso, utilizamos funções específicas de criação e destruição, mantendo clara a responsabilidade pela memória de cada música.

### Evidências de testes

- Arquivo: `tests/test_musica.c`.
- Comando: `make test`.
- Resultado registrado: `test_musica: OK`.
- Verificação da criação, inicialização e destruição das músicas.

**Status:** Concluída.

### Próxima ação

Implementar a estrutura inicial da Lista Simplesmente Encadeada (LSE), com criação, consultas básicas e destruição da lista vazia.

---

## Missão M02 — Criação da LSE

### Integrantes e papéis

- **Rafaelly Barreto dos Anjos:** referência na organização da implementação e dos testes.
- **Luiza dos Santos Costa:** referência na revisão dos contratos e na organização da documentação.

Ambas participaram da programação, dos testes e da documentação.

### Objetivo

Implementar a estrutura básica da Lista Simplesmente Encadeada, estabelecendo sua representação interna e o comportamento esperado para uma lista vazia.

### O que implementamos

- Definição da estrutura interna `t_elem`.
- Definição da estrutura de controle `struct lse`.
- Implementação da função `lse_criar`.
- Inicialização de `inicio` com `NULL`.
- Inicialização de `tamanho` com `0`.
- Consulta ao tamanho da lista.
- Consulta ao primeiro elemento.
- Destruição da estrutura da lista.

### Decisão técnica e justificativa

Decidimos manter a estrutura `t_elem` exclusivamente no arquivo `lse.c`, preservando o encapsulamento do TAD.

A lista foi criada utilizando alocação dinâmica e inicializada com tamanho zero e ponteiro inicial nulo.

Essa organização permite que os demais módulos utilizem as operações públicas sem depender da representação interna dos nós.

### Problema encontrado e solução

Durante a organização dos testes incrementais, foi necessário ajustar a localização dos arquivos para corresponder à estrutura de diretórios esperada pelo Makefile.

Após a organização dos caminhos, o teste incremental pôde ser executado corretamente.

### Evidências de testes

- Arquivo de teste: `missoes/M02/TESTE_INCREMENTAL_M02.c`.
- Comando: `make -f missoes/M02/Makefile.incremental test_m02`.
- Resultado registrado: `M02: teste de contrato passou.`

Foram verificados o tamanho zero, o primeiro elemento nulo e a destruição da lista vazia.

**Status:** Concluída.

### Próxima ação

Implementar a inserção de elementos no início da lista, o percurso com callback e a destruição de listas com cargas armazenadas.

---

## Missão M03 — Inserção no Início e Percurso

### Integrantes e papéis

- **Luiza dos Santos Costa:** referência na organização da implementação e dos testes.
- **Rafaelly Barreto dos Anjos:** referência na revisão dos contratos e na organização da documentação.

Ambas participaram da programação, dos testes e da documentação.

### Objetivo

Ampliar as funcionalidades da LSE, permitindo inserir elementos no início, percorrer os nós e realizar a destruição da lista com gerenciamento adequado das cargas.

### O que implementamos

- Função `lse_inserir_inicio`.
- Função `lse_percorrer`.
- Consulta ao primeiro elemento com `lse_primeiro`.
- Consulta ao tamanho com `lse_tamanho`.
- Destruição da lista com `lse_destruir`.
- Suporte a cargas genéricas utilizando `void *`.
- Suporte ao armazenamento de cargas `NULL`.
- Utilização de callbacks para visitação e destruição das cargas.

### Decisão técnica e justificativa

Decidimos utilizar ponteiros genéricos (`void *`) para permitir que a mesma lista armazene diferentes tipos de dados, como inteiros e registros de músicas.

Na inserção no início, o novo nó aponta para o antigo primeiro elemento, e o campo `inicio` passa a apontar para o novo nó.

Essa operação apresenta complexidade `O(1)`.

Também estabelecemos que a lista é responsável pela memória de seus nós, enquanto as cargas permanecem sob responsabilidade do chamador.

Na destruição, um callback opcional permite liberar cargas alocadas dinamicamente.

### Problema encontrado e solução

O principal cuidado técnico foi preservar a ordem correta dos ponteiros durante a inserção e garantir que o percurso visitasse todos os elementos sem modificar a estrutura da lista.

A solução adotada foi realizar o encadeamento do novo nó antes de atualizar o ponteiro `inicio` e percorrer os elementos utilizando o campo `prox` até encontrar `NULL`.

### Evidências de testes

**Teste incremental M03:**

- Criação e consulta de lista vazia.
- Inserções sucessivas no início.
- Verificação da ordem inversa de inserção.
- Percurso utilizando callback.
- Armazenamento de inteiros e registros de músicas.
- Inserção de carga `NULL`.
- Destruição com callback.
- Verificação de quatro chamadas ao destrutor.
- Tratamento de lista e callback nulos.

**Resultado informado:** `M03: todos os testes passaram.`

**Status:** Concluída.

### Próxima ação

Implementar a inserção no final da lista, a busca por chave e as operações de remoção de elementos.

---

## Missão M04 — Inserção no Fim, Busca e Remoção

### Integrantes e papéis

- **Rafaelly Barreto dos Anjos:** referência na organização da implementação e dos testes.
- **Luiza dos Santos Costa:** referência na revisão dos contratos e na organização da documentação.

Ambas participaram da programação, dos testes e da documentação.

### Objetivo

Ampliar as funcionalidades da Lista Simplesmente Encadeada, implementando inserção no final, busca por chave, remoção de elementos e tratamento de diferentes situações de encadeamento.

### O que implementamos

- Função `lse_inserir_fim`.
- Função `lse_buscar`.
- Função `lse_remover`.
- Função `lse_remover_inicio`.
- Busca utilizando comparadores genéricos.
- Remoção da cabeça, do meio e da cauda.
- Atualização do tamanho após remoções.
- Tratamento de elementos repetidos.
- Reinserção de elementos após remoções.
- Busca e remoção de músicas por identificador.

### Decisão técnica e justificativa

Optamos por manter a estrutura da lista com apenas o ponteiro `inicio`, sem adicionar um ponteiro para o último nó.

Assim, a inserção no fim percorre a lista até encontrar o último elemento, apresentando complexidade `O(n)`.

Para as operações de busca e remoção, utilizamos callbacks comparadores. Essa abordagem permite trabalhar com diferentes tipos de cargas sem modificar a implementação da LSE.

Na remoção, decidimos liberar apenas o nó e retornar o ponteiro para a carga, mantendo a responsabilidade pelo gerenciamento da memória com o chamador.

### Problema encontrado e solução

O principal desafio técnico foi manter o encadeamento correto após remoções em diferentes posições.

Para isso, a função `lse_remover` utiliza dois ponteiros auxiliares: `anterior` e `atual`.

Quando o elemento removido é o primeiro, o campo `inicio` é atualizado. Nos demais casos, o nó anterior passa a apontar para o próximo nó do elemento removido.

Essa estratégia permite remover elementos preservando a continuidade da lista e suas invariantes.

### Evidências de testes

**Teste incremental M04:**

- Inserção no fim de lista vazia.
- Inserções sucessivas com preservação da ordem.
- Busca no início, meio e fim.
- Busca de chave inexistente.
- Verificação de que a busca não modifica a lista.
- Remoção da cabeça, meio e cauda.
- Remoção do único elemento.
- Remoção da primeira ocorrência entre elementos duplicados.
- Remoções sucessivas no início.
- Reinserção após esvaziamento.
- Busca e remoção de músicas por identificador.
- Tratamento de argumentos inválidos.

**Resultado informado:** `M04: todos os testes passaram.`

**Status:** Concluída.

### Próxima ação

Consolidar a documentação das missões M01 a M04, revisar os contratos dos TADs, conferir as invariantes da lista e organizar os arquivos para entrega.

---

## Missão M05 — Inserção Ordenada e Estabilidade

### Integrantes e papéis

- Luiza dos Santos Costa.
- Rafaelly Barreto dos Anjos.

Ambas participaram da programação, dos testes e da elaboração da documentação técnica.

### Objetivo

Ampliar as funcionalidades da Lista Simplesmente Encadeada, implementando a inserção ordenada de cargas genéricas por meio de uma função comparadora e garantindo a estabilidade entre elementos com chaves iguais.

### O que implementamos

- Implementação da função `lse_inserir_ordenado` no arquivo `src/lse.c`.
- Utilização do comparador genérico `t_comparador`.
- Inserção ordenada em lista vazia.
- Inserção ordenada no início, meio e fim da lista.
- Preservação da ordem relativa dos elementos com chaves iguais.
- Atualização do tamanho da lista após inserções bem-sucedidas.
- Tratamento de lista e comparador nulos.
- Tratamento de falhas de alocação.
- Implementação dos testes incrementais da M05.

### Decisão técnica e justificativa

Decidimos utilizar uma função comparadora fornecida pelo chamador, mantendo a característica genérica da LSE e permitindo a ordenação de diferentes tipos de dados.

A implementação utiliza os ponteiros auxiliares `anterior` e `atual` para localizar a posição correta de inserção.

Para garantir a estabilidade, o percurso continua enquanto o comparador retorna um valor menor ou igual a zero. Dessa forma, o novo elemento é inserido depois dos elementos equivalentes já existentes.

A operação apresenta complexidade de tempo O(n) no pior caso e espaço auxiliar O(1).

Mantivemos a responsabilidade pela alocação e liberação dos nós no módulo `lse`, sem realizar cópias das cargas armazenadas.

### Problema encontrado e solução

O principal desafio técnico foi garantir que a inserção ordenada funcionasse corretamente em diferentes posições da lista, sem comprometer o encadeamento e a estabilidade dos elementos duplicados.

A solução adotada foi identificar a posição de inserção utilizando dois ponteiros auxiliares e tratar separadamente a inserção no início e nas demais posições.

Também foi necessário implementar testes específicos para verificar a ordem de chegada das músicas com identificadores iguais.

### Evidências de testes

**Arquivo:** `missoes/M05/test_m05.c`.

Foram implementados os seguintes testes:

- `teste_vazia_inicio_meio_fim`: verifica a inserção ordenada em diferentes posições utilizando números inteiros.
- `teste_duplicados_estaveis`: verifica a preservação da ordem de inserção de músicas com identificadores iguais.
- `teste_invalido_e_reinsercao`: verifica o tratamento de argumentos inválidos, a preservação da estrutura e a reinserção após remoção.

**Comando utilizado:**

```bash
make -f missoes/M05/Makefile.incremental test_m05
```

**Resultado registrado:**

```text
M05: todos os testes passaram.
```

Também foram executados os testes incrementais das missões M03 e M04, com resultados positivos, verificando a ausência de regressões nos casos testados.

**Status:** Concluída.

### Próxima ação

Validar o TAD Pilha utilizando composição com a LSE, verificando a política LIFO e o gerenciamento das cargas armazenadas.

---

## Missão M06 — TAD Pilha por Composição

### Integrantes e papéis

- Luiza dos Santos Costa.
- Rafaelly Barreto dos Anjos.

Ambas participaram da programação, dos testes e da elaboração da documentação técnica.

### Objetivo

Validar o funcionamento do TAD Pilha utilizando a Lista Simplesmente Encadeada por composição, garantindo a política LIFO (Last In, First Out), o encapsulamento e o gerenciamento adequado da memória.

### O que implementamos e validamos

- Criação da pilha por meio de `pilha_criar`.
- Empilhamento de elementos com `pilha_empilhar`.
- Desempilhamento de elementos com `pilha_desempilhar`.
- Consulta ao topo com `pilha_topo`.
- Destruição da pilha com `pilha_destruir`.
- Reutilização das operações públicas da LSE.
- Independência entre diferentes instâncias da pilha.
- Tratamento de argumentos inválidos.
- Gerenciamento das cargas por meio de callback destrutor opcional.
- Implementação de um teste adicional de intercalação de operações.

A implementação existente no arquivo `src/pilha.c` foi revisada e apresentou o comportamento esperado nos testes incrementais, não sendo necessário modificar seu código durante esta missão.

### Decisão técnica e justificativa

Decidimos manter a pilha implementada por composição com a LSE, utilizando um ponteiro privado `t_lse *lista` na estrutura de controle.

O empilhamento utiliza a função `lse_inserir_inicio`, enquanto o desempilhamento utiliza `lse_remover_inicio`.

A consulta ao topo utiliza `lse_primeiro`, permitindo acessar a carga mais recente sem removê-la.

Essa abordagem evita a duplicação de código, preserva o encapsulamento da LSE e garante complexidade O(1) nas operações de empilhamento, desempilhamento e consulta ao topo.

A destruição da pilha utiliza `lse_destruir` para liberar a lista interna e seus nós, respeitando a responsabilidade pela memória das cargas.

### Problema encontrado e solução

Um cuidado técnico foi verificar se a política LIFO continuava sendo respeitada quando as operações de empilhamento e desempilhamento eram realizadas de forma intercalada.

Para ampliar a cobertura dos testes, acrescentamos a função `teste_intercalacao` ao arquivo `missoes/M06/test_m06.c`.

O teste realiza inserções, consultas ao topo, remoções, novas inserções e o esvaziamento completo da pilha, verificando o comportamento esperado em cada etapa.

### Evidências de testes

**Arquivo:** `missoes/M06/test_m06.c`.

Foram executados os seguintes testes:

- `lifo`: verificação da política LIFO.
- `independentes`: verificação da independência entre pilhas.
- `propriedade`: verificação da responsabilidade pelas cargas.
- `invalidos`: tratamento de argumentos inválidos.
- `teste_intercalacao`: verificação de operações intercaladas de empilhamento, desempilhamento e consulta ao topo.

**Comando utilizado:**

```bash
make -B -f missoes/M06/Makefile.incremental test_m06
```

**Resultado registrado:**

```text
M06: todos os testes passaram.
```

Após a validação da M06, foram executados novamente os testes incrementais das missões anteriores:

| Missão | Resultado |
|---|---|
| M03 | Aprovado |
| M04 | Aprovado |
| M05 | Aprovado |
| M06 | Aprovado |

Os resultados demonstraram que as funcionalidades verificadas pelos testes anteriores continuaram funcionando.

### Versionamento

Os arquivos das missões M05 e M06 foram organizados e enviados ao repositório compartilhado no GitHub.

**Commit:** `493ed27`.

**Mensagem:** `Conclui as missoes M05 e M06 com testes aprovados`.

O envio foi realizado com sucesso para a branch `main`.

**Status:** Concluída.

### Próxima ação

Utilizar o TAD Pilha na implementação do histórico de reprodução e da navegação entre músicas do MiniPlayer, conforme os objetivos da missão M07.

---


## M07 — Diário de bordo

- Data: 27/11/2026
- Feito: `include/player.h` e `src/player.c`, com duas pilhas independentes e a música atual como referência emprestada. Teste próprio acrescentado ao `test_m07.c`.
- Decisões: na transferência entre pilhas, empilhar vem antes de desempilhar, porque empilhar é a única operação que pode falhar. Reproduzir a mesma referência não altera nada e preserva o avanço.
- Verificação: `test_m07` passou; M03 e M04 continuam passando (sem regressão).

## M08 — Diário de bordo

- Data: 30/11/2026
- Etapa A: `src/fila.c` por composição com a LSE. `test_m08` passou com a LSE ainda sem ponteiro `fim` (enfileirar em O(n)).
- Etapa B: campo privado `fim` na `struct lse`. Revisadas todas as operações que alteram a estrutura: criar, inserir início, inserir fim, inserir ordenado, remover início e remover por chave. Remover o último nó atualiza `fim`; remover o único nó zera `inicio` e `fim`.
- Verificação: `test_m08` passou de novo após a otimização, e os testes das missões anteriores continuam passando.

---
---

## Missão M09 — Integração da Fila de Reprodução

**Data do enunciado:** 02/12/2026.

### Integrantes e papéis

- Luiza dos Santos Costa.
- Rafaelly Barreto dos Anjos.

Ambas participaram da programação, dos testes e da elaboração da documentação técnica, mantendo a organização colaborativa da dupla.

### Objetivo

Integrar o TAD Fila, desenvolvido na missão M08, ao controlador de reprodução implementado na missão M07.

O objetivo é permitir o gerenciamento de músicas programadas para reprodução posterior, seguindo a política FIFO (First In, First Out), sem comprometer as funcionalidades de histórico e avanço anteriormente implementadas.

Também buscamos preservar o encapsulamento dos TADs, o gerenciamento adequado da memória e a propriedade das músicas pela biblioteca.

### O que implementamos

- Atualização do arquivo `include/player.h`.
- Atualização do arquivo `src/player.c`.
- Inclusão da dependência `fila.h` no módulo player.
- Adição do campo privado `t_fila *fila` à estrutura do player.
- Atualização da função `player_criar` para inicializar a fila de reprodução.
- Tratamento de falhas de alocação durante a criação do controlador.
- Atualização da função `player_destruir` para liberar a fila.
- Implementação da função `player_enfileirar`.
- Implementação da função `player_proxima`.
- Implementação da função `player_proximo`.
- Tratamento de referências duplicadas.
- Tratamento de fila vazia e argumentos nulos.
- Preservação das funcionalidades de histórico e avanço.
- Preservação da propriedade das músicas pela biblioteca.
- Execução dos testes incrementais da M09.
- Execução dos testes de regressão das missões anteriores.
- Implementação de uma demonstração prática com a biblioteca de músicas.

### Decisão técnica e justificativa

#### Integração da fila por composição

Decidimos utilizar o TAD Fila por composição, acrescentando um ponteiro privado `t_fila *fila` à estrutura do player.

Essa abordagem permite reutilizar as operações desenvolvidas na M08 sem acessar diretamente os nós ou os campos internos da LSE.

A fila segue a política FIFO, garantindo que as músicas sejam consumidas na ordem em que foram enfileiradas.

A otimização realizada na M08, com a inclusão do ponteiro `fim` na LSE, permite que o enfileiramento seja realizado com complexidade O(1).

#### Independência entre fila e histórico

Mantivemos as pilhas de histórico e avanço independentes da fila de reprodução.

As operações `player_anterior` e `player_avancar` continuam realizando a navegação entre músicas anteriormente reproduzidas, enquanto `player_proximo` é responsável pelo consumo da fila.

Essa separação evita que a navegação pelo histórico modifique indevidamente a ordem das músicas programadas para reprodução.

#### Preservação do estado em caso de falha

Uma decisão importante foi consultar a primeira música da fila antes de removê-la.

A função `player_proximo` utiliza a seguinte sequência:

1. Verificar se o player é válido.
2. Consultar a primeira música da fila.
3. Verificar se a fila possui uma música disponível.
4. Executar `player_reproduzir`.
5. Remover a entrada da fila somente após o sucesso da reprodução.

Caso a reprodução falhe, a função retorna 0 sem consumir a música enfileirada.

Essa estratégia preserva o estado anterior e evita a perda de referências em situações de falha.

#### Gerenciamento de memória

Mantivemos a biblioteca como proprietária das músicas.

O player armazena apenas referências emprestadas, permitindo que uma mesma música esteja presente no histórico, no avanço, na fila ou como música atual.

Durante a destruição do player, as duas pilhas e a fila são liberadas utilizando callbacks nulos, garantindo que as músicas não sejam destruídas pelo controlador.

Também atualizamos a criação do player para liberar os recursos anteriormente alocados caso a criação da fila não seja concluída.

### Problemas encontrados e soluções

#### Problema 1 — Preservação dos contratos anteriores

O principal desafio técnico foi integrar a fila sem alterar o comportamento das operações desenvolvidas na M07.

A solução adotada foi reutilizar a função `player_reproduzir` dentro de `player_proximo`, mantendo as regras de atualização do histórico e invalidação do avanço.

Quando a próxima música corresponde à mesma referência da música atual, apenas uma entrada da fila é consumida, sem criar uma nova entrada no histórico.

#### Problema 2 — Erro de compilação no teste de regressão da M07

Durante a execução dos testes anteriores, identificamos erros de ligação relacionados às funções dos módulos `musica` e `fila`.

O arquivo `missoes/M07/Makefile.incremental` não incluía todas as dependências necessárias para compilar o teste com a versão atualizada do player.

A solução foi acrescentar as seguintes dependências:

- `src/musica.c`.
- `src/fila.c`.
- `include/fila.h`.

Após a atualização, o teste incremental da M07 foi executado novamente e aprovado.

Não foi necessário modificar as regras de funcionamento do player nem o código do teste da M07.

#### Problema 3 — Localização e salvamento do arquivo de demonstração

Durante a preparação da demonstração, ocorreram dificuldades relacionadas à localização e ao salvamento do arquivo `demo_m09.c`.

Inicialmente, o compilador não encontrou o arquivo no diretório esperado. Em uma tentativa posterior, o arquivo estava vazio, impossibilitando a geração do executável.

A solução foi criar o arquivo diretamente no caminho correto:

`missoes/M09/demo_m09.c`

Após inserir e salvar o código, verificamos seu conteúdo utilizando o comando `Get-Content` no terminal.

Em seguida, realizamos novamente a compilação e a execução da demonstração, ambas com sucesso.

### Evidências de testes

**Arquivo de teste incremental:**

`missoes/M09/test_m09.c`

O arquivo de teste fornecido na missão foi preservado.

Foram executadas as seguintes funções de teste:

- `integracao`: verifica a integração entre fila, reprodução, histórico e avanço.
- `limites`: verifica argumentos nulos, fila vazia, referências duplicadas, primeira reprodução e independência entre instâncias do player.

Os principais cenários avaliados foram:

- Criação de um player com fila vazia.
- Enfileiramento de músicas distintas.
- Consulta da próxima música sem remoção.
- Consumo das músicas seguindo a política FIFO.
- Independência entre fila e histórico.
- Independência entre fila e avanço.
- Preservação da fila durante seleção direta de músicas.
- Invalidação do avanço após reprodução de uma música diferente.
- Enfileiramento de referências duplicadas.
- Consumo de uma referência igual à música atual.
- Tratamento de player e música nulos.
- Tratamento de fila vazia.
- Independência entre diferentes instâncias do player.
- Preservação das músicas após a destruição do controlador.

**Comando utilizado:**

```bash id="cm9test"
make -B -f missoes/M09/Makefile.incremental test_m09
```

**Resultado registrado:**

```text id="rm9test"
M09: testes aprovados.
```

### Testes de regressão

Após a implementação da M09, foram executados novamente os testes das missões anteriores para verificar a compatibilidade das funcionalidades já desenvolvidas.

| Missão | Funcionalidade | Resultado |
|---|---|---|
| M01 | TAD Música | Aprovado |
| M02 | Criação da LSE | Aprovado |
| M03 | Inserção no início e percurso | Aprovado |
| M04 | Inserção no fim, busca e remoção | Aprovado |
| M05 | Inserção ordenada e estabilidade | Aprovado |
| M06 | TAD Pilha | Aprovado |
| M07 | Histórico e navegação | Aprovado |
| M08 | TAD Fila e otimização da LSE | Aprovado |
| M09 | Integração da fila ao player | Aprovado |

Os testes foram executados individualmente, pois o Makefile principal ainda não possuía o alvo agregado `test_missoes` configurado.

Os resultados demonstraram que as funcionalidades verificadas pelos testes anteriores continuaram funcionando após a integração da fila de reprodução.

### Demonstração prática

Foi desenvolvido o arquivo:

`missoes/M09/demo_m09.c`

A demonstração utiliza uma LSE como biblioteca, responsável pelo armazenamento de três músicas alocadas dinamicamente.

Foram realizadas operações de reprodução, enfileiramento, consulta, navegação e consumo da fila.

A sequência demonstrada foi:

| Ação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | — | A | — | — |
| Enfileirar B e C | — | A | — | B, C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar | A | C | — | — |

Na última operação, a tentativa de avançar retorna 0, pois a reprodução da música C invalida o avanço anteriormente disponível.

Ao final da demonstração, o player é destruído antes da biblioteca. A quantidade de músicas armazenadas na biblioteca permanece igual a três.

Posteriormente, a biblioteca é destruída utilizando o callback `musica_destruir`, responsável pela liberação das músicas.

**Comando de compilação:**

```bash id="democm9"
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M09/demo_m09.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/demo_m09.exe
```

**Comando de execução no PowerShell:**

```powershell id="demorun9"
.\build\demo_m09.exe
```

**Resultado:** compilação e execução concluídas com sucesso.

### Complexidade das operações

| Operação | Complexidade |
|---|---|
| Enfileirar música | O(1) |
| Consultar próxima música | O(1) |
| Reproduzir próxima música | O(k + 1) |
| Navegar para música anterior | O(1) |
| Avançar na navegação | O(1) |
| Destruir o player | O(h + a + q + 1) |

Onde:

- `k` representa a quantidade de entradas do avanço que precisam ser removidas.
- `h` representa a quantidade de entradas no histórico.
- `a` representa a quantidade de entradas no avanço.
- `q` representa a quantidade de entradas na fila.

A análise de complexidade foi realizada considerando a estrutura das operações implementadas e a otimização da LSE desenvolvida na M08.

### Aprendizados da missão

Durante a realização da M09, aprofundamos os conhecimentos relacionados a:

- Composição de Tipos Abstratos de Dados.
- Integração entre pilhas e filas.
- Diferenças entre as políticas FIFO e LIFO.
- Encapsulamento de estruturas.
- Gerenciamento de memória dinâmica.
- Compartilhamento de referências.
- Separação de responsabilidades entre módulos.
- Preservação do estado em situações de falha.
- Análise de complexidade.
- Compilação de programas com múltiplos módulos.
- Gerenciamento de dependências no Makefile.
- Testes incrementais e testes de regressão.

### Limitações da validação

Os testes incrementais não simulam falhas de alocação de memória.

A preservação do estado nessas situações foi analisada por meio da ordem das operações implementadas no código.

Também não foram realizadas verificações instrumentais específicas de vazamento de memória.

### Versionamento

O desenvolvimento da M09 foi iniciado após a verificação do estado do repositório Git.

Os arquivos modificados, os testes incrementais, a demonstração e a documentação serão organizados para envio ao repositório compartilhado no GitHub.

O identificador do commit será registrado após a conclusão do versionamento.

### Status

| Atividade | Situação |
|---|---|
| Implementação da fila no player | Concluída |
| Atualização da interface pública | Concluída |
| Gerenciamento de memória | Implementado |
| Testes incrementais da M09 | Aprovados |
| Testes de regressão | Aprovados |
| Correção das dependências da M07 | Concluída |
| Demonstração com a biblioteca | Concluída |
| Documentação técnica | Em finalização |
| Commit e envio ao GitHub | Pendente |

### Próxima ação

Finalizar a documentação técnica da M09, revisar os arquivos modificados e realizar o commit e o envio ao repositório compartilhado.

A próxima missão será destinada à implementação da persistência de dados em arquivos, conforme previsto no enunciado do projeto.

## M10 — Diário de bordo

- Data: 08/12/2026
- Etapa A (salvar): implementados `biblioteca_salvar` e dois percursos com contexto privado, um de validação (antes do `fopen`) e um de escrita. Cada `fprintf` e o `fclose` têm o retorno verificado.
- Etapa B (carregar): leitura por caracteres com `fgetc` para detectar NUL e linhas longas. A conversão de inteiros usa `strtol` com verificação de intervalo e de consumo integral. Limpeza em erro com `musica_destruir`.
- Problemas: o teste grava em `build/m10_teste.txt`, então foi preciso criar a pasta `build`. A linha do gcc da demonstração precisou incluir `src/fila.c`, porque o player passou a usar a fila na M09.
- Verificação: `test_m10` passou, o teste próprio passou, a demonstração salvou e recarregou em duas execuções, e os testes das missões anteriores continuam passando.
---

## Missão M11 — Integração Final do MiniPlayer

**Data:** 09/12/2026.

### Integrantes e papéis

- Luiza dos Santos Costa.
- Rafaelly Barreto dos Anjos.

Ambas participaram da programação, dos testes e da elaboração da documentação técnica, mantendo a organização colaborativa da dupla.

### Objetivo

Integrar todas as funcionalidades desenvolvidas nas missões M01 a M10 em uma aplicação executável e interativa, permitindo que o usuário gerencie uma biblioteca de músicas, realize reproduções simuladas, utilize o histórico e a fila de reprodução e salve ou carregue os dados por meio de arquivos.

Além disso, buscamos verificar a integração entre os TADs, a preservação dos contratos anteriores e o gerenciamento adequado da memória.

### O que implementamos

- Atualização do arquivo `src/main.c`.
- Implementação de um menu interativo no terminal.
- Cadastro de músicas.
- Listagem da biblioteca.
- Busca de músicas por identificador.
- Reprodução simulada de músicas.
- Consulta da música atual.
- Inserção de músicas na fila de reprodução.
- Consulta da próxima música da fila.
- Reprodução da próxima música.
- Navegação para a música anterior.
- Avanço no histórico de reprodução.
- Salvamento da biblioteca em arquivo.
- Carregamento da biblioteca a partir de arquivo.
- Validação das entradas fornecidas pelo usuário.
- Tratamento de arquivos inexistentes e inválidos.
- Preservação da sessão em caso de falha no carregamento.
- Atualização do Makefile principal.
- Implementação de um teste próprio de caso limite.
- Execução dos testes de integração e regressão.
- Execução dos testes com sanitizadores.
- Atualização da documentação técnica.

### Decisões técnicas e justificativas

#### Integração dos módulos

Decidimos concentrar a interação com o usuário no arquivo `src/main.c`, mantendo as funcionalidades específicas nos respectivos módulos.

A aplicação utiliza as interfaces públicas dos TADs Música, LSE, Pilha, Fila, Player e Persistência, sem acessar diretamente suas representações internas.

Essa abordagem preserva o encapsulamento, evita a duplicação de código e facilita a manutenção do sistema.

#### Organização do menu

O menu foi desenvolvido utilizando uma estrutura de repetição responsável por manter a aplicação em funcionamento até que o usuário escolha a opção de encerramento.

As operações são selecionadas por meio de uma estrutura `switch`, permitindo organizar as funcionalidades de maneira clara e independente.

As entradas são recebidas utilizando funções auxiliares de leitura, com verificações de tamanho e conversão numérica.

#### Propriedade das músicas

Mantivemos a biblioteca como única proprietária das músicas cadastradas.

O player, o histórico, o avanço e a fila armazenam apenas referências emprestadas para essas músicas.

Essa decisão evita a criação de cópias desnecessárias e reduz o risco de liberação duplicada de memória.

#### Carregamento seguro da biblioteca

Uma decisão importante foi não destruir imediatamente a biblioteca existente quando o usuário solicita o carregamento de um arquivo.

O carregamento segue a seguinte sequência:

1. Tentar carregar uma nova biblioteca.
2. Verificar se o carregamento foi bem-sucedido.
3. Criar um novo player.
4. Verificar se o novo player foi criado corretamente.
5. Destruir o player anterior.
6. Destruir a biblioteca anterior.
7. Substituir as estruturas antigas pelas novas.

Caso o carregamento ou a criação do novo player falhe, os recursos temporários são liberados quando necessário e a sessão anterior permanece preservada.

Essa estratégia evita a perda da biblioteca e das informações de reprodução em caso de erro.

#### Encerramento seguro da aplicação

Ao encerrar a aplicação, o player é destruído antes da biblioteca.

Essa ordem é necessária porque o player mantém referências para músicas pertencentes à biblioteca.

Após a destruição do player, a biblioteca é destruída utilizando o callback `musica_destruir`, responsável pela liberação das músicas.

### Problemas encontrados e soluções

#### Problema 1 — Compilação da aplicação integrada

O Makefile principal precisava incluir todos os módulos utilizados pela aplicação.

A solução foi atualizar as dependências do executável para incluir:

- `src/main.c`
- `src/miniplayer.c`
- `src/musica.c`
- `src/lse.c`
- `src/pilha.c`
- `src/fila.c`
- `src/player.c`
- `src/persistencia.c`

Após essa atualização, a aplicação foi compilada e executada com sucesso.

#### Problema 2 — Preservação da sessão durante falhas

Identificamos a necessidade de impedir que um arquivo inválido ou inexistente provocasse a perda das músicas já cadastradas.

A solução foi realizar o carregamento em uma estrutura temporária, substituindo a biblioteca atual somente após a conclusão bem-sucedida da operação.

O comportamento foi validado por meio de testes manuais com arquivos inválidos e inexistentes.

#### Problema 3 — Execução dos sanitizadores

Durante a primeira tentativa de execução dos sanitizadores, ocorreram erros de ligação relacionados às bibliotecas `libasan` e `libubsan` no ambiente de compilação.

A execução inicial não pôde ser concluída.

Posteriormente, a execução dos testes com sanitizadores foi realizada com sucesso, conforme o resultado informado durante a validação da missão.

### Evidências de testes

#### Compilação da aplicação

Comando utilizado:

`make -B all`

Resultado: compilação concluída com sucesso.

Comando de execução no PowerShell:

`.\build\miniplayer.exe`

Resultado: aplicação iniciada corretamente, apresentando o menu interativo.

#### Teste incremental da M11

Arquivo:

`missoes/M11/test_m11.c`

Comando utilizado:

`make -B -f missoes/M11/Makefile.incremental test_m11`

Resultado registrado:

`M11: integracao aprovada`

#### Teste próprio de caso limite

Foi desenvolvido o arquivo:

`missoes/M11/test_proprio_m11.c`

O teste verifica o comportamento de um player recém-criado, sem músicas reproduzidas e sem elementos na fila ou nas pilhas de navegação.

Foram avaliados os seguintes cenários:

- Consulta da música atual inexistente.
- Consulta da próxima música em fila vazia.
- Tentativa de reprodução da próxima música em fila vazia.
- Tentativa de retornar sem histórico.
- Tentativa de avançar sem músicas disponíveis.
- Tentativa de reproduzir uma música nula.
- Tentativa de enfileirar uma música nula.
- Preservação do estado vazio após operações inválidas.
- Destruição do player.

Resultado registrado:

`M11: teste proprio de caso limite aprovado.`

### Testes de regressão

Foram executados os testes gerais e incrementais para verificar a compatibilidade das funcionalidades desenvolvidas nas missões anteriores.

Comandos utilizados:

`make -B test`

`make -B test_missoes`

Resultados:

| Missão | Funcionalidade | Resultado |
|---|---|---|
| M01 | TAD Música | Aprovado |
| M02 | Criação da LSE | Aprovado em execução anterior |
| M03 | Inserção e percurso | Aprovado |
| M04 | Busca e remoção | Aprovado |
| M05 | Inserção ordenada | Aprovado |
| M06 | TAD Pilha | Aprovado |
| M07 | Histórico e navegação | Aprovado |
| M08 | TAD Fila | Aprovado |
| M09 | Integração da fila | Aprovado |
| M10 | Persistência | Aprovado |
| M11 | Integração final | Aprovado |

Os resultados demonstraram que as funcionalidades verificadas pelos testes continuaram funcionando após a integração da aplicação.

### Demonstração prática da aplicação

Para verificar o funcionamento do sistema, foram cadastradas três músicas:

| ID | Título | Artista | Duração |
|---|---|---|---|
| 1 | Musica A | Avenged sevenfold | 180 segundos |
| 2 | Purple rain | Prince | 200 segundos |
| 3 | Consideration | Rihanna | 200 segundos |

Foram realizadas operações de reprodução, enfileiramento, consulta da próxima música, navegação pelo histórico e avanço.

A sequência permitiu verificar a independência entre a fila de reprodução e as pilhas de navegação.

Também foi verificado que a reprodução de uma música diferente invalida o avanço anteriormente disponível.

### Persistência em duas execuções

Na primeira execução da aplicação:

- Foram cadastradas três músicas.
- A biblioteca foi salva no arquivo `biblioteca_teste.txt`.
- A aplicação foi encerrada.

Na segunda execução:

- A aplicação foi iniciada novamente.
- O arquivo foi carregado.
- As três músicas foram recuperadas.
- Os dados e a ordem de armazenamento foram preservados.
- O player foi reiniciado sem música atual.

O teste demonstrou que a biblioteca pode ser recuperada após o encerramento da aplicação.

### Teste de arquivo inválido

Foi criado o arquivo `biblioteca_invalida.txt`, contendo informações incompatíveis com o formato esperado pelo módulo de persistência.

Com uma biblioteca válida carregada e uma música selecionada para reprodução, foi solicitado o carregamento do arquivo inválido.

A aplicação apresentou a mensagem:

`Erro ao carregar. Sessao atual preservada.`

Após a tentativa de carregamento, foi verificado que a música atual e a biblioteca permaneceram disponíveis.

Também foi realizada uma tentativa de carregamento de um arquivo inexistente, com preservação da biblioteca anterior.

### Sanitizadores

Foram utilizados os sanitizadores AddressSanitizer e UndefinedBehaviorSanitizer, destinados à identificação de problemas de acesso à memória e comportamentos indefinidos.

Comando previsto para a validação:

`make test_m11_san`

Resultado final informado: execução bem-sucedida.

A aprovação dos testes com sanitizadores complementa a validação funcional, embora não represente uma garantia absoluta de ausência de erros em todos os cenários possíveis.

### Aprendizados da missão

Durante a realização da M11, aprofundamos os conhecimentos relacionados a:

- Integração de múltiplos módulos em C.
- Desenvolvimento de aplicações interativas.
- Validação de entradas.
- Manipulação de arquivos.
- Persistência de dados.
- Composição de Tipos Abstratos de Dados.
- Encapsulamento.
- Gerenciamento de memória dinâmica.
- Propriedade e compartilhamento de referências.
- Tratamento de erros.
- Preservação do estado da aplicação.
- Testes de integração e regressão.
- Desenvolvimento de testes próprios.
- Utilização de sanitizadores.
- Organização de documentação técnica.
- Versionamento de projetos.

### Limitações conhecidas

A reprodução realizada pelo MiniPlayer é simulada, não envolvendo a execução de arquivos de áudio.

A busca por identificador retorna a primeira ocorrência correspondente quando existem músicas com IDs repetidos.

A persistência armazena a biblioteca de músicas, mas não mantém o histórico, o avanço, a fila ou a música atual entre diferentes execuções.

### Status

| Atividade | Situação |
|---|---|
| Integração dos módulos | Concluída |
| Menu interativo | Concluído |
| Cadastro e consulta de músicas | Concluídos |
| Reprodução simulada | Concluída |
| Histórico e avanço | Concluídos |
| Fila de reprodução | Concluída |
| Persistência em duas execuções | Aprovada |
| Preservação da sessão em caso de erro | Aprovada |
| Teste incremental M11 | Aprovado |
| Teste próprio de caso limite | Aprovado |
| Testes de regressão | Aprovados |
| Sanitizadores | Aprovados conforme resultado informado |
| Gerenciamento de memória | Implementado |
| Documentação técnica | Em finalização |
| Commit e envio ao GitHub | Pendente |
| Ensaio da M12 | Pendente |

### Próxima ação

Finalizar a documentação técnica da missão M11, revisar o checklist de entrega, realizar o commit e enviar os arquivos ao repositório compartilhado no GitHub.

Posteriormente, preparar a demonstração e a apresentação final da missão M12.