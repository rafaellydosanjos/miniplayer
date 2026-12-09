# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.
# Contratos dos TADs

## 1. Objetivo

Este documento apresenta os contratos das funções dos Tipos Abstratos de Dados (TADs) utilizados nas missões M01 a M04 do projeto MiniPlayer.

Cada contrato especifica as pré-condições, pós-condições, valores de retorno, responsabilidades de memória, invariantes preservadas e testes associados.

Os contratos permitem estabelecer o comportamento esperado de cada operação, garantindo a consistência das estruturas e a separação das responsabilidades entre os módulos.

## 2. Invariantes da LSE

A Lista Simplesmente Encadeada (LSE) deve preservar as seguintes invariantes:

- `tamanho >= 0`.
- `tamanho == 0` se, e somente se, `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

Essas propriedades devem permanecer válidas após todas as operações que modificam a lista.

A estrutura interna `t_elem` permanece definida exclusivamente no arquivo `lse.c`, preservando o encapsulamento do TAD.

## 3. M01 — TAD Música

### 3.1. Função `musica_criar`

**Nome e assinatura:**

```c
t_musica *musica_criar(int id, const char *titulo,
                       const char *artista, int duracao);
```

**Pré-condições:**

- Os parâmetros `titulo` e `artista` devem apontar para strings válidas.
- Os dados informados devem ser compatíveis com os campos da estrutura `t_musica`.
- Deve existir memória disponível para a alocação da estrutura.

**Pós-condições:**

- Uma nova estrutura de música é alocada e inicializada.
- Os campos `id`, `titulo`, `artista` e `duracao` recebem os valores informados.
- Os textos são armazenados respeitando a capacidade dos vetores da estrutura.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna um ponteiro válido para a música criada.
- Falha: retorna `NULL` quando a criação não pode ser concluída.

**Quem aloca/libera a memória:**

- A função `musica_criar` aloca dinamicamente a memória da música.
- O chamador assume a responsabilidade pela estrutura criada.
- A liberação deve ser realizada posteriormente por `musica_destruir`.

**Invariantes preservadas:**

- A estrutura criada possui seus campos inicializados.
- Os textos permanecem dentro dos limites de armazenamento.
- A operação não altera a estrutura da LSE.

**Testes associados:**

- M01 — Teste de criação de música.
- M01 — Verificação dos campos inicializados.
- M01 — Teste de gerenciamento de memória.
- Arquivo `tests/test_musica.c`.

### 3.2. Função `musica_destruir`

**Nome e assinatura:**

```c
void musica_destruir(void *carga);
```

**Pré-condições:**

- O parâmetro deve ser `NULL` ou apontar para uma estrutura de música alocada dinamicamente e ainda não liberada.

**Pós-condições:**

- A memória pertencente à estrutura da música é liberada.
- A estrutura deixa de estar disponível para utilização.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).

**Quem aloca/libera a memória:**

- A função `musica_destruir` libera a memória da música.
- O chamador não deve acessar a estrutura após sua liberação.

**Invariantes preservadas:**

- A operação não modifica o encadeamento da LSE.
- O gerenciamento de memória permanece separado das operações da lista.

**Testes associados:**

- M01 — Teste de destruição de música.
- M01 — Verificação do ciclo de vida da estrutura.
- Arquivo `tests/test_musica.c`.

## 4. M02 — Criação da Lista Simplesmente Encadeada

### 4.1. Função `lse_criar`

**Nome e assinatura:**

```c
t_lse *lse_criar(void);
```

**Pré-condições:**

- Nenhuma condição específica é exigida.
- A alocação depende da disponibilidade de memória.

**Pós-condições:**

- Uma estrutura de controle da lista é criada.
- O campo `inicio` é inicializado com `NULL`.
- O campo `tamanho` é inicializado com `0`.
- A lista encontra-se vazia.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna um ponteiro válido para a lista.
- Falha: retorna `NULL` quando `malloc` não consegue alocar memória.

**Quem aloca/libera a memória:**

- `lse_criar` aloca a estrutura de controle utilizando `malloc`.
- A memória deve ser liberada posteriormente por `lse_destruir`.

**Invariantes preservadas:**

- `tamanho >= 0`.
- `tamanho == 0` e `inicio == NULL`.
- A lista não possui nós.
- Não existem ciclos.

**Testes associados:**

- M02 — Criação da lista vazia.
- M02 — Verificação do tamanho inicial.
- M02 — Verificação do primeiro elemento.
- Teste incremental `test_m02`.

## 5. M03 — Consultas, Inserção no Início, Percurso e Destruição

### 5.1. Função `lse_tamanho`

**Nome e assinatura:**

```c
int lse_tamanho(const t_lse *l);
```

**Pré-condições:**

- O parâmetro pode apontar para uma lista válida ou ser `NULL`.

**Pós-condições:**

- A quantidade de elementos é consultada.
- Nenhuma alteração é realizada na lista.

**Valor de retorno em sucesso/falha:**

- Lista válida: retorna a quantidade de nós armazenados.
- Lista vazia: retorna `0`.
- Lista `NULL`: retorna `0`.

**Quem aloca/libera a memória:**

- Não realiza alocação ou liberação de memória.

**Invariantes preservadas:**

- Todas as invariantes da LSE permanecem inalteradas.
- O tamanho e os encadeamentos não são modificados.

**Testes associados:**

- M02 — Consulta do tamanho da lista vazia.
- M03 — Verificação do tamanho após inserções.
- M03 — Consulta com lista `NULL`.
- M04 — Verificação do tamanho após inserções e remoções.

### 5.2. Função `lse_primeiro`

**Nome e assinatura:**

```c
void *lse_primeiro(const t_lse *l);
```

**Pré-condições:**

- O parâmetro pode apontar para uma lista válida ou ser `NULL`.

**Pós-condições:**

- A carga do primeiro nó é consultada.
- A estrutura da lista permanece inalterada.

**Valor de retorno em sucesso/falha:**

- Lista não vazia: retorna o ponteiro armazenado no primeiro nó.
- Lista vazia ou `NULL`: retorna `NULL`.
- Caso a carga do primeiro nó seja `NULL`, o retorno também será `NULL`.

**Quem aloca/libera a memória:**

- Não realiza alocação ou liberação.
- A carga permanece sob responsabilidade do chamador.

**Invariantes preservadas:**

- O campo `inicio` não é modificado.
- O tamanho permanece inalterado.
- Os encadeamentos são preservados.

**Testes associados:**

- M02 — Consulta do primeiro elemento da lista vazia.
- M03 — Verificação do primeiro elemento após inserções.
- M03 — Verificação da lista vazia.

### 5.3. Função `lse_inserir_inicio`

**Nome e assinatura:**

```c
int lse_inserir_inicio(t_lse *l, void *c);
```

**Pré-condições:**

- A lista deve ser válida.
- A carga pode ser `NULL`.
- Deve existir memória disponível para a criação do novo nó.

**Pós-condições:**

- Um novo nó é inserido no início da lista.
- O novo nó passa a apontar para o antigo primeiro elemento.
- O campo `inicio` passa a apontar para o novo nó.
- O tamanho da lista aumenta em uma unidade.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando a lista é `NULL` ou quando a alocação falha.

**Quem aloca/libera a memória:**

- A função aloca um novo nó utilizando `malloc`.
- A carga não é copiada nem alocada pela função.
- O nó será liberado por uma operação de remoção ou destruição.
- A responsabilidade pela carga permanece com o chamador.

**Invariantes preservadas:**

- `tamanho >= 0`.
- O tamanho corresponde à quantidade de nós.
- O último nó continua apontando para `NULL`.
- A lista permanece sem ciclos.

**Testes associados:**

- M03 — Inserção em lista vazia.
- M03 — Inserções sucessivas.
- M03 — Verificação da ordem inversa de inserção.
- M03 — Inserção de diferentes tipos de carga.
- M03 — Inserção de carga `NULL`.
- M03 — Inserção com lista `NULL`.

### 5.4. Função `lse_percorrer`

**Nome e assinatura:**

```c
void lse_percorrer(const t_lse *l, t_lse_visitar visitar);
```

**Pré-condições:**

- A lista pode ser válida ou `NULL`.
- O callback `visitar` pode ser válido ou `NULL`.
- Quando fornecido, o callback deve ser compatível com as cargas armazenadas.

**Pós-condições:**

- Cada nó da lista é visitado uma vez, seguindo a ordem do encadeamento.
- O callback recebe a carga de cada nó.
- Caso a lista ou o callback seja `NULL`, nenhuma visita é realizada.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).

**Quem aloca/libera a memória:**

- A função não aloca nem libera memória.
- O callback não deve alterar o encadeamento da lista durante o percurso.

**Invariantes preservadas:**

- O tamanho permanece inalterado.
- O ponteiro `inicio` permanece inalterado.
- A ordem dos nós é preservada.
- A lista continua sem ciclos.

**Testes associados:**

- M03 — Percurso de lista vazia.
- M03 — Verificação da ordem dos elementos.
- M03 — Contagem de visitas.
- M03 — Percurso com callback `NULL`.
- M03 — Percurso com lista `NULL`.
- M03 — Percurso de cargas genéricas.
- M04 — Verificação da ordem após inserções e remoções.

### 5.5. Função `lse_destruir`

**Nome e assinatura:**

```c
void lse_destruir(t_lse *l, void (*destruir)(void *));
```

**Pré-condições:**

- A lista pode ser válida ou `NULL`.
- O callback destrutor pode ser fornecido ou ser `NULL`.
- Quando fornecido, deve ser apropriado para as cargas armazenadas.

**Pós-condições:**

- Todos os nós da lista são liberados.
- A estrutura de controle da lista é liberada.
- Quando o callback é fornecido, ele é chamado para cada carga antes da liberação do respectivo nó.
- A lista deixa de existir após sua destruição.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).
- Caso a lista seja `NULL`, a função encerra sem realizar operações.

**Quem aloca/libera a memória:**

- A função libera todos os nós utilizando `free`.
- A função libera a estrutura de controle da lista.
- As cargas são liberadas somente por meio do callback fornecido.
- Quando o callback é `NULL`, as cargas não são liberadas pela lista.

**Invariantes preservadas:**

- Durante a destruição, o próximo nó é identificado antes da liberação do nó atual.
- Após a destruição, a lista deixa de existir e não deve mais ser acessada.

**Testes associados:**

- M02 — Destruição da lista vazia.
- M03 — Destruição de lista com elementos.
- M03 — Destruição sem callback.
- M03 — Destruição com callback.
- M03 — Verificação de quatro chamadas ao destrutor.
- M04 — Destruição após inserções e remoções.

## 6. M04 — Inserção no Fim, Busca e Remoção

### 6.1. Função `lse_inserir_fim`

**Nome e assinatura:**

```c
int lse_inserir_fim(t_lse *l, void *c);
```

**Pré-condições:**

- A lista deve ser válida.
- Deve existir memória disponível para o novo nó.
- A carga pode ser `NULL`.

**Pós-condições:**

- Um novo nó é inserido no final da lista.
- O novo nó aponta para `NULL`.
- Os elementos anteriores mantêm sua ordem.
- O tamanho aumenta em uma unidade.
- Se a lista estiver vazia, o novo nó passa a ser o primeiro.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando a lista é `NULL` ou a alocação falha.

**Quem aloca/libera a memória:**

- A função aloca um novo nó com `malloc`.
- A carga é armazenada por referência, sem cópia.
- O nó será liberado por remoção ou destruição.
- O chamador permanece responsável pela carga.

**Invariantes preservadas:**

- O tamanho corresponde à quantidade de nós.
- O último nó aponta para `NULL`.
- A lista permanece sem ciclos.
- A ordem dos elementos anteriores é preservada.

**Testes associados:**

- M04 — Inserção no fim de lista vazia.
- M04 — Inserções sucessivas no fim.
- M04 — Verificação da ordem dos elementos.
- M04 — Inserção com lista `NULL`.
- M04 — Reinserção após remoções.

### 6.2. Função `lse_buscar`

**Nome e assinatura:**

```c
void *lse_buscar(const t_lse *l, const void *ch,
                 t_comparador cmp);
