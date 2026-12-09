# Arquitetura
# Arquitetura

## 1. Componentes

O projeto MiniPlayer é organizado em módulos, utilizando o conceito de Tipos Abstratos de Dados (TADs). Essa organização permite separar as responsabilidades de cada componente, facilitar a manutenção do código e reutilizar estruturas de dados.

| Módulo | Responsabilidade | Dependências |
|---|---|---|
| `musica` | Representar os dados de uma música e gerenciar sua criação e destruição. | Biblioteca padrão da linguagem C. |
| `lse` | Implementar uma lista simplesmente encadeada genérica, com operações de criação, inserção, consulta, percurso, busca, remoção e destruição. | `lse.h`, `<stdlib.h>` e `<stddef.h>`. |
| `pilha` | Organizar elementos segundo a política LIFO (Last In, First Out), na qual o último elemento inserido é o primeiro removido. | `lse`, conforme a arquitetura prevista. |
| `fila` | Organizar elementos segundo a política FIFO (First In, First Out), na qual o primeiro elemento inserido é o primeiro removido. | `lse`, conforme a arquitetura prevista. |
| `miniplayer` | Integrar os TADs e simular as operações do sistema de reprodução de músicas. | Demais TADs, conforme a arquitetura prevista. |

Nas missões M01 a M04, o desenvolvimento concentra-se nos módulos `musica` e `lse`. Os módulos `pilha`, `fila` e `miniplayer` integram a organização geral prevista para o projeto.

## 2. Diagrama de dependências

O diagrama representa as relações previstas entre os módulos do MiniPlayer:

```text
                  MiniPlayer
                      |
          +-----------+-----------+
          |           |           |
        Pilha        Fila       Música
          |           |
          +-----+-----+
                |
               LSE
                |
             t_elem
        (estrutura interna)
```

A estrutura `t_elem` é utilizada internamente pelo módulo `lse` e não deve ser declarada no arquivo público `lse.h`.

O módulo `lse` não depende diretamente do módulo `musica`, pois utiliza ponteiros genéricos (`void *`) para armazenar diferentes tipos de cargas.

## 3. Organização interna da LSE

A lista simplesmente encadeada é composta por uma estrutura de controle e por nós conectados por ponteiros.

A estrutura de controle contém:

- `inicio`: ponteiro para o primeiro nó da lista.
- `tamanho`: quantidade de nós existentes na lista.

Cada nó, representado por `t_elem`, contém:

- `carga`: ponteiro genérico para o dado armazenado.
- `prox`: ponteiro para o próximo nó.

A representação interna é definida no arquivo `lse.c`:

```c
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

struct lse {
    t_elem *inicio;
    int tamanho;
};
```

A lista é inicialmente criada com `inicio = NULL` e `tamanho = 0`.

A estrutura não utiliza ponteiro para o último nó nas missões M01 a M04.

## 4. Decisões técnicas

### 4.1. Por que utilizar `void *`?

O tipo `void *` foi utilizado para permitir que a lista simplesmente encadeada armazene diferentes tipos de dados sem depender de uma estrutura específica.

Dessa forma, a mesma LSE pode armazenar ponteiros para números inteiros, músicas ou outros registros.

Nos testes da M03, a lista armazena inteiros e estruturas de músicas. Na M04, a busca por identificador de música também demonstra o funcionamento genérico da estrutura.

Essa decisão evita a necessidade de criar uma implementação de lista diferente para cada tipo de dado.

A LSE armazena os endereços recebidos, sem realizar cópias das cargas.

### 4.2. Quem é dono das cargas?

A responsabilidade pela memória é dividida entre a lista e o código que utiliza a lista.

O módulo `lse` é responsável por:

- Alocar a estrutura de controle da lista.
- Alocar os nós durante as inserções.
- Liberar os nós durante as remoções.
- Liberar todos os nós e a estrutura de controle durante a destruição.

O chamador é responsável pelas cargas armazenadas.

As funções `lse_remover` e `lse_remover_inicio` liberam somente o nó removido e retornam o ponteiro para a carga.

Na função `lse_destruir`, as cargas são liberadas apenas quando uma função destrutora é fornecida pelo chamador.

Por exemplo, quando os elementos foram alocados dinamicamente com `malloc`, pode ser utilizado um callback apropriado para liberar cada carga.

Quando os elementos são variáveis locais, a lista deve ser destruída sem liberar essas cargas, utilizando `lse_destruir(lista, NULL)`.

Essa separação evita que a lista libere indevidamente dados que não pertencem a ela.

### 4.3. Como tratar referências compartilhadas?

Como a lista armazena ponteiros, uma mesma carga pode ser referenciada por diferentes estruturas ou partes do programa.

Nesses casos, é necessário definir qual componente será responsável pela liberação da memória.

A carga não deve ser liberada enquanto ainda estiver sendo utilizada por outras estruturas.

Para evitar problemas como ponteiros inválidos e dupla liberação de memória, adotam-se os seguintes cuidados:

- Manter uma responsabilidade clara pela liberação de cada carga.
- Não liberar automaticamente as cargas nas operações de remoção.
- Utilizar callbacks de destruição somente quando a lista for responsável pela liberação das cargas.
- Evitar utilizar ponteiros depois que a memória correspondente tiver sido liberada.

O código da LSE não implementa contagem de referências. Portanto, o gerenciamento das referências compartilhadas permanece sob responsabilidade dos módulos que utilizam a estrutura.

### 4.4. Quando adicionar o ponteiro `fim`?

Nas missões M01 a M04, a lista possui apenas o ponteiro `inicio`.

Por esse motivo, a função `lse_inserir_fim` precisa percorrer os nós até encontrar o último elemento.

Essa operação apresenta complexidade de tempo `O(n)`, em que `n` representa a quantidade de elementos da lista.

