#include "../libraries/matrizEsparsa.h"
#include <stdio.h>
#include <stdlib.h>

/* Estimativas da Entrega 1 (5.000 x 500, k = 25.000, 24 bytes por no) */
#define E1_DENSA   10000000UL
#define E1_TRIPLAS   300000UL
#define E1_LISTA     600000UL

/*=========================================================
    Função: comparar
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Compara duas posições na ordem da lista: primeiro por linha, depois por coluna.
        Devolve -1 se (l1,c1) vem antes de (l2,c2), 0 se são a mesma posição, 1 se vem depois.
    Parâmetros:
        1 - l1 : índice da linha do primeiro elemento
        2 - c1 : índice da coluna do primeiro elemento
        3 - l2 : índice da linha do segundo elemento
        4 - c2 : índice da coluna do segundo elemento
    Retorno:
        int : resultado da comparação.
  =========================================================*/
static int comparar(int l1, int c1, int l2, int c2) {
    if (l1 < l2) {
        return -1;
    }
    if (l1 > l2) {
        return 1;
    }
    if (c1 < c2) {
        return -1;
    }
    if (c1 > c2) {
        return 1;
    }
    return 0;
}

/*=========================================================
    Função: anexar
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Cria um novo nó e o anexa ao final da lista encadeada.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - ultimo : ponteiro para o último nó da lista (NULL se lista vazia)
        3 - linha : índice da linha do novo elemento
        4 - coluna : índice da coluna do novo elemento
        5 - valor : valor a ser armazenado
    Retorno:
        No* : ponteiro para o novo nó criado.
  =========================================================*/
static No *anexar(MatrizEsparsa *m, No *ultimo, int linha, int coluna, int valor) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        fprintf(stderr, "Erro: sem memoria.\n");
        exit(1);
    }

    novo->linha  = linha;
    novo->coluna = coluna;
    novo->valor  = valor;
    novo->prox   = NULL;

    if (ultimo == NULL) {
        m->inicio = novo;
    } else {
        ultimo->prox = novo;
    }
    m->total++;
    return novo;
}

/*=========================================================
    Função: criar
    Autor: Rovilson Mezencio

    Descrição:
        Cria uma matriz esparsa vazia (nenhum no na lista ainda).
    Parâmetros:
        1 - linhas : número de linhas da matriz
        2 - colunas : número de colunas da matriz
    Retorno:
        MatrizEsparsa* : ponteiro para a matriz criada ou NULL em caso de erro.
  =========================================================*/
MatrizEsparsa *criar(int linhas, int colunas) {
    MatrizEsparsa *m = malloc(sizeof(MatrizEsparsa));

    if (m == NULL) {
        fprintf(stderr, "Erro: sem memoria.\n");
        exit(1);
    }

    m->linhas  = linhas;
    m->colunas = colunas;
    m->total   = 0;
    m->inicio  = NULL;  /* lista comeca vazia */
    return m;
}

/*=========================================================
    Função: posicao_valida
    Autor: Rovilson Mezencio

    Descrição:
        Verifica se determinada posição (linha, coluna)
        está dentro dos limites da matriz.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linha : índice da linha a ser verificada
        3 - coluna : índice da coluna a ser verificada
    Retorno:
        int : 1 se a posição for válida, 0 caso contrário.
  =========================================================*/
int posicao_valida(MatrizEsparsa *m, int linha, int coluna) {
    if (linha < 0 || linha >= m->linhas ||
        coluna < 0 || coluna >= m->colunas) {
        printf("  [ERRO] Posicao (%d,%d) fora dos limites da matriz %dx%d.\n",
               linha, coluna, m->linhas, m->colunas);
        return 0;
    }
    return 1;
}

/*=========================================================
    Função: buscarNo
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Procura um nó correspondente à posição informada.
        Como a lista é ordenada, interrompe a busca quando
        ultrapassa a posição desejada.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linha : índice da linha procurada
        3 - coluna : índice da coluna procurada
    Retorno:
        No* : ponteiro para o nó encontrado ou NULL caso
        não exista um elemento armazenado nessa posição.
  =========================================================*/
