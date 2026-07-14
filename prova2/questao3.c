#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int dado;
    struct no *prox, *ant;
} No;

typedef No * p_no;

void destruir_lista(p_no lista) {
    if (lista != NULL) {
        destruir_lista(lista->prox);
        free(lista);
    }
}

typedef struct {
    p_no inicio, fim;
} Deque;

typedef Deque * p_deque;

void imprime_deque(p_deque d) {
    imprime_lista(d->inicio);
}

p_deque cria_deque() {
    p_deque d = malloc(sizeof(Deque));
    d->inicio = d->fim = NULL;
    return d;
}

void destruir_deque(p_deque p) {
    destruir_lista(p->inicio);
    free(p);
}

void insere_fim(p_deque d, int dado) {
    p_no n=calloc(1,sizeof(struct no));
    n->dado=dado;
    if(d->inicio==NULL){
        d->fim=n;
        d->inicio=n;
    }
    else{
        n->ant=d->fim;
        d->fim->prox=n;
        d->fim=n;
    }
}

void insere_inicio(p_deque d, int dado) {
    p_no n=calloc(1,sizeof(struct no));
    n->dado=dado;
    if(d->inicio==NULL){
        d->fim=n;
        d->inicio=n;
    }
    else{
        n->prox=d->inicio;
        d->inicio->ant=n;
        d->inicio=n;
    }
}

int remove_inicio(p_deque d) {
    int save=d->inicio->dado;
    p_no*remove=d->inicio;
    d->inicio=d->inicio->prox;
    free(remove);
    if(d->inicio==NULL){
        d->fim=NULL;
    }
    else{
        d->inicio->ant=NULL;
    }
    return save;
}

int remove_fim(p_deque d) {
   int save=d->fim->dado;
   p_no remove=d->fim;
   d->fim=d->fim->ant;
   free(remove);
   if(d->fim==NULL){
        d->inicio=NULL;
   }
   else{
        d->fim->prox=NULL;
   }
   return save;

}