Uma possível otimização futura é adicionar um ponteiro `fim` à estrutura de controle.

Com esse ponteiro, seria possível acessar diretamente o último nó e realizar inserções no final em tempo `O(1)`.

Entretanto, essa alteração exige atualizar corretamente o ponteiro `fim` durante inserções, remoções e esvaziamento da lista.

A implementação atual mantém apenas `inicio` e `tamanho`, preservando a simplicidade da estrutura nas missões M01 a M04.

## 5. Encapsulamento

A representação interna dos nós é mantida exclusivamente no arquivo `lse.c`.

O arquivo `lse.h` apresenta a interface pública do TAD, permitindo que outros módulos utilizem suas operações sem acessar diretamente os campos internos.

Essa decisão protege a estrutura contra alterações externas indevidas e facilita futuras mudanças na implementação.

O acesso aos elementos ocorre por meio de funções como `lse_primeiro`, `lse_percorrer` e `lse_buscar`.

## 6. Invariantes estruturais

As operações da LSE devem preservar as seguintes propriedades:

- `tamanho >= 0`.
- `tamanho == 0` se, e somente se, `inicio == NULL`.
- Existem exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL`.
- A lista não possui ciclos.

Essas invariantes garantem a consistência do encadeamento durante inserções, consultas, percursos e remoções.

## 7. Complexidade das operações

| Operação | Complexidade |
|---|---|
| `lse_criar` | O(1) |
| `lse_tamanho` | O(1) |
| `lse_primeiro` | O(1) |
| `lse_inserir_inicio` | O(1) |
| `lse_percorrer` | O(n) |
| `lse_inserir_fim` | O(n) |
| `lse_buscar` | O(n) |
| `lse_remover` | O(n) |
| `lse_remover_inicio` | O(1) |
| `lse_destruir` | O(n) |

As complexidades consideram o custo das operações da própria lista, sem incluir o processamento interno dos callbacks fornecidos pelo chamador.

## 8. Integração entre os módulos

O módulo `musica` representa os dados de cada música, enquanto o módulo `lse` oferece uma estrutura genérica para organizar ponteiros para esses dados.

A utilização de `void *` permite armazenar músicas na lista sem que o módulo `lse` precise conhecer os campos da estrutura musical.

As operações de busca e remoção utilizam funções comparadoras fornecidas pelo chamador, permitindo localizar músicas por critérios específicos, como o identificador.

Os módulos `pilha` e `fila` estão previstos para utilizar a LSE como estrutura de armazenamento, aplicando diferentes políticas de acesso aos elementos.

O módulo `miniplayer` representa a integração dos componentes para formar o sistema completo.

Essa organização estabelece uma separação entre a representação das músicas, o armazenamento dos elementos e as regras de funcionamento do programa.

## M05 — Inserção ordenada e estabilidade

Na missão M05, o módulo `lse` foi ampliado com a implementação da função `lse_inserir_ordenado`, permitindo inserir elementos em uma lista previamente ordenada, de acordo com um critério definido pelo chamador.

A operação utiliza uma função comparadora do tipo `t_comparador`, mantendo a característica genérica da LSE. Dessa forma, é possível ordenar números inteiros, músicas ou outros registros sem modificar a estrutura interna da lista.

A inserção utiliza três ponteiros auxiliares:

- `anterior`: referência ao nó anterior à posição de inserção.
- `atual`: referência ao nó que está sendo analisado.
- `novo`: referência ao nó que será inserido.

O percurso continua enquanto o elemento existente for menor ou igual ao novo elemento, conforme o resultado da função comparadora.

Quando existem elementos com chaves iguais, o novo elemento é inserido depois dos elementos equivalentes já presentes na lista. Essa decisão garante a estabilidade da inserção ordenada, preservando a ordem de chegada dos elementos com chaves iguais.

Exemplo de inserção de números inteiros:

| Elemento inserido | Estado da lista |
|---|---|
| 20 | 20 |
| 10 | 10 → 20 |
| 40 | 10 → 20 → 40 |
| 30 | 10 → 20 → 30 → 40 |

Exemplo de estabilidade utilizando músicas:

| Ordem de inserção | ID | Título |
|---|---|---|
| 1 | 10 | primeira |
| 2 | 10 | segunda |
| 3 | 5 | menor |
| 4 | 10 | terceira |

Após as inserções, a ordem resultante é: menor, primeira, segunda e terceira. As músicas com ID 10 permanecem na ordem original de inserção.

A operação aloca somente um novo nó, sem copiar ou liberar a carga recebida. Em caso de argumentos inválidos ou falha de alocação, a função retorna 0 sem modificar a lista.

A implementação preserva o encapsulamento de `t_lse` e `t_elem`, mantendo suas representações internas no arquivo `src/lse.c`.

| Operação | Complexidade |
|---|---|
| Inserção ordenada — melhor caso | O(1) |
| Inserção ordenada — pior caso | O(n) |
| Espaço auxiliar | O(1) |

A complexidade de tempo depende da posição de inserção e considera o custo constante de cada comparação. O espaço auxiliar é constante, pois a operação utiliza uma quantidade fixa de ponteiros e aloca apenas um novo nó.

## M06 — TAD Pilha por composição

Na missão M06, foi validada a implementação do TAD Pilha utilizando composição com a lista simplesmente encadeada desenvolvida nas missões anteriores.

A pilha segue a política LIFO (Last In, First Out), na qual o último elemento inserido é o primeiro a ser removido.

A representação interna de `struct pilha` permanece privada no arquivo `src/pilha.c`, contendo um ponteiro `t_lse *lista`.

O módulo `pilha` utiliza exclusivamente a interface pública da LSE, sem acessar diretamente os nós ou os campos internos da lista. Essa decisão permite reutilizar as operações existentes e evita a duplicação de código.

| Operação da pilha | Operação correspondente da LSE |
|---|---|
| `pilha_criar` | `lse_criar` |
| `pilha_empilhar` | `lse_inserir_inicio` |
| `pilha_desempilhar` | `lse_remover_inicio` |
| `pilha_topo` | `lse_primeiro` |
| `pilha_destruir` | `lse_destruir` |

Exemplo de intercalação de operações, considerando a pilha da base para o topo:

| Operação | Estado da pilha | Retorno |
|---|---|---|
| Empilhar A | A | 1 |
| Empilhar B | A, B | 1 |
| Empilhar C | A, B, C | 1 |
| Consultar topo | A, B, C | C |
| Desempilhar | A, B | C |
| Empilhar D | A, B, D | 1 |
| Desempilhar | A, B | D |
| Desempilhar | A | B |
| Desempilhar | Vazia | A |
| Desempilhar | Vazia | NULL |

Propriedade da memória: a pilha é responsável pela estrutura de controle e pela lista interna. As cargas continuam sob responsabilidade do chamador, podendo ser liberadas durante a destruição quando um callback apropriado for fornecido.

As operações de empilhamento e desempilhamento não realizam cópias das cargas. A consulta ao topo não modifica a estrutura.

Cada instância da pilha possui sua própria LSE, permitindo a utilização de múltiplas pilhas independentes.

| Operação | Complexidade |
|---|---|
| Criar | O(1) |
| Empilhar | O(1) |
| Desempilhar | O(1) |
| Consultar topo | O(1) |
| Destruir | O(n) |

A utilização da LSE por composição facilita a manutenção do código, preserva o encapsulamento e permite a reutilização da pilha na implementação do histórico e da navegação do MiniPlayer na missão M07.


## M07 — Histórico e navegação

O controlador `t_player` é opaco: a definição de `struct player` fica em `src/player.c`. Ele guarda três campos privados: `atual` (referência emprestada a uma música, ou NULL), `historico` e `avanco` (duas instâncias independentes de `t_pilha`).

O player usa só a interface pública de `pilha.h`. Nenhum nó nem lista interna é acessado.

Exemplo de execução (pilhas da base para o topo):

| Ação | Histórico | Atual | Avanço |
|---|---|---|---|
| Reproduzir A | — | A | — |
| Reproduzir B | A | B | — |
| Reproduzir C | A,B | C | — |
| Anterior | A | B | C |
| Anterior | — | A | C,B |
| Avançar | A | B | C |
| Reproduzir D | A,B | D | — |

Propriedade da memória: as músicas pertencem a quem as criou (a biblioteca ou o teste). O player nunca as libera. `player_destruir` passa NULL como callback às duas pilhas, então só os nós são liberados.

## M08 — Fila e otimização da LSE

A fila é uma composição: `struct fila` guarda um `t_lse *lista` privado e delega a `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`. Nenhum nó ou campo da lista é exposto.

Antes da otimização, `lse_inserir_fim` tinha um laço `while (p->prox != NULL)` que visitava os nós até o último: O(n). Depois, a `struct lse` ganhou o campo privado `fim`, e a função executa um número fixo de instruções (`l->fim->prox = novo; l->fim = novo;`), sem laço: O(1). Testes funcionais não provam complexidade; a justificativa é a leitura do código.

Invariantes da LSE: lista vazia tem `inicio == NULL`, `fim == NULL` e `tamanho == 0`; lista não vazia tem `inicio` e `fim` não nulos e `fim->prox == NULL`; com um nó, `inicio == fim`. Todas as operações que alteram a estrutura (criar, inserir início, fim e ordenado, remover início e por chave) foram revistas para manter `fim`.

| Operação | Antes | Depois |
|---|---|---|
| Enfileirar | O(n) | O(1) |
| Desenfileirar / frente | O(1) | O(1) |
| Inserir ordenado / remover por chave (pior caso) | O(n) | O(n) |
| Destruir | O(n) | O(n) |
## M09 — Integração da fila de reprodução ao player

### Objetivo

Na missão M09, o controlador de reprodução foi ampliado com a integração do TAD Fila, desenvolvido na missão M08. Essa integração permite organizar músicas que serão reproduzidas posteriormente, seguindo a política FIFO (First In, First Out).

As funcionalidades de histórico e avanço desenvolvidas na M07 foram preservadas, mantendo a independência entre as estruturas responsáveis pela navegação e pela fila de reprodução.

### Representação interna do player

A estrutura privada do player, localizada no arquivo `src/player.c`, passou a possuir quatro campos:

```c
struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};
```

| Campo | Responsabilidade |
|---|---|
| `atual` | Referência à música que está sendo reproduzida. |
| `historico` | Pilha de músicas reproduzidas anteriormente. |
| `avanco` | Pilha de músicas disponíveis para avanço na navegação. |
| `fila` | Fila de músicas programadas para reprodução posterior. |

A representação permanece privada, preservando o encapsulamento do TAD Player.

### Diagrama de dependências

```text
              Player
                 |
    +------------+------------+
    |            |            |
 Historico     Avanco        Fila
  (Pilha)      (Pilha)       (FIFO)
    |            |            |
    +------------+------------+
                 |
                LSE
                 |
               t_elem