```

**Pré-condições:**

- A lista pode ser válida ou `NULL`.
- O comparador deve ser válido para que a busca seja realizada.
- A chave deve ser compatível com a função comparadora.
- As cargas examinadas devem ser compatíveis com o comparador.

**Pós-condições:**

- A lista é percorrida até encontrar a primeira carga correspondente à chave.
- A correspondência ocorre quando o comparador retorna `0`.
- A lista permanece inalterada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna o ponteiro para a primeira carga correspondente.
- Chave inexistente: retorna `NULL`.
- Lista ou comparador `NULL`: retorna `NULL`.

**Quem aloca/libera a memória:**

- Não realiza alocação nem liberação de memória.
- A carga encontrada permanece pertencendo ao chamador.

**Invariantes preservadas:**

- O tamanho permanece inalterado.
- Nenhum nó é inserido ou removido.
- O encadeamento e a ordem dos elementos são preservados.

**Testes associados:**

- M04 — Busca do primeiro elemento.
- M04 — Busca de elemento intermediário.
- M04 — Busca do último elemento.
- M04 — Busca de chave inexistente.
- M04 — Busca em lista vazia.
- M04 — Busca de música por identificador.
- M04 — Busca com lista `NULL`.

### 6.3. Função `lse_remover`

**Nome e assinatura:**

```c
void *lse_remover(t_lse *l, const void *ch,
                  t_comparador cmp);
