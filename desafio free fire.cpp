#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 10

struct Componente {
    char nome[30];
    char tipo[20];
    int prioridade;
};

// Variáveis globais
struct Componente mochila[MAX_COMPONENTES];
int qtdItens = 0;
int ordenadoPorNome = 0;

// ============================
// Funções auxiliares
// ============================
void mostrarComponentes() {
    if (qtdItens == 0) {
        printf("Mochila vazia.\n");
        return;
    }
    printf("\n=== Itens na Mochila ===\n");
    printf("%-20s %-15s %-10s\n", "Nome", "Tipo", "Prioridade");
    printf("----------------------------------------------\n");
    for (int i = 0; i < qtdItens; i++) {
        printf("%-20s %-15s %-10d\n", mochila[i].nome, mochila[i].tipo, mochila[i].prioridade);
    }
    printf("\n");
}

// ============================
// Bubble Sort por nome
// ============================
void bubbleSortNome(int *comparacoes, double *tempo) {
    *comparacoes = 0;
    clock_t inicio = clock();
    for (int i = 0; i < qtdItens - 1; i++) {
        for (int j = 0; j < qtdItens - i - 1; j++) {
            (*comparacoes)++;
            if (strcmp(mochila[j].nome, mochila[j + 1].nome) > 0) {
                struct Componente temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
    clock_t fim = clock();
    *tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    ordenadoPorNome = 1;
}

// ============================
// Busca binária por nome
// ============================
int buscaBinaria(char nomeBusca[], int *comparacoes) {
    int inicio = 0, fim = qtdItens - 1;
    *comparacoes = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        (*comparacoes)++;
        int cmp = strcmp(mochila[meio].nome, nomeBusca);
        if (cmp == 0) return meio;
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1; // não encontrado
}

// ============================
// Funções de menu
// ============================
void adicionarComponente() {
    if (qtdItens >= MAX_COMPONENTES) {
        printf("Mochila cheia! Não é possível adicionar mais itens.\n");
        return;
    }
    printf("\nNome do componente: ");
    fgets(mochila[qtdItens].nome, 30, stdin);
    mochila[qtdItens].nome[strcspn(mochila[qtdItens].nome, "\n")] = 0;

    printf("Tipo do componente: ");
    fgets(mochila[qtdItens].tipo, 20, stdin);
    mochila[qtdItens].tipo[strcspn(mochila[qtdItens].tipo, "\n")] = 0;

    printf("Prioridade (1-10): ");
    scanf("%d", &mochila[qtdItens].prioridade);
    getchar(); // limpar buffer

    qtdItens++;
    ordenadoPorNome = 0;
    printf("Componente adicionado!\n");
}

void descartarComponente() {
    if (qtdItens == 0) {
        printf("Mochila vazia.\n");
        return;
    }
    char nomeRemover[30];
    printf("\nNome do componente a descartar: ");
    fgets(nomeRemover, 30, stdin);
    nomeRemover[strcspn(nomeRemover, "\n")] = 0;

    for (int i = 0; i < qtdItens; i++) {
        if (strcmp(mochila[i].nome, nomeRemover) == 0) {
            for (int j = i; j < qtdItens - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            qtdItens--;
            ordenadoPorNome = 0;
            printf("Componente descartado!\n");
            return;
        }
    }
    printf("Componente não encontrado.\n");
}

void organizarMochila() {
    if (qtdItens == 0) {
        printf("Mochila vazia.\n");
        return;
    }
    int comparacoes;
    double tempo;
    bubbleSortNome(&comparacoes, &tempo);
    printf("Mochila organizada por NOME!\nComparações: %d | Tempo: %.6f s\n", comparacoes, tempo);
}

void buscaComponenteChave() {
    if (!ordenadoPorNome) {
        printf("Organize a mochila por NOME antes de realizar a busca binária!\n");
        return;
    }
    char nomeBusca[30];
    printf("\nDigite o nome do componente-chave: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    int comparacoes;
    int indice = buscaBinaria(nomeBusca, &comparacoes);
    if (indice != -1) {
        printf("Componente encontrado: Nome: %s | Tipo: %s | Prioridade: %d\n",
               mochila[indice].nome, mochila[indice].tipo, mochila[indice].prioridade);
    } else {
        printf("Componente não encontrado.\n");
    }
    printf("Comparações na busca binária: %d\n", comparacoes);
}

// ============================
// Menu principal
// ============================
int main() {
    int opcao;
    do {
        printf("\n================================================\n");
        printf("          PLANO DE FUGA - CODIGO DA ILHA       \n");
        printf("                 (NIVEL MESTRE)                \n");
        printf("================================================\n");
        printf("Itens na Mochila: %d/%d\n", qtdItens, MAX_COMPONENTES);
        printf("Status da Ordenacao por Nome: %s\n", ordenadoPorNome ? "ORDENADO" : "NAO ORDENADO");
        printf("\n1. Adicionar Componente\n");
        printf("2. Descartar Componente\n");
        printf("3. Listar Componentes (Inventario)\n");
        printf("4. Organizar Mochila (Ordenar Componentes)\n");
        printf("5. Busca Binaria por Componente-Chave (por nome)\n");
        printf("0. ATIVAR TORRE DE FUGA (Sair)\n");
        printf("------------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // limpar buffer

        switch(opcao) {
            case 1:
                adicionarComponente();
                break;
            case 2:
                descartarComponente();
                break;
            case 3:
                mostrarComponentes();
                break;
            case 4:
                organizarMochila();
                break;
            case 5:
                buscaComponenteChave();
                break;
            case 0:
                printf("Ativando torre de fuga... Boa sorte!\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    return 0;
}