```

O player também mantém referências para estruturas do tipo `t_musica`.

O módulo `player` utiliza exclusivamente as interfaces públicas dos módulos `pilha`, `fila` e `musica`, sem acessar diretamente os nós ou os campos internos da LSE.

### Novas operações

Foram acrescentadas três operações à interface pública do player, no arquivo `include/player.h`:

```c
int player_enfileirar(t_player *p, t_musica *m);
t_musica *player_proxima(const t_player *p);
int player_proximo(t_player *p);
```

| Operação | Responsabilidade |
|---|---|
| `player_enfileirar` | Inserir uma referência de música no final da fila. |
| `player_proxima` | Consultar a primeira música da fila sem removê-la. |
| `player_proximo` | Reproduzir a primeira música da fila e removê-la após o sucesso da reprodução. |

A implementação reutiliza as operações existentes dos TADs, evitando duplicação de código.

### Decisões técnicas

#### Reutilização do TAD Fila

A fila de reprodução foi implementada por composição, utilizando uma instância de `t_fila` dentro do player.

As operações delegam suas responsabilidades às funções públicas da fila:

| Operação do player | Operação utilizada |
|---|---|
| Criação da fila | `fila_criar` |
| Enfileirar música | `fila_enfileirar` |
| Consultar próxima música | `fila_frente` |
| Remover música da fila | `fila_desenfileirar` |
| Destruir fila | `fila_destruir` |

Essa decisão permite aproveitar a otimização realizada na M08, na qual a inserção no final da LSE passou a apresentar complexidade O(1).

#### Independência entre fila e navegação

A fila de reprodução não substitui as pilhas de histórico e avanço.

As operações `player_anterior` e `player_avancar` continuam responsáveis exclusivamente pela navegação entre músicas reproduzidas, sem consumir elementos da fila.

A operação `player_reproduzir` também não remove automaticamente músicas da fila, mesmo quando a música selecionada está enfileirada.

A remoção de uma música da fila ocorre por meio de `player_proximo`, após a reprodução bem-sucedida.

#### Reutilização da operação de reprodução

A função `player_proximo` consulta a primeira música da fila e utiliza `player_reproduzir` para realizar a transição.

A sequência de execução é:

1. Verificar se o player é válido.
2. Consultar a primeira música da fila.
3. Verificar se existe uma música disponível.
4. Tentar reproduzir a música utilizando `player_reproduzir`.
5. Remover a música da fila somente após o sucesso da reprodução.

Essa abordagem preserva as regras de histórico, avanço e tratamento de referências repetidas estabelecidas na M07.

Caso a reprodução falhe, a música permanece na fila e o estado anterior é preservado.

#### Tratamento de músicas repetidas

A fila permite armazenar múltiplas referências para uma mesma música.

Quando a próxima música da fila corresponde à música atual, a operação de reprodução retorna sucesso sem criar uma entrada adicional no histórico.

Nesse caso, `player_proximo` consome uma ocorrência da música enfileirada, preservando as regras existentes de navegação.

### Exemplo de funcionamento

Considerando três músicas A, B e C, com as pilhas representadas da base para o topo e a fila da frente para o final:

| Operação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Estado inicial | — | — | — | — |
| Reproduzir A | — | A | — | — |
| Enfileirar B | — | A | — | B |
| Enfileirar C | — | A | — | B, C |
| Consultar próxima | — | A | — | B, C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar | A | C | — | — |

Na última operação, o avanço retorna 0, pois a reprodução de C estabelece uma nova sequência de navegação e elimina o avanço anteriormente disponível.

A consulta à próxima música não modifica nenhuma estrutura.

### Gerenciamento de memória

O player é responsável pela alocação e liberação de sua estrutura de controle, das duas pilhas e da fila de reprodução.

Durante a criação, caso a alocação da fila falhe, as pilhas anteriormente criadas são destruídas e a memória do player é liberada.

As músicas continuam pertencendo ao componente responsável por sua criação, como a biblioteca de músicas.

O player armazena apenas referências emprestadas, sem copiar ou assumir a propriedade das músicas.

Durante a destruição do player, as estruturas são liberadas utilizando callbacks nulos:

```c
pilha_destruir(p->historico, NULL);
pilha_destruir(p->avanco, NULL);
fila_destruir(p->fila, NULL);
free(p);
```

Dessa forma, as músicas não são destruídas pelo player, evitando a liberação indevida de cargas compartilhadas.

A biblioteca deve permanecer válida enquanto suas músicas estiverem sendo utilizadas pelo player.

### Invariantes

A integração da fila preserva as seguintes propriedades:

- Um player criado com sucesso possui duas pilhas e uma fila válidas.
- A música atual pode ser NULL quando nenhuma música foi reproduzida.
- As pilhas e a fila não armazenam referências nulas de músicas.
- A fila mantém a política FIFO.
- O histórico e o avanço mantêm a política LIFO.
- A consulta à próxima música não modifica a fila.
- As operações de navegação não consomem elementos da fila.
- A remoção da próxima música ocorre somente após uma reprodução bem-sucedida.
- As músicas permanecem sob responsabilidade de seu proprietário.
- Diferentes instâncias do player possuem estruturas independentes.
- As invariantes estruturais da LSE estabelecidas na M08 permanecem preservadas.

### Complexidade das operações

| Operação | Complexidade de tempo |
|---|---|
| `player_criar` | O(1) |
| `player_atual` | O(1) |
| `player_enfileirar` | O(1) |
| `player_proxima` | O(1) |
| `player_proximo` — melhor caso | O(1) |
| `player_proximo` — pior caso | O(k) |
| `player_reproduzir` — pior caso | O(k) |
| `player_anterior` | O(1) |
| `player_avancar` | O(1) |
| `player_destruir` | O(h + k + f + 1) |

Onde:

- `h` representa a quantidade de elementos no histórico.
- `k` representa a quantidade de elementos na pilha de avanço.
- `f` representa a quantidade de elementos na fila.

A operação `player_proximo` pode apresentar complexidade O(k) porque reutiliza `player_reproduzir`, que pode precisar esvaziar a pilha de avanço.

A inserção na fila apresenta complexidade O(1) devido à utilização do ponteiro `fim` implementado na LSE durante a M08.

O espaço auxiliar das operações individuais é O(1), enquanto o armazenamento total das estruturas do player é O(h + k + f + 1).

### Demonstração com a biblioteca

Foi criado o arquivo `missoes/M09/demo_m09.c` para demonstrar a integração entre os módulos `musica`, `lse`, `pilha`, `fila` e `player`.

A demonstração utiliza uma LSE como biblioteca de músicas, contendo três músicas alocadas dinamicamente.

O player recebe referências para essas músicas e executa operações de reprodução, enfileiramento, navegação e consumo da fila.

Ao final, o player é destruído antes da biblioteca. A quantidade de elementos da biblioteca permanece igual a três, e as músicas são posteriormente liberadas por meio do callback `musica_destruir`.

A demonstração foi compilada e executada com sucesso.

### Compatibilidade com as missões anteriores

Durante os testes de regressão, foi identificada a necessidade de atualizar as dependências do arquivo `missoes/M07/Makefile.incremental`.

Foram acrescentados os arquivos `src/musica.c`, `src/fila.c` e `include/fila.h`, permitindo a compilação do teste da M07 com a implementação atual do player.

Nenhuma regra de funcionamento ou teste da M07 precisou ser alterado.

Após a correção, os testes das missões M01 a M09 foram executados e aprovados.

A arquitetura mantém a separação de responsabilidades, o encapsulamento dos TADs e a reutilização das estruturas desenvolvidas anteriormente.

## M10 — Persistência da biblioteca

O módulo `persistencia` (`include/persistencia.h` e `src/persistencia.c`) salva a biblioteca em arquivo textual e a reconstrói em outra execução. Só a biblioteca é persistida: a fila, o histórico e a música atual não são. Não são gravados ponteiros, nós nem imagens binárias de structs. A LSE e o player não foram alterados.

Formato: uma música por linha, na ordem da lista, com quatro campos separados por `;`:

    1;Aquarela;Toquinho;240
    2;Asa Branca;Luiz Gonzaga;180

Campos: id (int decimal, pode ser negativo), título, artista e duração em segundos (int decimal, não negativo). Não há cabeçalho. Arquivo de zero bytes representa biblioteca vazia. Ordem e duplicatas são preservadas.

Salvar usa `lse_percorrer` duas vezes: uma para validar todos os registros, antes de abrir o arquivo, e outra para escrever. Como o callback da LSE recebe só a carga, há um contexto privado e temporário (`FILE*` e indicador de erro), reinicializado a cada chamada. A solução é sequencial: não é reentrante nem thread-safe.

Carregar lê caractere a caractere, o que permite contar bytes e detectar NUL embutido e linhas longas (buffer de 256 bytes). Cada linha é separada em quatro campos sem perder campos vazios, validada e só então vira `t_musica` por `musica_criar`. A inserção usa `lse_inserir_fim`, que é O(1) desde a M08.

Propriedade da memória: `biblioteca_carregar` devolve uma lista nova que é dona das músicas. Na aplicação, a nova biblioteca é carregada antes de substituir a antiga. Se a carga falhar, biblioteca e player antigos são preservados. Se tiver sucesso, o novo player é criado antes de descartar o antigo, e o player antigo é destruído antes de liberar as músicas da biblioteca antiga. Ao sair, destrói-se o player antes da biblioteca.

Complexidade: tempo O(n) para n músicas de tamanho limitado. Salvar percorre a lista duas vezes, o que continua O(n). Carregar faz n inserções no fim em O(1). Memória auxiliar O(1) além da lista carregada, porque o buffer de linha tem tamanho fixo.

## M11 — Integração final da aplicação

### Objetivo

A missão M11 tem como objetivo integrar os módulos desenvolvidos ao longo das missões anteriores, consolidando o MiniPlayer como uma aplicação executável, interativa e funcional.

A aplicação permite que o usuário realize operações de cadastro, consulta, reprodução simulada, navegação pelo histórico, gerenciamento da fila de reprodução e persistência da biblioteca por meio de um menu no terminal.

A integração preserva os contratos, as invariantes, o encapsulamento e as responsabilidades de gerenciamento de memória estabelecidos nas missões anteriores.

### Arquitetura final

O arquivo `src/main.c` passou a ser responsável pela integração dos módulos e pela interação com o usuário.

A aplicação utiliza as interfaces públicas dos TADs, sem acessar diretamente suas representações internas.

| Módulo | Responsabilidade |
|---|---|
| `main` | Controlar o menu, receber entradas e integrar os módulos. |
| `miniplayer` | Exibir a apresentação inicial da aplicação. |
| `musica` | Representar, criar e destruir músicas. |
| `lse` | Armazenar e organizar os elementos da biblioteca e das estruturas auxiliares. |
| `pilha` | Implementar o histórico e o avanço de reprodução. |
| `fila` | Organizar as próximas músicas segundo a política FIFO. |
| `player` | Controlar a reprodução simulada, a navegação e a fila. |
| `persistencia` | Salvar e carregar a biblioteca em arquivos textuais. |

### Diagrama de integração dos módulos

```text
                   USUARIO
                      |
                  MENU (main)
                      |
        +-------------+-------------+
        |             |             |
    Biblioteca      Player     Persistencia
       (LSE)          |             |
        |             |             |
        |      +------+------+      |
        |      |      |      |      |
        |  Historico Avanco Fila    |
        |   (Pilha) (Pilha) (FIFO)  |
        |      |      |      |      |
        |      +------+------+      |
        |             |             |
        |            LSE            |
        |                           |
        +---------- Musica ---------+