```

**Pré-condições:**

- A lista pode ser válida ou `NULL`.
- O comparador deve ser válido para realizar a remoção.
- A chave e as cargas examinadas devem ser compatíveis com o comparador.

**Pós-condições:**

- A primeira ocorrência correspondente à chave é removida.
- Os ponteiros são ajustados para manter o encadeamento.
- O tamanho diminui em uma unidade quando ocorre remoção.
- Caso a chave não seja encontrada, a lista permanece inalterada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna a carga do nó removido.
- Chave inexistente: retorna `NULL`.
- Lista ou comparador `NULL`: retorna `NULL`.

**Quem aloca/libera a memória:**

- A função libera somente o nó removido.
- A carga não é liberada.
- O chamador recebe o ponteiro da carga e permanece responsável por sua memória.

**Invariantes preservadas:**

- O tamanho corresponde à quantidade de nós restantes.
- O último nó continua apontando para `NULL`.
- A lista permanece sem ciclos.
- A ordem relativa dos elementos restantes é preservada.
- Quando o último elemento é removido, `inicio` passa a ser `NULL` e `tamanho` passa a ser `0`.

**Testes associados:**

- M04 — Remoção de elemento intermediário.
- M04 — Remoção do último elemento.
- M04 — Remoção do primeiro elemento.
- M04 — Remoção do único elemento.
- M04 — Remoção de chave inexistente.
- M04 — Remoção com elementos duplicados.
- M04 — Remoção de música por identificador.
- M04 — Remoção com lista ou comparador `NULL`.

### 6.4. Função `lse_remover_inicio`

**Nome e assinatura:**

```c
void *lse_remover_inicio(t_lse *l);
```

**Pré-condições:**

- A lista pode ser válida ou `NULL`.

**Pós-condições:**

- Quando a lista contém elementos, o primeiro nó é removido.
- O campo `inicio` passa a apontar para o próximo nó.
- O tamanho diminui em uma unidade.
- Quando a lista está vazia, nenhuma alteração é realizada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna a carga do primeiro nó removido.
- Lista vazia ou `NULL`: retorna `NULL`.

**Quem aloca/libera a memória:**

- A função libera somente o primeiro nó.
- A carga não é liberada.
- O chamador permanece responsável pela carga retornada.

**Invariantes preservadas:**

- `tamanho >= 0`.
- O tamanho corresponde à quantidade de nós restantes.
- O último nó continua apontando para `NULL`.
- A lista permanece sem ciclos.
- Ao remover o único elemento, `inicio == NULL` e `tamanho == 0`.

**Testes associados:**

- M04 — Remoção no início de lista vazia.
- M04 — Remoções sucessivas.
- M04 — Verificação da ordem das cargas retornadas.
- M04 — Remoção do último elemento.
- M04 — Remoção com lista `NULL`.

## 7. Considerações sobre gerenciamento de memória

A implementação da LSE utiliza alocação dinâmica para a estrutura de controle e para os nós.

As funções de inserção alocam novos nós, enquanto as funções de remoção liberam somente os nós retirados da lista.

A função `lse_destruir` libera os nós restantes e a estrutura de controle. A liberação das cargas depende do callback fornecido pelo chamador.

Como a lista utiliza ponteiros genéricos, ela não possui conhecimento sobre o tipo ou a origem da memória de cada carga.

Essa organização permite reutilizar a LSE com diferentes tipos de dados e mantém explícita a responsabilidade pelo gerenciamento de memória.

## 8. Relação entre contratos e testes

Os testes incrementais verificam os comportamentos estabelecidos pelos contratos das funções.

Na M01, são avaliadas a criação e a destruição das músicas.

Na M02, são verificadas a criação e as consultas da lista vazia.

Na M03, são avaliados o encadeamento no início, o percurso, as cargas genéricas e a destruição com callback.

Na M04, são avaliadas a inserção no fim, a busca por comparador, a remoção por chave e a remoção no início.

Os contratos apresentados correspondem às operações implementadas e utilizadas nas missões M01 a M04.
## M05 — Inserção ordenada na LSE

### Função `lse_inserir_ordenado`

**Nome e assinatura:**

```c
int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp);
```

**Pré-condições:**

- A lista deve ser válida.
- A função comparadora `cmp` deve ser válida.
- A lista deve estar previamente ordenada segundo o critério do comparador.
- As cargas armazenadas e a nova carga devem ser compatíveis com o comparador.
- Deve existir memória disponível para a alocação do novo nó.

**Pós-condições:**

- Um novo nó é inserido na posição correspondente ao critério de ordenação.
- A lista permanece ordenada após a inserção.
- Quando existem elementos com chaves iguais, o novo elemento é inserido depois dos elementos equivalentes.
- O tamanho aumenta em uma unidade.
- Em caso de falha, a lista permanece inalterada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando a lista ou o comparador é `NULL`, ou quando ocorre falha de alocação.

**Quem aloca/libera a memória:**

- A função aloca um novo nó utilizando `malloc`.
- A carga é armazenada por referência, sem realizar cópias.
- O nó será liberado posteriormente por uma operação de remoção ou destruição.
- A responsabilidade pela carga permanece com o chamador.

**Invariantes preservadas:**

- `tamanho >= 0`.
- O tamanho corresponde à quantidade de nós alcançáveis.
- O último nó aponta para `NULL`.
- A lista permanece sem ciclos.
- A ordenação dos elementos é preservada.
- A ordem relativa dos elementos com chaves iguais é preservada.

**Testes associados:**

- M05 — Inserção ordenada em lista vazia.
- M05 — Inserção no início, meio e fim.
- M05 — Ordenação de números inteiros.
- M05 — Estabilidade de músicas com identificadores iguais.
- M05 — Inserção com lista ou comparador `NULL`.
- M05 — Preservação da lista após argumentos inválidos.
- M05 — Reinserção após remoção.
- Arquivo `missoes/M05/test_m05.c`.

## M06 — TAD Pilha

O TAD Pilha utiliza a LSE por composição, seguindo a política LIFO (Last In, First Out). Sua representação interna permanece privada no arquivo `src/pilha.c`.

### Função `pilha_criar`

**Nome e assinatura:**

```c
t_pilha *pilha_criar(void);
```

**Pré-condições:**

- Nenhum argumento é necessário.
- Deve existir memória disponível para a criação da pilha e da lista interna.

**Pós-condições:**

- Uma nova estrutura de controle da pilha é criada.
- Uma LSE vazia é criada e associada à pilha.
- A pilha encontra-se inicialmente vazia.
- Em caso de falha na criação da lista interna, a memória da pilha é liberada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna um ponteiro válido para a pilha criada.
- Falha: retorna `NULL`.

**Quem aloca/libera a memória:**

- A função aloca a estrutura de controle da pilha utilizando `malloc`.
- A lista interna é alocada por `lse_criar`.
- Ambas as estruturas devem ser liberadas posteriormente por `pilha_destruir`.

**Invariantes preservadas:**

- A pilha possui uma lista interna válida.
- A lista interna encontra-se inicialmente vazia.
- Cada pilha possui sua própria lista, independente das demais instâncias.

**Testes associados:**

- M06 — Criação da pilha vazia.
- M06 — Criação de pilhas independentes.
- Arquivo `missoes/M06/test_m06.c`.

### Função `pilha_empilhar`

**Nome e assinatura:**

```c
int pilha_empilhar(t_pilha *p, void *c);
```

**Pré-condições:**

- A pilha deve ser válida.
- Deve existir memória disponível para a criação do novo nó.
- A carga deve permanecer válida enquanto estiver sendo utilizada.

**Pós-condições:**

- A carga é inserida no início da lista interna.
- O elemento inserido passa a ocupar o topo da pilha.
- Os elementos anteriores mantêm sua ordem relativa.
- Em caso de falha, a pilha permanece inalterada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando a pilha é `NULL` ou quando ocorre falha de alocação.

**Quem aloca/libera a memória:**

- A alocação do novo nó é realizada pela função `lse_inserir_inicio`.
- A carga não é copiada nem alocada pela pilha.
- O nó será liberado durante o desempilhamento ou a destruição.
- A responsabilidade pela carga permanece com o chamador.

**Invariantes preservadas:**

- A política LIFO é preservada.
- O último elemento inserido ocupa o topo.
- As invariantes estruturais da lista interna são mantidas.
- O encapsulamento da LSE é preservado.

**Testes associados:**

- M06 — Empilhamento de elementos.
- M06 — Verificação da política LIFO.
- M06 — Empilhamento com pilha `NULL`.
- M06 — Independência entre pilhas.
- M06 — Intercalação de empilhamentos e desempilhamentos.

### Função `pilha_desempilhar`

**Nome e assinatura:**

```c
void *pilha_desempilhar(t_pilha *p);
```

**Pré-condições:**

- A pilha pode ser válida ou `NULL`.

**Pós-condições:**

- Quando existem elementos, a carga do topo é removida da pilha.
- O elemento imediatamente anterior passa a ocupar o topo.
- Quando a pilha está vazia ou é `NULL`, nenhuma alteração é realizada.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna o ponteiro para a carga removida.
- Pilha vazia ou `NULL`: retorna `NULL`.
- Quando a carga removida é `NULL`, o retorno também será `NULL`.

**Quem aloca/libera a memória:**

- A função utiliza `lse_remover_inicio`, responsável pela liberação do nó removido.
- A carga não é liberada.
- O chamador permanece responsável pela memória da carga retornada.

**Invariantes preservadas:**

- A política LIFO é preservada.
- O último elemento inserido é o primeiro removido.
- A ordem relativa dos elementos restantes é mantida.
- As invariantes da lista interna são preservadas.

**Testes associados:**

- M06 — Desempilhamento segundo a política LIFO.
- M06 — Desempilhamento de pilha vazia.
- M06 — Desempilhamento com pilha `NULL`.
- M06 — Remoção de todos os elementos.
- M06 — Intercalação de empilhamentos e desempilhamentos.

### Função `pilha_topo`

**Nome e assinatura:**

```c
void *pilha_topo(const t_pilha *p);
```

**Pré-condições:**

- A pilha pode ser válida ou `NULL`.

**Pós-condições:**

- A carga do topo da pilha é consultada.
- Nenhum elemento é removido.
- A estrutura permanece inalterada.

**Valor de retorno em sucesso/falha:**

- Pilha não vazia: retorna o ponteiro para a carga do topo.
- Pilha vazia ou `NULL`: retorna `NULL`.
- Quando a carga do topo é `NULL`, o retorno também será `NULL`.

**Quem aloca/libera a memória:**

- Não realiza alocação nem liberação de memória.
- A consulta é realizada por meio da função `lse_primeiro`.
- A carga permanece sob responsabilidade do chamador.

**Invariantes preservadas:**

- A quantidade de elementos permanece inalterada.
- A ordem dos elementos é preservada.
- O topo não é modificado pela consulta.
- As invariantes da lista interna permanecem válidas.

**Testes associados:**

- M06 — Consulta do topo após empilhamentos.
- M06 — Consulta do topo após desempilhamentos.
- M06 — Consulta do topo de pilha vazia.
- M06 — Consulta com pilha `NULL`.
- M06 — Verificação do topo durante operações intercaladas.

### Função `pilha_destruir`

**Nome e assinatura:**

```c
void pilha_destruir(t_pilha *p, void (*d)(void *));
```

**Pré-condições:**

- A pilha pode ser válida ou `NULL`.
- O callback destrutor pode ser válido ou `NULL`.
- Quando fornecido, o callback deve ser apropriado para as cargas armazenadas.

**Pós-condições:**

- Todos os nós da lista interna são liberados.
- A estrutura de controle da lista interna é liberada.
- A estrutura de controle da pilha é liberada.
- Quando fornecido, o callback é utilizado para destruir as cargas restantes.
- Quando a pilha é `NULL`, nenhuma operação é realizada.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).

**Quem aloca/libera a memória:**

- A função `lse_destruir` libera a lista interna e seus nós.
- A função `pilha_destruir` libera a estrutura de controle da pilha utilizando `free`.
- As cargas são liberadas somente quando um callback apropriado é fornecido.
- Quando o callback é `NULL`, as cargas permanecem sob responsabilidade do chamador.

**Invariantes preservadas:**

- A destruição respeita a separação de responsabilidades entre a pilha e a LSE.
- Os recursos internos são liberados sem acesso direto aos nós da lista pelo módulo pilha.
- Após a destruição, a pilha deixa de existir e não deve mais ser acessada.

**Testes associados:**

- M06 — Destruição de pilha vazia.
- M06 — Destruição de pilha com elementos.
- M06 — Verificação da propriedade das cargas.
- M06 — Destruição com e sem callback.
- M06 — Destruição com pilha `NULL`.

### Considerações sobre a M06

A implementação da pilha reutiliza exclusivamente as operações públicas da LSE, evitando a duplicação das estruturas de nós e das operações de gerenciamento de memória.

A LSE permite armazenar cargas `NULL`. Entretanto, como as funções `pilha_topo` e `pilha_desempilhar` também retornam `NULL` quando a pilha está vazia, existe uma ambiguidade nesse caso.

Os testes incrementais das missões M05 e M06 foram executados com sucesso. Também foram realizados testes de regressão das missões M03 e M04, verificando que as funcionalidades anteriores continuaram funcionando após as alterações.


## M07 — Contratos do player

- `player_criar()`: inicia sem música atual e com duas pilhas vazias. Devolve NULL em falha e libera o que já tiver sido alocado.
- `player_reproduzir(p, m)`: devolve 1 no sucesso e 0 em erro. Rejeita `p` ou `m` NULL. Se `m` é a mesma referência da atual, é sucesso sem alteração (o avanço é preservado). Caso contrário, empilha a atual no histórico (a primeira reprodução não empilha NULL), seleciona `m` e esvazia o avanço.
- `player_anterior(p)`: devolve 0 sem alteração se `p` é NULL, se não há música atual ou se o histórico está vazio. Senão, move a atual para o avanço, recupera o topo do histórico e devolve 1.
- `player_avancar(p)`: operação simétrica, usando o avanço como origem e o histórico como destino.
- `player_atual(p)`: devolve a referência atual, ou NULL se não houver música ou se `p` for NULL.
- `player_destruir(p)`: libera as duas pilhas e o controlador, nunca as músicas. Aceita NULL.

Falha de empilhamento: se empilhar falhar, o estado anterior fica intacto. Por isso a transferência consulta o topo antes de remover e só remove depois que a inserção deu certo.

Invariantes: nunca há NULL nas pilhas; a mesma música pode aparecer em posições diferentes do histórico (reproduzir A, B, A deixa A e B no histórico).

## M08 — Contratos da fila

- `fila_criar()`: devolve NULL em falha e libera alocações parciais.
- `fila_enfileirar(f, c)`: devolve 1 no sucesso e 0 em falha, preservando o estado. Rejeita `f` NULL.
- `fila_desenfileirar(f)`: remove e devolve a carga da frente, sem liberá-la. Devolve NULL se a fila está vazia ou inválida.
- `fila_frente(f)`: devolve a carga da frente sem remover. Devolve NULL se vazia ou inválida.
- `fila_destruir(f, destruir_carga)`: aceita NULL. O callback opcional libera as cargas que ainda estiverem na fila.

Ambiguidade conhecida: a LSE aceita carga NULL, mas NULL também indica fila vazia. Por isso os testes da fila usam só cargas não nulas.

Contratos da LSE inalterados. Acrescentado apenas o invariante do ponteiro `fim`, descrito em arquitetura.md.
## M09 — Contratos da integração da fila de reprodução

Na missão M09, o TAD Player foi ampliado com a integração do TAD Fila, permitindo o gerenciamento de músicas programadas para reprodução posterior.

As operações desenvolvidas na M07 permanecem disponíveis, preservando os contratos de reprodução, histórico e avanço. A fila utiliza a política FIFO e mantém referências emprestadas para músicas pertencentes à biblioteca.

### Função `player_enfileirar`

**Nome e assinatura:**

```c
int player_enfileirar(t_player *p, t_musica *m);
```

**Pré-condições:**

- O parâmetro `p` deve apontar para um player válido.
- O parâmetro `m` deve apontar para uma música válida e não nula.
- A música deve permanecer válida enquanto estiver sendo referenciada pelo player.
- Deve existir memória disponível para a criação de um novo nó na fila.

**Pós-condições:**

- A referência da música é inserida no final da fila de reprodução.
- Os elementos anteriormente enfileirados mantêm sua ordem relativa.
- A música atual permanece inalterada.
- As pilhas de histórico e avanço permanecem inalteradas.
- Referências repetidas para uma mesma música são permitidas.
- Em caso de falha, o estado anterior permanece inalterado.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando o player ou a música é `NULL`, ou quando ocorre falha na inserção.

**Quem aloca/libera a memória:**

- A função utiliza `fila_enfileirar`, que delega a inserção à LSE.
- A alocação do novo nó é realizada pela lista interna da fila.
- A música não é copiada nem alocada novamente.
- O nó será liberado durante o consumo da fila ou a destruição do player.
- A responsabilidade pela memória da música permanece com a biblioteca ou seu proprietário.

**Invariantes preservadas:**

- A política FIFO é preservada.
- A fila não armazena referências nulas de músicas.
- A ordem relativa dos elementos anteriormente enfileirados é mantida.
- O histórico, o avanço e a música atual permanecem inalterados.
- O encapsulamento dos TADs é preservado.
- As invariantes estruturais da LSE permanecem válidas.

**Testes associados:**

- M09 — Enfileiramento de músicas distintas.
- M09 — Enfileiramento de referências duplicadas.
- M09 — Enfileiramento com player `NULL`.
- M09 — Enfileiramento de música `NULL`.
- M09 — Preservação da música atual após enfileiramento.
- M09 — Independência entre diferentes instâncias do player.
- Arquivo `missoes/M09/test_m09.c`.

**Complexidade:** O(1).

### Função `player_proxima`

**Nome e assinatura:**

```c
t_musica *player_proxima(const t_player *p);
```

**Pré-condições:**

- O parâmetro `p` pode apontar para um player válido ou ser `NULL`.
- As referências armazenadas na fila devem permanecer válidas.

**Pós-condições:**

- A referência da primeira música da fila é consultada.
- Nenhuma música é removida.
- A ordem e a quantidade de elementos da fila permanecem inalteradas.
- A música atual e as pilhas de navegação permanecem inalteradas.

**Valor de retorno em sucesso/falha:**

- Fila não vazia: retorna a referência da primeira música enfileirada.
- Fila vazia: retorna `NULL`.
- Player `NULL`: retorna `NULL`.

**Quem aloca/libera a memória:**

- A função não realiza alocação nem liberação de memória.
- A consulta é realizada por meio da função `fila_frente`.
- A referência retornada é emprestada.
- A propriedade da música permanece com a biblioteca ou seu proprietário.

**Invariantes preservadas:**

- A política FIFO permanece preservada.
- Nenhum elemento é inserido ou removido.
- A ordem da fila permanece inalterada.
- O histórico e o avanço não são modificados.
- A música atual permanece inalterada.

**Testes associados:**

- M09 — Consulta da próxima música em fila vazia.
- M09 — Consulta com player `NULL`.
- M09 — Consulta após enfileiramento.
- M09 — Consultas consecutivas sem remoção.
- M09 — Consulta após consumo de uma música.
- M09 — Preservação da fila durante a navegação.
- Arquivo `missoes/M09/test_m09.c`.

**Complexidade:** O(1).

### Função `player_proximo`

**Nome e assinatura:**

```c
int player_proximo(t_player *p);
```

**Pré-condições:**

- O parâmetro `p` deve apontar para um player válido para que a reprodução seja realizada.
- A fila deve possuir pelo menos uma referência válida de música.
- Quando necessário, deve existir memória disponível para inserir a música atual no histórico.

**Pós-condições:**

- A primeira música da fila é consultada antes de qualquer remoção.
- A música consultada é encaminhada à função `player_reproduzir`.
- Após o sucesso da reprodução, exatamente uma entrada é removida da frente da fila.
- A música reproduzida passa a ser a música atual.
- Quando existe uma música atual diferente da próxima, a música anterior é inserida no histórico e o avanço é esvaziado.
- Na primeira reprodução, nenhuma referência `NULL` é inserida no histórico.
- Quando a próxima música corresponde à mesma referência da música atual, uma entrada da fila é consumida sem alterar o histórico ou o avanço.
- Quando a fila está vazia ou a reprodução falha, o estado anterior permanece inalterado.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1` após reproduzir a música e consumir uma entrada da fila.
- Falha: retorna `0` quando o player é `NULL`, quando a fila está vazia ou quando a reprodução não pode ser concluída.

