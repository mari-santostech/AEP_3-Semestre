#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa o conteúdo da doação
typedef struct {
    int id;
    char restaurante[50];
    char alimento[50];
    int perecivel; // 1 para Sim (Alta Prioridade), 0 para Não (Ordem de chegada)
} Doacao;

typedef struct No {
    Doacao dados;
    struct No *prox;
} No;

// Estrutura de controle da Fila
typedef struct {
    No *frente;
    No *tras;
} FilaPrioridade;

void inicializarFila(FilaPrioridade* f) {
    f->frente = NULL;
    f->tras = NULL;
}

void enfileirar(FilaPrioridade* f, Doacao novaDoacao) {
    No* novoNo = (No*)malloc(sizeof(No));
    novoNo->dados = novaDoacao;
    novoNo->prox = NULL;

    if (f->frente == NULL) {
        f->frente = novoNo;
        f->tras = novoNo;
        return;
    }

    // O item é perecível (Alta Prioridade) - vai para o início ou antes do primeiro não-perecível
    if (novaDoacao.perecivel == 1) {
        if (f->frente->dados.perecivel == 0) {
            novoNo->prox = f->frente;
            f->frente = novoNo;
        } else {
            // Varre a fila para achar o último perecível cadastrado
            No *atual = f->frente;
            while (atual->prox != NULL && atual->prox->dados.perecivel == 1) {
                atual = atual->prox;
            }
            novoNo->prox = atual->prox;
            atual->prox = novoNo;
            if (novoNo->prox == NULL) f->tras = novoNo;
        }
    } else {
        // Item normal, vai para o final da fila
        f->tras->prox = novoNo;
        f->tras = novoNo;
    }
}

Doacao desenfileirar(FilaPrioridade* f) {
    if (f->frente == NULL) {
        printf("Fila Vazia!\n");
        Doacao d_vazia = {0, "", "", 0};
        return d_vazia;
    }
    No *temp = f->frente;
    Doacao dadosRetornados = temp->dados;
    
    f->frente = f->frente->prox;
    if (f->frente == NULL) {
        f->tras = NULL;
    }
    free(temp);
    return dadosRetornados;
}
