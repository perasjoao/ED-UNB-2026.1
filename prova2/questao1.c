#include <stdio.h>
#include <stdlib.h>

typedef struct no *p_no;

struct no {
	int dado;
	p_no prox;
};

struct pilha {
	p_no topo;
};

typedef struct pilha *p_pilha;

p_pilha criar_pilha () {
	p_pilha p;
	p = malloc(sizeof(struct pilha));
	p->topo = NULL;
	return p;
}

void empilha(p_pilha p, int valor){
    p_no node=calloc(1,sizeof(node));
    node->dado=valor;
    node->prox=NULL;
    node->prox=p->topo;
    p->topo=node;
}

int desempilha(p_pilha p) {
    int save=p->topo->dado;
    p_no remove=p->topo;
    p->topo=p->topo->prox;
    free(remove);
    return save;
}
