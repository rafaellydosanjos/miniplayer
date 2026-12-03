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
