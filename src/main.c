#include <stdio.h>
#include <stdlib.h>
#include "../libraries/matrizEsparsa.h"

int main(void){

    MatrizEsparsa *m1 = NULL;
    MatrizEsparsa *m2 = NULL;
    int alunos[15]      = {31, 4, 47, 1, 12, 0, 23, 5, 38, 1, 17, 4, 42, 9, 5};
    int disciplinas[15] = {15, 2, 30, 7,  3, 3,  7, 5,  2, 0, 20, 4, 11, 8, 1};
    int i = 0;
    int resultado = 0;
    int linha = 5000, coluna = 500, valor = 10;
    FILE *arquivo;

    printf("==============================================================\n");
    printf("  MATRICULAS: matriz esparsa aluno x disciplina (Entrega 2)\n");
    printf("  linha = aluno | coluna = disciplina | valor 1 = matriculado\n");
    printf("==============================================================\n\n");

    m1 = criar(linha, coluna);
    m2 = criar(linha, coluna);

    /* Cada linha dos arquivos deve conter: linha coluna valor. */
    arquivo = fopen("data/semestre1.txt", "r");
    if (arquivo != NULL) {
        while (fscanf(arquivo, "%d;%d;%d", &linha, &coluna, &valor) == 3) {
            inserir(m1, linha, coluna, valor);
        }
        fclose(arquivo);
    } else {
        perror("Nao foi possivel abrir data/semestre1.txt");
    }

    arquivo = fopen("data/semestre2.txt", "r");
    if (arquivo != NULL) {
        while (fscanf(arquivo, "%d;%d;%d", &linha, &coluna, &valor) == 3) {
            inserir(m2, linha, coluna, valor);
        }
        fclose(arquivo);
    } else {
        perror("Nao foi possivel abrir data/semestre2.txt");
    }

    int opcao = -1;

    do {
        printf("\n========================= MENU =========================\n");
        printf("1 - Insercao fora de ordem\n");
        printf("2 - Mostrar lista ordenada por (linha, coluna)\n");
        printf("3 - Buscar posicoes\n");
        printf("4 - Testar casos especiais de inserir()\n");
        printf("5 - Mostrar recorte da matriz\n");
        printf("6 - Mostrar ocupacao da matriz\n");
        printf("7 - Contar linhas completas\n");
        printf("8 - Contar colunas completas\n");
        printf("9 - Transpor matriz\n");
        printf("10 - Somar linha 1\n");
        printf("11 - Somar coluna 5\n");
        printf("12 - Remover posicoes (1,7) e (4,5)\n");
        printf("13 - Somar linha 0 de m1 com linha 0 de m2 e armazenar em linha 0 de m1\n");
        printf("0 - Sair\n");
        printf("==========================================================\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida! Digite um numero.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (opcao) {
            case 1:
                printf("\n1) Matriculando 15 alunos FORA de ordem (aluno,disciplina):\n   ");
                for (i = 0; i < 15; i++) {
                    inserir(m1, alunos[i], disciplinas[i], 1);
                    printf("(%d,%d) ", alunos[i], disciplinas[i]);
                }
                printf("\n");
                break;

            case 2:
                printf("\n2) A lista encadeada sai ORDENADA por (linha, coluna):\n");
                imprimir_estrutura(m1);
                break;

            case 3:
                printf("\n3) Consultas com buscar(i, j):\n");
                printf("   buscar(1,7) = %d      buscar(2,2) = %d\n",
                       buscar(m1, 1, 7), buscar(m1, 2, 2));
                printf("   (o aluno 1 esta matriculado na disciplina 7; o aluno 2 nao esta na 2)\n");
                break;

            case 4:
                printf("\n4) Casos especiais de inserir():\n");
                resultado = inserir(m1, 1, 7, 2);
                if (resultado == 2) {
                    printf("   inserir(1,7,2): posicao repetida, valor ATUALIZADO. buscar(1,7) = %d\n",
                           buscar(m1, 1, 7));
                }
                resultado = inserir(m1, 20, 20, 0);
                if (resultado == 0) {
                    printf("   inserir(20,20,0): valor zero NAO insere. buscar(20,20) = %d\n",
                           buscar(m1, 20, 20));
                }
                printf("   Total de nos continua em %d.\n", m1->total);
                break;

            case 5:
                printf("\n5) Recorte da matriz, com os zeros:");
                imprimirRecorte(m1, 0, 5, 0, 5);
                break;

            case 6:
                printf("\n6) ");
                imprimirOcupacao(m1);
                break;

            case 7:
                printf("\n7) Linhas completas: %d\n", contarLinhasCompletas(m1));
                break;

            case 8:
                printf("\n8) Colunas completas: %d\n", contarColunasCompletas(m1));
                break;

            case 9:
                printf("\n9) Transpondo a matriz:\n");
                transpor(m1);
                imprimir_matriz(m1);
                break;

            case 10:
                printf("\n10) Soma da linha 1: %d\n", somarLinhas(m1, 1));
                break;

            case 11:
                printf("\n11) Soma da coluna 5: %d\n", somarColuna(m1, 5));
                break;

            case 12:
                printf("\n12) Removendo (1,7) e (4,5):\n");
                remover(m1, 1, 7);
                remover(m1, 4, 5);
                printf("   Total de nos agora: %d\n", m1->total);
                break;

            case 13:
                somarMatriz(m1, m2, 0, 0, m1);
                printf("\n13) Somando linha 0 de m1 com linha 0 de m2 e armazenando em linha 0 de m1:\n");
                imprimirRecorte(m1, 0, 0, 0, 10);
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opcao invalida! Escolha entre 0 e 13.\n");
                break;
        }
    } while (opcao != 0);

    destruir(m1);
    return 0;

}