**Quem aloca/libera a memória:**

- A função pode realizar indiretamente a alocação de um nó no histórico por meio de `player_reproduzir`.
- A função `fila_desenfileirar` libera o nó correspondente à entrada consumida.
- Quando a música atual é substituída por uma referência diferente, os nós existentes na pilha de avanço são liberados.
- Nenhuma estrutura de música é liberada durante essas operações.
- A propriedade das músicas permanece com a biblioteca ou seu proprietário.

**Invariantes preservadas:**

- A política FIFO é preservada.
- A política LIFO das pilhas permanece preservada.
- Exatamente uma entrada é consumida em cada execução bem-sucedida.
- Nenhuma entrada é consumida quando a reprodução falha.
- As pilhas e a fila não armazenam referências nulas de músicas.
- A primeira reprodução não insere `NULL` no histórico.
- A reprodução da mesma referência não cria uma entrada adicional no histórico.
- As referências restantes na fila mantêm sua ordem relativa.
- O encapsulamento dos TADs permanece preservado.

**Testes associados:**

- M09 — Reprodução seguindo a ordem FIFO.
- M09 — Reprodução com fila vazia.
- M09 — Reprodução com player `NULL`.
- M09 — Primeira reprodução a partir da fila.
- M09 — Consumo de referências duplicadas.
- M09 — Integração com histórico e avanço.
- M09 — Invalidação do avanço após reprodução de uma música diferente.
- M09 — Preservação da fila durante seleção direta e navegação.
- Arquivo `missoes/M09/test_m09.c`.

