#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_STRING 128

// Estrutura Node personalizada
typedef struct EstranhoNo {
    char *conteudo;
    struct EstranhoNo *proximo;
} EstranhoNo;

// Estrutura Fila personalizada
typedef struct {
    EstranhoNo *primeiro;
    EstranhoNo *ultimo;
    int quantidade;
} EstranhaFila;

// Inicializar fila
void despertarFila(EstranhaFila *f) {
    f->primeiro = NULL;
    f->ultimo = NULL;
    f->quantidade = 0;
}

// Inserir no fim da fila
void empurrarParafinal(EstranhaFila *f, char *elemento) {
    EstranhoNo *novo = (EstranhoNo *)malloc(sizeof(EstranhoNo));
    novo->conteudo = elemento;
    novo->proximo = NULL;
    if (f->ultimo)
        f->ultimo->proximo = novo;
    f->ultimo = novo;
    if (!f->primeiro)
        f->primeiro = novo;
    f->quantidade++;
}

// Remover do início da fila
char *puxarPrimeiro(EstranhaFila *f) {
    if (!f->primeiro)
        return NULL;
    EstranhoNo *tmp = f->primeiro;
    char *resultado = tmp->conteudo;
    f->primeiro = tmp->proximo;
    if (!f->primeiro)
        f->ultimo = NULL;
    free(tmp);
    f->quantidade--;
    return resultado;
}

// Fila vazia?
int estaSemNada(EstranhaFila *f) {
    return f->primeiro == NULL;
}

// Tamanho da fila
int quantosTem(EstranhaFila *f) {
    return f->quantidade;
}

// Para testes: imprimir fila
void mostrarFila(EstranhaFila *f) {
    EstranhoNo *atual = f->primeiro;
    printf("{");
    int prim = 1;
    while (atual) {
        if (!prim) printf(", ");
        printf("%s", atual->conteudo);
        atual = atual->proximo;
        prim = 0;
    }
    printf("}");
}

// ---- A função pedida, usando as filas com nomes estranhos ----

void process(EstranhaFila *q, EstranhaFila *a, EstranhaFila *b) {
    while (!estaSemNada(q)) {
        char *nome = puxarPrimeiro(q);
        char *operacao = puxarPrimeiro(q);

        if (operacao[0] == 'A') {
            empurrarParafinal(a, nome);
        } else if (operacao[0] == 'B') {
            empurrarParafinal(b, nome);
        } else if (operacao[0] == 'X') {
            int qa = quantosTem(a);
            int qb = quantosTem(b);
            if (qa < qb) {
                empurrarParafinal(a, nome);
            } else if (qb < qa) {
                empurrarParafinal(b, nome);
            } else {
                free(nome); // descarta o nome se tamanhos iguais
            }
        }
        free(operacao);
    }
}