No *buscarNo(MatrizEsparsa *m, int linha, int coluna) {
    No *atual = m->inicio;
    int comparador = 0;
    while (atual != NULL) {
        comparador = comparar(atual->linha, atual->coluna, linha, coluna);
        if (comparador == 0) {
            return atual;
        }
        if (comparador > 0) {
            return NULL;  /* ja passou: se existisse, estaria antes */
        }
        atual = atual->prox;
    }
    return NULL;
}

/*=========================================================
    Função: buscar
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Consulta o valor armazenado em determinada posição
        da matriz. Caso não exista um nó nessa posição,
        considera que o valor é zero.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linha : índice da linha consultada
        3 - coluna : índice da coluna consultada
    Retorno:
        int : valor armazenado na posição ou zero caso
        não exista um elemento armazenado.
  =========================================================*/
int buscar(MatrizEsparsa *m, int linha, int coluna) {
    No *achado = buscarNo(m, linha, coluna);

    if (achado == NULL) {
        return 0;
    }
    return achado->valor;
}

/*=========================================================
    Função: inserir
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Insere um elemento na matriz esparsa, mantendo a
        lista encadeada ordenada por linha e coluna.
        Caso a posição já exista, atualiza seu valor.
        Valores iguais a zero não são armazenados.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linha : índice da linha de inserção
        3 - coluna : índice da coluna de inserção
        4 - valor : valor a ser armazenado
    Retorno:
        int : 0 se nada for feito, 1 se inserir um novo nó
        ou 2 se atualizar um elemento existente.
  =========================================================*/
int inserir(MatrizEsparsa *m, int linha, int coluna, int valor) {
    No *anterior = NULL;
    No *atual = m->inicio;
    No *novo = NULL;

    if (!posicao_valida(m, linha, coluna)) {
        return 0;
    }

    /* Zero nao e guardado: e justamente o que a matriz esparsa economiza */
    if (valor == 0) {
        return 0;
    }

    /* Anda ate o primeiro no que NAO vem antes de (linha, coluna),
       guardando o anterior para poder ligar o novo no no meio da lista */
    while (atual != NULL &&
           comparar(atual->linha, atual->coluna, linha, coluna) < 0) {
        anterior = atual;
        atual = atual->prox;
    }

    /* Posicao repetida? Entao so atualiza o valor */
    if (atual != NULL &&
        comparar(atual->linha, atual->coluna, linha, coluna) == 0) {
        atual->valor = valor;
        return 2;
    }

    novo = malloc(sizeof(No));
    if (novo == NULL) {
        printf("  [ERRO] Sem memoria para criar o no.\n");
        return 0;
    }

    novo->linha  = linha;
    novo->coluna = coluna;
    novo->valor  = valor;

    /* Liga o novo no entre o anterior e o atual */
    novo->prox = atual;
    if (anterior == NULL) {
        m->inicio = novo;       /* entra antes de todos */
    } else {
        anterior->prox = novo;  /* entra no meio ou no fim */
    }
    m->total++;
    return 1;
}

/*=========================================================
    Função: imprimirRecorte
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Exibe uma parte da matriz em formato de tabela,
        incluindo os valores zero das posições não armazenadas.
        Ajusta os limites do recorte para caber na matriz.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linhaInicio : primeira linha do recorte
        3 - linhaFim : última linha do recorte
        4 - colunaInicio : primeira coluna do recorte
        5 - colunaFim : última coluna do recorte
    Retorno:
        void.
  =========================================================*/
