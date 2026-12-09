
# MiniPlayer — ICC002 (2026/2)

## Identificação do projeto

- Universidade Federal do Amazonas (UFAM)
- Disciplina: Algoritmos e Estruturas de Dados I — ICC002
- Linguagem de programação: C
- Integrantes:
  - Luiza dos Santos Costa
  - Rafaelly Barreto dos Anjos

## 1. Sobre o projeto

O MiniPlayer é um projeto integrador desenvolvido progressivamente em dupla, com o objetivo de aplicar os conceitos de algoritmos, estruturas de dados, tipos abstratos de dados (TADs), modularização, gerenciamento de memória e persistência de dados.

A aplicação realiza a simulação de um reprodutor de músicas por meio de um menu interativo no terminal.

A reprodução é simulada, ou seja, o programa não reproduz arquivos de áudio reais.

## 2. Funcionalidades

- Cadastro de músicas.
- Listagem da biblioteca.
- Busca de músicas por identificador.
- Reprodução simulada.
- Consulta da música atual.
- Histórico de reprodução.
- Retorno à música anterior.
- Avanço no histórico.
- Fila de reprodução FIFO.
- Consulta da próxima música da fila.
- Reprodução da próxima música da fila.
- Salvamento da biblioteca em arquivo.
- Carregamento da biblioteca.
- Tratamento de entradas inválidas.
- Preservação da sessão em caso de falha no carregamento.
- Liberação das estruturas de dados ao encerrar a aplicação.

## 3. Estruturas de dados utilizadas

| Estrutura | Aplicação |
|---|---|
| Música | Armazenamento de ID, título, artista e duração |
| Lista simplesmente encadeada (LSE) | Biblioteca de músicas |
| Pilha (LIFO) | Histórico e avanço de reprodução |
| Fila (FIFO) | Próximas músicas a serem reproduzidas |
| Player | Integração das estruturas de reprodução |
| Persistência | Salvamento e recuperação da biblioteca |

## 4. Organização do projeto

    miniplayer/
    ├── include/
    ├── src/
    ├── tests/
    ├── missoes/
    ├── docs/
    ├── build/
    ├── Makefile
    └── README.md

- include/: interfaces e contratos dos TADs.
- src/: implementação dos módulos e aplicação principal.
- tests/: testes unitários.
- missoes/: enunciados e testes incrementais.
- docs/: documentação técnica do projeto.
- build/: executáveis gerados durante a compilação.
- Makefile: automatização da compilação e dos testes.

## 5. Compilação

Requisitos:

- Compilador GCC com suporte ao padrão C11.
- GNU Make.
- Terminal compatível com os comandos do Makefile.

Para compilar:

    make

Para forçar uma nova compilação:

    make -B all

### Execução no Windows (PowerShell)

    .\build\miniplayer.exe

### Execução no Linux

    ./build/miniplayer

## 6. Menu da aplicação

    ========== MINIPLAYER ==========
    1. Cadastrar musica
    2. Listar musicas
    3. Buscar musica por ID
    4. Reproduzir musica
    5. Consultar musica atual
    6. Adicionar musica a fila
    7. Consultar proxima da fila
    8. Reproduzir proxima da fila
    9. Voltar a musica anterior
    10. Avancar no historico
    11. Salvar biblioteca
    12. Carregar biblioteca
    0. Sair
    ================================

## 7. Persistência de dados

A biblioteca pode ser salva em um arquivo e recuperada em uma execução posterior.

O salvamento preserva:

- Identificadores.
- Títulos.
- Artistas.
- Durações.
- Ordem das músicas na biblioteca.

O estado de reprodução, o histórico e a fila não são persistidos.

Após um carregamento bem-sucedido, o player é reiniciado.

Caso o carregamento falhe, a biblioteca e o player atuais são preservados.

## 8. Contratos e gerenciamento de memória

- void *carga é genérico; a lista não conhece t_musica.
- A lista possui seus nós, mas não necessariamente as cargas.
- As cargas são destruídas quando lse_destruir recebe um callback destruidor apropriado.
- Remover um elemento devolve a carga e libera apenas o nó correspondente.
- Pilha e fila reutilizam as operações da LSE, sem manipular diretamente t_elem.
- A biblioteca é proprietária das músicas.
- O player, o histórico e a fila apenas armazenam referências às músicas.
- O player deve ser destruído antes da biblioteca.
- Antes de liberar uma música, suas referências devem ser removidas das estruturas que a utilizam.
- A aplicação não oferece exclusão individual de músicas.
- Em caso de falha no carregamento, a sessão existente permanece válida.

## 9. Missões desenvolvidas

| Missão | Descrição |
|---|---|
| M01 | Implementação do TAD Música |
| M02 | Contratos e invariantes dos TADs |
| M03 | Operações da lista simplesmente encadeada |
| M04 | Busca e remoção na lista |
| M05 | Inserção ordenada |
| M06 | Implementação da pilha |
| M07 | Player e histórico de reprodução |
| M08 | Implementação da fila |
| M09 | Integração da fila com o player |
| M10 | Persistência da biblioteca |
| M11 | Integração final e validação da aplicação |

## 10. Testes

### Testes unitários

    make test

### Testes incrementais

    make test_missoes

### Teste de integração da M11

    make test_m11

### Teste com sanitizadores

    make test_m11_san

O teste com sanitizadores utiliza AddressSanitizer (ASan) e UndefinedBehaviorSanitizer (UBSan).

É necessário um ambiente de compilação compatível com essas ferramentas.

### Teste próprio de caso limite

    gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M11/test_proprio_m11.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/test_proprio_m11.exe

Execução no Windows:

    .\build\test_proprio_m11.exe

O teste verifica operações sobre um player vazio, incluindo:

- Consulta de música atual inexistente.
- Consulta de fila vazia.
- Tentativa de reprodução com fila vazia.
- Tentativa de retorno sem histórico.
- Tentativa de avanço sem histórico.
- Reprodução de música nula.
- Enfileiramento de música nula.
- Preservação do estado após operações inválidas.

## 11. Validação da aplicação

Durante a M11, foram realizados testes manuais e automatizados para verificar:

- Cadastro e listagem de músicas.
- Reprodução direta.
- Funcionamento da fila FIFO.
- Navegação pelo histórico.
- Avanço de reprodução.
- Limpeza da pilha de avanço após uma nova reprodução.
- Persistência em duas execuções distintas.
- Recuperação dos dados da biblioteca.
- Reinicialização do player após carregamento.
- Preservação da sessão diante de arquivos inexistentes ou inválidos.
- Comportamento em casos limites.
- Regressão das missões anteriores.

Os testes convencionais executados foram aprovados.

## 12. Documentação

A documentação técnica está disponível nos seguintes arquivos:

- docs/arquitetura.md
- docs/contratos.md
- docs/diario-de-bordo.md
- docs/relatorio-testes.md

Esses documentos apresentam as decisões de implementação, os contratos dos TADs, as invariantes, o desenvolvimento incremental e os resultados dos testes.

Consultar também GUIA_ESTUDANTE.md para as orientações gerais do projeto.

## 13. Considerações finais

O MiniPlayer integra as estruturas de dados desenvolvidas ao longo das missões em uma aplicação funcional, demonstrando a utilização de listas encadeadas, pilhas, filas, abstração de dados, gerenciamento de memória e persistência.

O desenvolvimento foi realizado de forma incremental e colaborativa pela dupla, com implementação, documentação e validação das funcionalidades.