```

O diagrama representa as relações funcionais entre os componentes.

A biblioteca é responsável pelo armazenamento e pela propriedade das músicas. O player utiliza referências para essas músicas, enquanto o módulo de persistência permite salvar e reconstruir a biblioteca.

As pilhas e a fila utilizam a LSE por composição, preservando o encapsulamento das estruturas internas.

### Organização da aplicação principal

A aplicação principal foi organizada em funções auxiliares para evitar a concentração de todas as responsabilidades na função `main`.

| Função | Responsabilidade |
|---|---|
| `ler_texto` | Realizar a leitura de entradas textuais. |
| `ler_inteiro` | Converter e validar entradas numéricas. |
| `exibir_musica` | Apresentar os dados de uma música. |
| `comparar_id` | Comparar músicas pelo identificador. |
| `buscar_musica` | Localizar uma música na biblioteca. |
| `cadastrar_musica` | Receber os dados, criar e inserir uma música. |
| `salvar_biblioteca` | Solicitar o caminho do arquivo e executar o salvamento. |
| `carregar_biblioteca` | Carregar uma nova biblioteca e substituir a sessão de maneira segura. |
| `exibir_menu` | Apresentar as opções disponíveis. |
| `main` | Inicializar, controlar e finalizar a aplicação. |

Essa divisão facilita a manutenção, a leitura do código e a identificação de responsabilidades.

### Fluxo de execução

A aplicação segue o seguinte fluxo:

1. Exibir a apresentação inicial do MiniPlayer.
2. Criar a biblioteca de músicas.
3. Criar o player.
4. Verificar se as estruturas foram inicializadas corretamente.
5. Exibir o menu de opções.
6. Receber a opção selecionada pelo usuário.
7. Executar a operação correspondente.
8. Retornar ao menu enquanto o usuário não solicitar o encerramento.
9. Destruir o player.
10. Destruir a biblioteca e suas músicas.
11. Encerrar a aplicação.

Em caso de falha durante a inicialização, os recursos anteriormente alocados são liberados antes do encerramento.

### Menu interativo

A aplicação disponibiliza as seguintes operações:

| Opção | Funcionalidade |
|---|---|
| 1 | Cadastrar música. |
| 2 | Listar músicas da biblioteca. |
| 3 | Buscar música por ID. |
| 4 | Reproduzir música. |
| 5 | Consultar música atual. |
| 6 | Adicionar música à fila. |
| 7 | Consultar próxima música da fila. |
| 8 | Reproduzir próxima música da fila. |
| 9 | Retornar à música anterior. |
| 10 | Avançar no histórico. |
| 11 | Salvar biblioteca. |
| 12 | Carregar biblioteca. |
| 0 | Encerrar a aplicação. |

O menu utiliza as operações públicas dos módulos desenvolvidos anteriormente.

A reprodução é simulada, não envolvendo a execução de arquivos de áudio reais.

### Integração da biblioteca

A biblioteca de músicas é representada por uma instância de `t_lse`.

Durante o cadastro, os dados são recebidos pela aplicação e utilizados na criação de uma estrutura `t_musica`.

Após a criação, a música é inserida no final da biblioteca utilizando `lse_inserir_fim`.

Caso a inserção falhe, a música recém-criada é destruída, evitando que a memória alocada permaneça sem proprietário.

A listagem utiliza `lse_percorrer`, com uma função de visita responsável por apresentar os dados de cada música.

A busca utiliza `lse_buscar`, com uma função comparadora baseada no identificador.

A aplicação permite armazenar músicas com identificadores repetidos. Entretanto, a busca por ID retorna a primeira ocorrência encontrada na biblioteca.

### Integração do player

O player mantém quatro componentes privados:

- Referência para a música atual.
- Pilha de histórico.
- Pilha de avanço.
- Fila de reprodução.

As operações disponibilizadas pelo menu reutilizam as funções implementadas nas missões M07 e M09.

A reprodução direta utiliza `player_reproduzir`.

A navegação utiliza `player_anterior` e `player_avancar`.

O gerenciamento da fila utiliza `player_enfileirar`, `player_proxima` e `player_proximo`.

A consulta da música atual utiliza `player_atual`.

A aplicação não modifica diretamente as estruturas internas do player, preservando seu encapsulamento.

### Independência entre fila e histórico

A fila de reprodução e as pilhas de navegação possuem responsabilidades distintas.

A fila determina quais músicas serão reproduzidas posteriormente, seguindo a política FIFO.

O histórico registra músicas reproduzidas anteriormente, seguindo a política LIFO.

A pilha de avanço permite retornar a músicas que foram deixadas durante a navegação pelo histórico.

Consultar a próxima música não altera a fila.

Retornar ou avançar no histórico não consome músicas da fila.

Uma nova reprodução pode limpar a pilha de avanço, conforme as regras estabelecidas nas missões anteriores.

### Exemplo de integração

Considere três músicas A, B e C cadastradas na biblioteca.

As pilhas são representadas da base para o topo, e a fila é representada da frente para o final.

| Operação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Estado inicial | Vazio | Nenhuma | Vazio | Vazia |
| Reproduzir A | Vazio | A | Vazio | Vazia |
| Enfileirar B | Vazio | A | Vazio | B |
| Enfileirar C | Vazio | A | Vazio | B, C |
| Consultar próxima | Vazio | A | Vazio | B, C |
| Reproduzir próxima | A | B | Vazio | C |
| Retornar | Vazio | A | B | C |
| Avançar | A | B | Vazio | C |
| Retornar | Vazio | A | B | C |
| Reproduzir próxima | A | C | Vazio | Vazia |
| Tentar avançar | A | C | Vazio | Vazia |

Na última operação, o avanço não é realizado porque a reprodução de C eliminou o avanço anteriormente disponível.

Esse cenário demonstra a integração entre a biblioteca, o histórico, a pilha de avanço e a fila de reprodução.

### Persistência da biblioteca

A integração da persistência reutiliza as funções desenvolvidas na M10:

```c
int biblioteca_salvar(const t_lse *biblioteca,
                      const char *caminho);

