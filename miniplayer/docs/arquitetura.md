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
