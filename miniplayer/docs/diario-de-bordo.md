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
