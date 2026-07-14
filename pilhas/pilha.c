#include <stdio.h>
#include <stdlib.h>

typedef struct pilha{
    struct pilha* topo;
    struct pilha*base;
}pilha;

typedef struct node{
    int val;
    struct node*i;
}node;

pilha* create_stack(){
    pilha*p=calloc(1,sizeof(pilha));
        return p;
}

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

void destroy_pilha(pilha**p_ref){
    pilha*p=*p_ref;
    node*n=p->base;
    node*aux=NULL;
    while(p!=NULL){
        aux=n->i;
        free(n);
        n=aux;
    }
    free(p);
    *p_ref=NULL;
}

void pilha_push(pilha*p,int val){
    node*n=create_node(val);
    
}