t_lse *biblioteca_carregar(const char *caminho);
```

A opção de salvamento permite armazenar os dados das músicas em um arquivo textual.

São preservados:

- Identificador.
- Título.
- Artista.
- Duração.
- Ordem das músicas na biblioteca.

O estado do player não é persistido.

A música atual, o histórico, a pilha de avanço e a fila são reinicializados após um carregamento bem-sucedido.

### Carregamento seguro da biblioteca

Uma decisão importante da arquitetura foi evitar a destruição da sessão atual antes da confirmação de que a nova biblioteca foi carregada corretamente.

O procedimento de carregamento segue as seguintes etapas:

1. Solicitar o caminho do arquivo.
2. Tentar carregar uma nova biblioteca.
3. Verificar se o carregamento foi bem-sucedido.
4. Criar uma nova instância do player.
5. Verificar se o novo player foi criado corretamente.
6. Destruir o player antigo.
7. Destruir a biblioteca antiga e suas músicas.
8. Substituir as referências pelas novas estruturas.
9. Informar o sucesso da operação.

Caso o arquivo seja inexistente, inválido ou apresente erro de leitura, a função de carregamento retorna uma indicação de falha.

Nesse caso, a biblioteca e o player existentes permanecem inalterados.

Caso a nova biblioteca seja criada, mas a criação do novo player falhe, a nova biblioteca é destruída e a sessão anterior permanece válida.

Essa estratégia evita a perda dos dados da sessão durante tentativas de carregamento malsucedidas.

### Fluxo do carregamento

```text
          Solicitar arquivo
                  |
          Carregar biblioteca
                  |
         Carregamento valido?
            /           \
          Nao           Sim
           |             |
       Preservar     Criar novo
        sessao         player
           |             |
           |       Criacao valida?
           |         /        \
           |       Nao        Sim
           |        |          |
           |    Destruir    Destruir
           |    nova lista  player antigo
           |        |          |
           |    Preservar   Destruir
           |     sessao     biblioteca antiga
           |        |          |
           |        |       Instalar nova
           |        |          sessao
           |        |          |
           +--------+----------+
                    |
              Retornar ao menu
