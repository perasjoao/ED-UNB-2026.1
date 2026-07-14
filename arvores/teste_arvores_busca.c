#include <stdio.h>
#include <stdlib.h>
typedef struct node{
    int val;
    struct node *esq,*dir,*pai;
}node;

node*criar_arvore(int val, node*esq,node*dir){
    node*raiz=calloc(1,sizeof(node));
    raiz->val=val;
    raiz->esq=esq;
    raiz->dir=dir;
    return raiz;
}

node*minimo(node*raiz){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->esq==NULL){
        return raiz;
    }
    return minimo(raiz->esq);
}
node*ancestral_a_direita(node*x){
    if(x==NULL){
        return x;
    }
    if(x->pai==NULL){
        return NULL;
    }
    if(x->pai->esq==x){
        return x->pai;
    }
    return ancestral_a_direita(x->pai);
}


node*sucessor(node*x){
    if(x->dir!=NULL){
        return minimo(x->dir);
    }
    return ancestral_a_direita(x);
}