void imprimirRecorte(MatrizEsparsa *m, int linhaInicio, int linhaFim, int colunaInicio, int colunaFim) {
    int i = 0;
    int j = 0;

    /* Ajusta o recorte para caber na matriz */
    if (linhaInicio < 0) {
        linhaInicio = 0;
    }
    if (colunaInicio < 0) {
        colunaInicio = 0;
    }
    if (linhaFim >= m->linhas) {
        linhaFim = m->linhas - 1;
    }
    if (colunaFim >= m->colunas) {
        colunaFim = m->colunas - 1;
    }

    if (linhaInicio > linhaFim || colunaInicio > colunaFim) {
        printf("  [AVISO] Recorte vazio.\n");
        return;
    }
    if (colunaFim - colunaInicio + 1 > 15) {
        printf("  [AVISO] Recorte largo demais (maximo 15 colunas).\n");
        return;
    }

    printf("\n  Recorte: linhas %d a %d, colunas %d a %d\n\n",
           linhaInicio, linhaFim, colunaInicio, colunaFim);

    printf("         ");
    for (j = colunaInicio; j <= colunaFim; j++) {
        printf("%5d", j);
    }
    printf("\n");

    for (i = linhaInicio; i <= linhaFim; i++) {
        printf("  %5d |", i);
        for (j = colunaInicio; j <= colunaFim; j++) {
            printf("%5d", buscar(m, i, j));
        }
        printf("\n");
    }
    printf("\n");
}

/*=========================================================
    Função: imprimirOcupacao
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Calcula e exibe a taxa de ocupação da matriz esparsa,
        considerando a proporção entre elementos não nulos
        armazenados e o total de células da matriz.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
    Retorno:
        void.
  =========================================================*/
void imprimirOcupacao(MatrizEsparsa *m) {
    long celulas = (long)m->linhas * m->colunas;
    double porcento = 0.0;

    if (celulas > 0) {
        porcento = 100.0 * m->total / celulas;
    }
    printf("Ocupacao: %d de %ld celulas = %.2f%%\n", m->total, celulas, porcento);
}

/*=========================================================
    Função: remover
    Autor: Rovilson Mezencio

    Descrição:
        Remove o elemento de (linha, coluna), se existir.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linha : índice da linha a ser consultada
        3 - coluna : índice da coluna a ser consultada
    Retorno:
        void.
  =========================================================*/
void remover(MatrizEsparsa *m, int linha, int coluna) {
    No *anterior = NULL;
    No *atual = m->inicio;

    if (!posicao_valida(m, linha, coluna)) {
        return;
    }

    /* Anda pela lista guardando tambem o no ANTERIOR: sem ele nao
       da para "pular" o no removido. */
    while (atual != NULL &&
           !(atual->linha == linha && atual->coluna == coluna)) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        printf("  [AVISO] Posicao (%d,%d) nao tem elemento guardado.\n", linha, coluna);
        return;
    }

    /* Refaz a ligacao: o anterior passa a apontar para o proximo.
       Nenhum outro elemento sai do lugar. */
    if (anterior == NULL) {
        m->inicio = atual->prox;       /* removendo o primeiro no */
    } else {
        anterior->prox = atual->prox;  /* removendo do meio ou do fim */
    }
    free(atual);
    m->total--;

    printf("  [OK] (%d,%d) removido; so o ponteiro prox foi refeito. Total: %d.\n",
           linha, coluna, m->total);
}

/*=========================================================
    Função: consultar
    Autor: Rovilson Mezencio

    Descrição:
        Mostra o valor de (linha, coluna). O que nao esta guardado vale zero.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
        2 - linha : índice da linha a ser consultada
        3 - coluna : índice da coluna a ser consultada
    Retorno:
        void.
  =========================================================*/
void consultar(MatrizEsparsa *m, int linha, int coluna) {
    No *achado = NULL;

    if (!posicao_valida(m, linha, coluna)) {
        return;
    }

    achado = buscarNo(m, linha, coluna);
    if (achado != NULL) {
        printf("  Consulta (%d,%d) = %d\n", linha, coluna, achado->valor);
    } else {
        printf("  Consulta (%d,%d) = 0 (nao esta guardado: zero implicito)\n",
               linha, coluna);
    }
}

/*=========================================================
    Função: imprimir_estrutura
    Autor: Rovilson Mezencio

    Descrição:
        Imprime a estrutura da matriz esparsa, mostrando como os nós estão ligados.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
    Retorno:
        void.
  =========================================================*/