**Complexidade:** O(k + 1), em que `k` representa a quantidade de entradas na pilha de avanço que precisam ser removidas. Quando não é necessário esvaziar o avanço, a operação apresenta complexidade O(1).

### Atualização da função `player_criar`

**Nome e assinatura:**

```c
t_player *player_criar(void);
```

**Pré-condições:**

- Nenhum argumento é necessário.
- Deve existir memória disponível para a criação do player, das duas pilhas e da fila.

**Pós-condições:**

- Uma nova estrutura de controle do player é criada.
- A música atual é inicializada com `NULL`.
- A pilha de histórico é criada vazia.
- A pilha de avanço é criada vazia.
- A fila de reprodução é criada vazia.
- Em caso de falha durante a criação, todos os recursos anteriormente alocados são liberados.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna um ponteiro válido para o player criado.
- Falha: retorna `NULL`.

**Quem aloca/libera a memória:**

- A função aloca a estrutura de controle do player utilizando `malloc`.
- As pilhas são alocadas por meio de `pilha_criar`.
- A fila é alocada por meio de `fila_criar`.
- Os recursos devem ser liberados posteriormente por `player_destruir`.
- Em caso de falha de criação, a própria função libera os recursos já alocados.

**Invariantes preservadas:**

- Um player criado com sucesso possui duas pilhas e uma fila válidas.
- Todas as estruturas encontram-se inicialmente vazias.
- Cada instância possui suas próprias estruturas de controle.
- Nenhuma música é alocada durante a criação do player.