```

### Propriedade e gerenciamento de memória

A arquitetura mantém a separação entre estruturas proprietárias e referências emprestadas.

| Componente | Propriedade |
|---|---|
| Biblioteca | Possui os nós da lista e as músicas armazenadas. |
| Player | Possui sua estrutura de controle, suas pilhas e sua fila. |
| Histórico | Possui seus nós, mas apenas referencia músicas. |
| Avanço | Possui seus nós, mas apenas referencia músicas. |
| Fila | Possui seus nós, mas apenas referencia músicas. |
| Música atual | Referência emprestada de uma música da biblioteca. |

As músicas não são copiadas durante a reprodução ou o enfileiramento.

Uma mesma música pode ser referenciada simultaneamente pelo player, pela fila e pelas estruturas de navegação.

Por esse motivo, a ordem de destruição é fundamental.

```c
player_destruir(player);
lse_destruir(biblioteca, musica_destruir);
```

Primeiramente, são destruídas as estruturas que armazenam referências emprestadas.

Posteriormente, são destruídas as músicas pertencentes à biblioteca.

Essa ordem evita que o player permaneça com referências para músicas cuja memória já foi liberada.

A aplicação não disponibiliza uma operação de exclusão individual de músicas, evitando a necessidade de remover referências específicas de todas as estruturas de reprodução.

### Tratamento de entradas e situações inválidas

A aplicação utiliza funções auxiliares para leitura e tratamento das entradas fornecidas pelo usuário.

São consideradas situações como:

- Opções de menu inválidas.
- Entradas numéricas incompatíveis com o tipo inteiro.
- Valores numéricos fora dos limites do tipo `int`.
- Identificadores não positivos durante o cadastro.
- Durações não positivas durante o cadastro.
- Títulos e artistas vazios.
- Entradas textuais maiores que os buffers disponíveis.
- Busca por identificadores inexistentes.
- Consulta de música atual inexistente.
- Tentativa de reprodução com fila vazia.
- Tentativa de retorno sem histórico.
- Tentativa de avanço sem músicas disponíveis.
- Tentativa de carregamento de arquivo inexistente.
- Tentativa de carregamento de arquivo inválido.

O objetivo é impedir que operações inválidas comprometam as estruturas de dados ou provoquem alterações indevidas na sessão.

### Invariantes da aplicação integrada

A integração final deve preservar as seguintes propriedades:

- A biblioteca e o player são inicializados antes da execução do menu.
- Cada música cadastrada pertence à biblioteca.
- O player não assume a propriedade das músicas.
- As referências armazenadas no player devem permanecer válidas.
- O histórico e o avanço seguem a política LIFO.
- A fila de reprodução segue a política FIFO.
- A consulta à próxima música não modifica a fila.
- A navegação pelo histórico não consome elementos da fila.
- Uma música enfileirada somente é removida após reprodução bem-sucedida.
- O carregamento malsucedido preserva a sessão existente.
- O carregamento bem-sucedido reinicializa o player.
- O player é destruído antes da biblioteca.
- As invariantes estruturais da LSE permanecem preservadas.
- Os módulos utilizam as interfaces públicas dos TADs.

### Complexidade das operações

| Operação | Complexidade de tempo |
|---|---|
| Cadastrar música | O(1) |
| Listar biblioteca | O(n) |
| Buscar música por ID | O(n) |
| Consultar música atual | O(1) |
| Reproduzir música já localizada | O(k + 1) |
| Buscar e reproduzir música por ID | O(n + k + 1) |
| Enfileirar música já localizada | O(1) |
| Buscar e enfileirar música por ID | O(n) |
| Consultar próxima música | O(1) |
| Reproduzir próxima música | O(k + 1) |
| Retornar à música anterior | O(1) |
| Avançar no histórico | O(1) |
| Salvar biblioteca | O(n + 1) |
| Carregar nova biblioteca | O(m + 1) |
| Substituir sessão após carregamento | O(m + n + h + k + f + 1) |
| Destruir player | O(h + k + f + 1) |
| Destruir biblioteca | O(n + 1) |
| Encerrar aplicação | O(n + h + k + f + 1) |

Onde:

- `n` representa a quantidade de músicas da biblioteca atual.
- `m` representa a quantidade de músicas da biblioteca carregada.
- `h` representa a quantidade de elementos no histórico.
- `k` representa a quantidade de elementos na pilha de avanço.
- `f` representa a quantidade de elementos na fila.

As complexidades consideram registros musicais de tamanho limitado e desconsideram o tempo de interação humana com o terminal.

A inserção no final da biblioteca apresenta complexidade O(1) devido à otimização do ponteiro `fim`, implementada na M08.

A reprodução pode apresentar complexidade O(k + 1), pois uma nova reprodução pode exigir o esvaziamento da pilha de avanço.

O carregamento seguro pode manter temporariamente duas bibliotecas em memória, pois a nova biblioteca precisa ser validada antes da destruição da anterior.

### Atualização do Makefile

O Makefile principal foi atualizado para incluir todos os módulos necessários à compilação da aplicação integrada.

Os arquivos utilizados são:

- `src/main.c`
- `src/miniplayer.c`
- `src/musica.c`
- `src/lse.c`
- `src/pilha.c`
- `src/fila.c`
- `src/player.c`
- `src/persistencia.c`

A compilação utiliza o padrão C11 e as opções de verificação:

```text
-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
```

A integração permite gerar o executável principal utilizando:

```bash
make -B all
```

Os testes das missões anteriores permanecem disponíveis, permitindo verificar a compatibilidade da aplicação integrada com os módulos desenvolvidos anteriormente.

### Validação da arquitetura

A arquitetura integrada foi validada por meio de testes manuais e automatizados.

Foram verificadas as seguintes situações:

- Inicialização da aplicação.
- Cadastro e listagem de três músicas.
- Reprodução direta.
- Enfileiramento de músicas.
- Consulta da próxima música sem remoção.
- Consumo da fila segundo a política FIFO.
- Retorno à música anterior.
- Avanço no histórico.
- Limpeza da pilha de avanço após uma nova reprodução.
- Salvamento da biblioteca.
- Carregamento em uma segunda execução.
- Preservação dos dados e da ordem das músicas.
- Reinicialização do player após carregamento.
- Preservação da biblioteca diante de arquivo inexistente.
- Preservação da biblioteca e da música atual diante de arquivo inválido.
- Encerramento da aplicação.

Também foram executados os testes unitários, os testes incrementais e o teste de integração da M11.

Os testes convencionais executados foram aprovados.

### Teste próprio de caso limite

Foi desenvolvido o arquivo:

`missoes/M11/test_proprio_m11.c`

O teste verifica o comportamento de um player recém-criado, sem música atual, histórico, avanço ou músicas enfileiradas.

Foram verificadas as seguintes operações:

- Consulta da música atual.
- Consulta da próxima música.
- Tentativa de reprodução da próxima música.
- Tentativa de retorno.
- Tentativa de avanço.
- Tentativa de reprodução de referência nula.
- Tentativa de enfileiramento de referência nula.
- Preservação do estado após operações inválidas.
- Destruição do player.

O teste foi compilado e executado com sucesso.

### Verificação com sanitizadores

A validação da M11 inclui a utilização das ferramentas AddressSanitizer (ASan) e UndefinedBehaviorSanitizer (UBSan).

Essas ferramentas auxiliam na identificação de problemas relacionados ao acesso à memória e a comportamentos indefinidos da linguagem C.

A execução foi realizada por meio do alvo:

```bash
make test_m11_san
```

Inicialmente, houve uma dificuldade de compilação no ambiente Windows com MSYS2 UCRT64, relacionada à indisponibilidade das bibliotecas dos sanitizadores.

Posteriormente, a execução foi concluída com sucesso, conforme a confirmação da equipe.

A aprovação dos sanitizadores complementa os testes funcionais, mas não constitui uma garantia absoluta de ausência de erros em todos os cenários possíveis.

### Limitações da implementação

- A reprodução de músicas é simulada.
- A interação ocorre por meio do terminal.
- A persistência armazena somente a biblioteca.
- O estado do player não é recuperado após o encerramento.
- Não existe exclusão individual de músicas pelo menu.
- A busca por identificadores repetidos retorna a primeira ocorrência.
- O módulo de persistência utiliza processamento sequencial.
- O cadastro pelo menu exige identificadores e durações positivos, enquanto o formato de persistência admite identificadores negativos e durações iguais a zero, conforme os contratos da M10.

Essas limitações delimitam o funcionamento da aplicação e não impedem a utilização das funcionalidades integradas.

### Considerações finais da M11

A missão M11 consolidou a integração das estruturas de dados desenvolvidas ao longo do projeto MiniPlayer.

A aplicação demonstra a utilização prática de listas simplesmente encadeadas, pilhas, filas, tipos abstratos de dados, modularização, ponteiros, alocação dinâmica e persistência de dados.

A separação de responsabilidades entre os módulos permite reutilizar as implementações anteriores sem comprometer o encapsulamento.

A definição da propriedade das músicas e da ordem de destruição das estruturas contribui para a segurança do gerenciamento de memória.

O carregamento seguro da biblioteca permite preservar a sessão diante de falhas, enquanto os testes manuais e automatizados contribuem para a validação do comportamento da aplicação.

O desenvolvimento, a integração, a documentação e a validação foram realizados de forma colaborativa pela dupla, consolidando os conhecimentos adquiridos na disciplina de Algoritmos e Estruturas de Dados I.