void imprimir_estrutura(MatrizEsparsa *m) {
    No *atual = m->inicio;
    int pos = 0;

    printf("\n  Lista encadeada: %d no(s)\n", m->total);
    printf("  sizeof(No) = %lu bytes\n\n", (unsigned long)sizeof(No));
    printf("  pos  linha  coluna  valor  endereco        prox\n");
    printf("  ---  -----  ------  -----  --------------  --------------\n");

    while (atual != NULL) {
        printf("  %3d  %5d  %6d  %5d  %p  ", pos,
               atual->linha, atual->coluna, atual->valor, (void *)atual);
        if (atual->prox != NULL) {
            printf("%p\n", (void *)atual->prox);
        } else {
            printf("NULL\n");
        }
        atual = atual->prox;
        pos++;
    }

    /* Desenho da cadeia, do inicio ate NULL */
    printf("\n  inicio");
    atual = m->inicio;
    while (atual != NULL) {
        printf(" -> (%d,%d,%d)", atual->linha, atual->coluna, atual->valor);
        atual = atual->prox;
    }
    printf(" -> NULL\n\n");
}

/*=========================================================
    Função: imprimir_matriz
    Autor: Rovilson Mezencio

    Descrição:
        Imprime a matriz inteira, com os zeros. So para matrizes pequenas!
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
    Retorno:
        void.
  =========================================================*/
void imprimir_matriz(MatrizEsparsa *m) {
    int i = 0;
    int j = 0;
    No *achado = NULL;

    if (m->linhas > 10 || m->colunas > 10) {
        printf("  [AVISO] Matriz grande demais para imprimir inteira (maximo 10x10).\n");
        printf("          E esse o ponto da estrutura esparsa: nao precisamos dos zeros.\n");
        return;
    }

    printf("\n  Matriz %dx%d:\n\n", m->linhas, m->colunas);
    for (i = 0; i < m->linhas; i++) {
        printf("  ");
        for (j = 0; j < m->colunas; j++) {
            achado = buscarNo(m, i, j);
            if (achado != NULL) {
                printf("%5d", achado->valor);
            } else {
                printf("%5d", 0);
            }
        }
        printf("\n");
    }
    printf("\n");
}

/*=========================================================
    Função: destruir
    Autor: Rovilson Mezencio

    Descrição:
        Libera toda a memoria: um free por no, depois a struct
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
    Retorno:
        void.
  =========================================================*/
void destruir(MatrizEsparsa *m) {
    No *atual = m->inicio;
    No *proximo = NULL;

    while (atual != NULL) {
        proximo = atual->prox;  /* guarda o proximo ANTES de liberar */
        free(atual);
        atual = proximo;
    }
    free(m);
}

/*=========================================================
    Função: imprimirRelatorioMemoria
    Autor: Marcos Paulo da Silva Oliveira

    Descrição:
        Calcula e exibe um relatório comparativo de memória
        entre as representações de matriz densa, vetor de
        triplas e lista encadeada.
        Apresenta os tamanhos medidos utilizando sizeof e
        compara os resultados com estimativas anteriores.
    Parâmetros:
        1 - m : ponteiro para a matriz esparsa
    Retorno:
        void.
  =========================================================*/
void imprimirRelatorioMemoria(MatrizEsparsa *m) {
    unsigned long densa   = (unsigned long)m->linhas * m->colunas * sizeof(int);
    unsigned long triplas = (unsigned long)m->total * sizeof(Tripla);
    unsigned long lista   = (unsigned long)m->total * sizeof(No);

    printf("\n  RELATORIO DE MEMORIA\n");
    printf("  Matriz %d x %d, k = %d nao-nulos\n\n", m->linhas, m->colunas, m->total);
    printf("  sizeof(int)    = %lu bytes\n", (unsigned long)sizeof(int));
    printf("  sizeof(Tripla) = %lu bytes\n", (unsigned long)sizeof(Tripla));
    printf("  sizeof(No)     = %lu bytes\n\n", (unsigned long)sizeof(No));

    printf("  Representacao      Medido (bytes)   Estimado E1 (bytes)\n");
    printf("  -----------------  ---------------  -------------------\n");
    printf("  Matriz densa       %15lu  %19lu\n", densa, E1_DENSA);
    printf("  Vetor de triplas   %15lu  %19lu\n", triplas, E1_TRIPLAS);
    printf("  Lista encadeada    %15lu  %19lu\n\n", lista, E1_LISTA);

    if (lista > 0) {
        printf("  Economia (densa / lista): %.1f vezes\n\n", (double)densa / (double)lista);
    }
}