**Testes associados:**

- M09 — Criação do player.
- M09 — Verificação da fila inicialmente vazia.
- M09 — Verificação da ausência de música atual.
- M09 — Criação de players independentes.
- M07 — Testes de regressão da criação do controlador.

**Complexidade:** O(1).

### Atualização da função `player_destruir`

**Nome e assinatura:**

```c
void player_destruir(t_player *p);
```

**Pré-condições:**

- O parâmetro pode apontar para um player válido, ainda não destruído, ou ser `NULL`.

**Pós-condições:**

- A pilha de histórico é destruída.
- A pilha de avanço é destruída.
- A fila de reprodução é destruída.
- A estrutura de controle do player é liberada.
- As músicas referenciadas não são destruídas.
- Quando o parâmetro é `NULL`, nenhuma operação é realizada.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).

**Quem aloca/libera a memória:**

- A função `pilha_destruir` libera as duas pilhas e seus respectivos nós.
- A função `fila_destruir` libera a fila e seus respectivos nós.
- A estrutura de controle do player é liberada utilizando `free`.
- As funções destrutoras recebem `NULL` como callback, impedindo a liberação das músicas referenciadas.
- A biblioteca permanece responsável pela destruição das músicas que possui.

**Invariantes preservadas:**

- A separação de responsabilidades entre as estruturas é mantida.
- As músicas não são liberadas pelo player.
- A destruição de uma instância não modifica outras instâncias independentes.
- Após a destruição, o player deixa de existir e não deve mais ser acessado.

**Testes associados:**

- M09 — Destruição do player após operações de reprodução.
- M09 — Destruição com músicas ainda enfileiradas.
- M09 — Preservação das músicas referenciadas.
- M09 — Independência entre instâncias.
- M09 — Demonstração com biblioteca de músicas.
- M07 — Testes de regressão da destruição do controlador.

**Complexidade:** O(h + a + q + 1), em que `h` representa a quantidade de entradas no histórico, `a` representa a quantidade de entradas no avanço e `q` representa a quantidade de entradas na fila.