int somarLinhas(MatrizEsparsa *m, int linha) {
    int soma = 0;

    if (m == NULL) {
        printf("  [ERRO] Matriz invalida.\n");
        return 0;
    }

    if (linha < 0 || linha >= m->linhas) {
        printf("  [ERRO] Linha %d fora dos limites da matriz %dx%d.\n",
               linha, m->linhas, m->colunas);
        return 0;
    }

    for (int j = 0; j < m->colunas; j++) {
        soma += buscar(m, linha, j);
    }

    return soma;
}

int somarColuna(MatrizEsparsa *m, int coluna) {
    int soma = 0;

    if (!posicao_valida(m, 0, coluna)) {
        printf("  [ERRO] Coluna %d fora dos limites da matriz %dx%d.\n",
               coluna, m->linhas, m->colunas);
        return 0;
    }

    for (int i = 0; i < m->linhas; i++) {
        soma += buscar(m, i, coluna);
    }

    return soma;
}

void cortarLinha(MatrizEsparsa *m, int linha) {
    if (!posicao_valida(m, linha, 0)) {
        return;
    }

    for (int j = 0; j < m->colunas; j++) {
        remover(m, linha, j);
    }
}

void cortarColuna(MatrizEsparsa *m, int coluna) {
    if (!posicao_valida(m, 0, coluna)) {
        return;
    }

    for (int i = 0; i < m->linhas; i++) {
        remover(m, i, coluna);
    }
}

void transpor(MatrizEsparsa *m) {
    No *atual = m->inicio;

    while (atual != NULL) {
        int temp = atual->linha;
        atual->linha = atual->coluna;
        atual->coluna = temp;
        atual = atual->prox;
    }

    // Swap the dimensions of the matrix
    int tempDim = m->linhas;
    m->linhas = m->colunas;
    m->colunas = tempDim;
}

void somarMatriz(MatrizEsparsa *a, MatrizEsparsa *b, int linhaA, int linhaB, MatrizEsparsa *resultado) {
    if (a->colunas != b->colunas || resultado->linhas < 1 ||
        resultado->colunas != a->colunas) {
        printf("  [ERRO] As linhas devem ter o mesmo numero de colunas e o resultado deve ter uma linha compativel.\n");
        return;
    }

    if (linhaA < 0 || linhaA >= a->linhas ||
        linhaB < 0 || linhaB >= b->linhas) {
        printf("  [ERRO] Linha fora dos limites da matriz.\n");
        return;
    }

    for (int coluna = 0; coluna < a->colunas; coluna++) {
        int soma = buscar(a, linhaA, coluna) + buscar(b, linhaB, coluna);
        if (soma != 0) {
            inserir(resultado, 0, coluna, soma);
        }
    }
}

int contarLinhasCompletas(MatrizEsparsa *m) {
    int linhasCompletas = 0;

    for (int i = 0; i < m->linhas; i++) {
        int completa = 1;
        for (int j = 0; j < m->colunas; j++) {
            if (buscar(m, i, j) == 0) {
                completa = 0;
                break;
            }
        }
        if (completa) {
            linhasCompletas++;
        }
    }

    return linhasCompletas;
}

int contarColunasCompletas(MatrizEsparsa *m) {
    int colunasCompletas = 0;

    for (int j = 0; j < m->colunas; j++) {
        int completa = 1;
        for (int i = 0; i < m->linhas; i++) {
            if (buscar(m, i, j) == 0) {
                completa = 0;
                break;
            }
        }
        if (completa) {
            colunasCompletas++;
        }
    }

    return colunasCompletas;
}