### Preservação dos contratos da M07

As operações anteriormente implementadas mantêm seus contratos, com as seguintes garantias adicionais relacionadas à fila:

| Operação | Comportamento em relação à fila |
|---|---|
| `player_reproduzir` | Não insere nem remove elementos da fila. |
| `player_anterior` | Não consome elementos da fila. |
| `player_avancar` | Não consome elementos da fila. |
| `player_atual` | Não modifica a fila. |
| `player_criar` | Cria uma fila inicialmente vazia. |
| `player_destruir` | Libera a fila sem destruir as músicas. |

A seleção direta de uma música não remove suas ocorrências da fila. Portanto, uma mesma música pode estar sendo reproduzida e permanecer enfileirada para reprodução posterior.

### Tratamento de falhas e preservação do estado

A implementação da função `player_proximo` utiliza a seguinte ordem de operações:

1. Verificar a validade do player.
2. Consultar a primeira música da fila.
3. Verificar se existe uma música disponível.
4. Tentar reproduzir a música.
5. Remover a entrada da fila somente após o sucesso da reprodução.

Caso a inserção da música atual no histórico falhe por falta de memória, a função `player_reproduzir` retorna `0` antes de modificar a música atual ou esvaziar o avanço.

Consequentemente, `player_proximo` também retorna `0` sem remover a música enfileirada.

Essa ordem garante, conforme a implementação, a preservação do estado anterior em caso de falha de reprodução.

Os testes incrementais da M09 não simulam falhas de alocação. Portanto, essa garantia é fundamentada na análise da ordem das operações do código, e não em testes de injeção de falhas.

### Invariantes gerais do player na M09

- A música atual pode ser `NULL` quando nenhuma música foi reproduzida.
- O histórico e o avanço são estruturas independentes.
- A fila de reprodução é independente das pilhas de navegação.
- As pilhas seguem a política LIFO.
- A fila segue a política FIFO.
- As pilhas e a fila não armazenam referências nulas de músicas.
- Referências duplicadas são permitidas.
- As músicas são armazenadas por referência, sem transferência de propriedade.
- Nenhuma música é destruída pelo player.
- A fila é consumida somente após uma reprodução bem-sucedida por meio de `player_proximo`.
- As invariantes da LSE, incluindo a manutenção do ponteiro `fim`, permanecem preservadas.

### Validação dos contratos

Os contratos da M09 foram avaliados por meio do arquivo `missoes/M09/test_m09.c`, contemplando os cenários de integração e os casos de limite.

Também foram executados os testes de regressão das missões M01 a M08, verificando a compatibilidade das funcionalidades anteriores com a integração da fila.

A demonstração implementada no arquivo `missoes/M09/demo_m09.c` complementou os testes, utilizando uma biblioteca de músicas alocadas dinamicamente e verificando a manutenção da quantidade de músicas na biblioteca após a destruição do player.

Os testes das missões M01 a M09 e a demonstração foram executados com sucesso.

Não foram realizados testes específicos de injeção de falhas de alocação ou análise instrumental de vazamentos de memória.

A implementação preserva os contratos anteriores, o encapsulamento dos TADs, a independência das estruturas e a propriedade das músicas pela biblioteca.

## M10 — Contratos da persistência

- `biblioteca_salvar(biblioteca, caminho)`: devolve 1 se todas as escritas e o fechamento tiverem sucesso; 0 em erro. Argumentos NULL ou caminho vazio são inválidos. Não modifica a lista nem as músicas.
- `biblioteca_carregar(caminho)`: devolve uma nova lista proprietária das músicas, ou NULL em qualquer erro, inclusive arquivo inexistente. Arquivo vazio válido devolve lista vazia. Caminho NULL ou vazio é inválido.

Pré-condição de salvar: a biblioteca contém referências válidas a músicas, sem cargas NULL. Não há exigência de unicidade de IDs.

Regras do formato: título e artista com 1 a 79 bytes, sem `;`, CR, LF ou NUL. Inteiros dentro do intervalo de `int`, em decimal, com sinal opcional e sem espaços; a duração não pode ser negativa. Aceita LF, CRLF e última linha sem quebra. Rejeita linhas vazias, campos extras ou ausentes, números inválidos ou fora do intervalo, e linhas longas. Não trunca campos.

Garantias de erro:
- Salvar valida todos os registros antes de abrir o arquivo com `"w"`. Se algum registro for inválido, o arquivo anterior fica intacto.
- Um erro de E/S durante a escrita pode deixar um arquivo parcial. A substituição atômica é uma extensão opcional que não foi feita.
- Carregar, em qualquer erro, fecha o arquivo e destrói a lista parcial com `musica_destruir`. Se a inserção de uma música falhar, ela é destruída antes, porque ainda não pertencia à lista.

Limite conhecido: não é possível guardar título ou artista que contenham `;`.


## M11 — Contratos da aplicação integrada

### Objetivo

Na missão M11, os módulos desenvolvidos nas missões anteriores foram integrados em uma aplicação executável, com menu interativo, biblioteca de músicas, reprodução simulada, histórico, avanço, fila de reprodução e persistência.

Os contratos dos TADs desenvolvidos nas missões M01 a M10 permanecem válidos.

Esta seção apresenta os contratos das funções auxiliares implementadas em `src/main.c`, bem como as garantias de funcionamento da aplicação integrada.

### Função `ler_texto`

**Nome e assinatura:**

```c
static int ler_texto(const char *mensagem, char *texto, int tamanho);
```

**Pré-condições:**

- O parâmetro `mensagem` deve apontar para uma string válida.
- O parâmetro `texto` deve apontar para um buffer válido e gravável.
- O parâmetro `tamanho` deve representar a capacidade disponível no buffer e ser maior que 1.

**Pós-condições:**

- A mensagem de solicitação é apresentada ao usuário.
- A entrada textual é armazenada no buffer.
- Os caracteres de quebra de linha são removidos quando presentes.
- Entradas maiores que a capacidade disponível são rejeitadas.
- O restante de uma entrada excessivamente longa é descartado.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando a leitura não pode ser concluída ou a entrada excede o limite permitido.

**Quem aloca/libera a memória:**

- A função utiliza o buffer fornecido pelo chamador.
- Não realiza alocação dinâmica nem liberação de memória.

**Invariantes preservadas:**

- Os limites do buffer são respeitados.
- A função não modifica a biblioteca nem o player.
- Uma falha de leitura não insere elementos nas estruturas de dados.

**Testes associados:**

- M11 — Entrada de títulos e artistas.
- M11 — Entrada de caminhos de arquivos.
- M11 — Utilização do menu interativo.

### Função `ler_inteiro`

**Nome e assinatura:**

```c
static int ler_inteiro(const char *mensagem, int *valor);
```

**Pré-condições:**

- O parâmetro `mensagem` deve apontar para uma string válida.
- O parâmetro `valor` deve apontar para uma variável inteira válida e gravável.

**Pós-condições:**

- A entrada é recebida como texto.
- A conversão numérica é realizada utilizando `strtol`.
- São verificadas as condições de erro de conversão e os limites do tipo `int`.
- Em caso de conversão bem-sucedida, o resultado é armazenado em `valor`.
- A validação do significado do número, como ID positivo ou opção existente no menu, é responsabilidade da função chamadora.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna `1`.
- Falha: retorna `0` quando a leitura ou a conversão é rejeitada.

**Quem aloca/libera a memória:**

- Utiliza um buffer local de tamanho fixo.
- Não realiza alocação dinâmica.

**Invariantes preservadas:**

- O valor armazenado deve estar dentro dos limites do tipo `int`.
- A função não modifica diretamente as estruturas de dados.
- A propriedade das músicas permanece inalterada.

**Testes associados:**

- M11 — Seleção de opções do menu.
- M11 — Cadastro de identificadores e durações.
- M11 — Busca de músicas por identificador.

### Função `exibir_musica`

**Nome e assinatura:**

```c
static void exibir_musica(void *carga);
```

**Pré-condições:**

- O parâmetro pode ser `NULL` ou apontar para uma estrutura `t_musica` válida.
- Quando não nula, a carga deve ser compatível com o tipo `t_musica`.

**Pós-condições:**

- São apresentados o identificador, o título, o artista e a duração da música.
- Quando a carga é `NULL`, é apresentada uma mensagem informando a ausência de música.
- Os dados da música permanecem inalterados.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).

**Quem aloca/libera a memória:**

- Não realiza alocação nem liberação de memória.
- A música permanece sob propriedade da biblioteca.

**Invariantes preservadas:**

- A biblioteca não é modificada.
- A ordem dos elementos é preservada.
- O estado do player permanece inalterado.
- A consulta não transfere a propriedade da música.

**Testes associados:**

- M11 — Listagem da biblioteca.
- M11 — Consulta da música atual.
- M11 — Consulta da próxima música.
- M11 — Listagem após carregamento da biblioteca.

### Função `comparar_id`

**Nome e assinatura:**

```c
static int comparar_id(const void *carga, const void *chave);
```

**Pré-condições:**

- O parâmetro `carga` deve apontar para uma estrutura `t_musica` válida.
- O parâmetro `chave` deve apontar para um valor do tipo `int`.
- Ambos os ponteiros devem permanecer válidos durante a comparação.

**Pós-condições:**

- O identificador da música é comparado com a chave informada.
- Nenhum dos argumentos é modificado.

**Valor de retorno em sucesso/falha:**

- Retorna `0` quando os identificadores são iguais.
- Retorna `-1` quando o identificador da música é menor que a chave.
- Retorna `1` quando o identificador da música é maior que a chave.

O retorno representa o resultado da comparação, e não uma indicação de sucesso ou falha.

**Quem aloca/libera a memória:**

- Não realiza alocação nem liberação de memória.

**Invariantes preservadas:**

- Os dados das músicas permanecem inalterados.
- O encadeamento da lista não é modificado.
- A comparação não altera o estado do player.

**Testes associados:**

- M11 — Localização de músicas cadastradas.
- M11 — Seleção de músicas para reprodução.
- M11 — Seleção de músicas para enfileiramento.
- M04 — Testes de regressão da busca por comparador.

### Função `buscar_musica`

**Nome e assinatura:**

```c
static t_musica *buscar_musica(const t_lse *biblioteca);
```

**Pré-condições:**

- A biblioteca deve ser uma lista válida.
- As cargas armazenadas devem apontar para músicas válidas.
- O identificador deve ser informado pelo usuário.

**Pós-condições:**

- A biblioteca é consultada por meio de `lse_buscar`.
- Quando existe uma música correspondente ao identificador, sua referência é retornada.
- Quando existem identificadores repetidos, é retornada a primeira ocorrência encontrada.
- Nenhum elemento é removido ou modificado.

**Valor de retorno em sucesso/falha:**

- Sucesso: retorna uma referência válida para a música encontrada.
- Falha: retorna `NULL` quando a entrada é rejeitada ou a música não é encontrada.

**Quem aloca/libera a memória:**

- Não realiza alocação nem liberação de músicas.
- A referência retornada é emprestada.
- A biblioteca continua sendo proprietária da música.

**Invariantes preservadas:**

- O tamanho da biblioteca permanece inalterado.
- A ordem dos elementos é preservada.
- Nenhuma música é copiada ou destruída.
- As invariantes estruturais da LSE permanecem válidas.

**Testes associados:**

- M11 — Busca por identificador.
- M11 — Reprodução de música cadastrada.
- M11 — Enfileiramento de música cadastrada.

**Complexidade:** O(n), considerando n músicas na biblioteca.

### Função `cadastrar_musica`

**Nome e assinatura:**

```c
static void cadastrar_musica(t_lse *biblioteca);
```

**Pré-condições:**

- A biblioteca deve ser válida.
- O usuário deve fornecer identificador, título, artista e duração.
- O identificador e a duração devem ser positivos para o cadastro pelo menu.
- O título e o artista não devem estar vazios.
- Deve existir memória disponível para a criação da música e do nó correspondente.

**Pós-condições:**

- Os dados são recebidos e submetidos às validações da aplicação.
- Uma nova música é criada utilizando `musica_criar`.
- A música é inserida no final da biblioteca utilizando `lse_inserir_fim`.
- Em caso de sucesso, o tamanho da biblioteca aumenta em uma unidade.
- Em caso de falha na criação, nenhuma música é inserida.
- Em caso de falha na inserção, a música recém-criada é destruída.
- A biblioteca anterior permanece válida quando a operação falha.

**Valor de retorno em sucesso/falha:**

- A função não possui valor de retorno (`void`).
- O resultado da operação é comunicado ao usuário por mensagens no terminal.

**Quem aloca/libera a memória:**

- `musica_criar` aloca a estrutura da música.
- `lse_inserir_fim` aloca o nó correspondente.
- Após a inserção bem-sucedida, a biblioteca assume a propriedade da música.
- Caso a inserção falhe, `musica_destruir` libera a música recém-criada.
- As músicas cadastradas são posteriormente liberadas durante a destruição da biblioteca.

**Invariantes preservadas:**

- O tamanho da biblioteca corresponde à quantidade de nós.
- A ordem de cadastro é