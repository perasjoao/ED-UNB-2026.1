#include <stdio.h>
#include <stdlib.h>


typedef struct node{
    int val;
    struct node*direita;
    struct node*esquerda;
}node;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

node*crate_arvore(int val,node*esquerda,node*direita){
    node*raiz=create_node(val);
    raiz->direita=direita;
    raiz->esquerda=esquerda;
    return raiz;
}

node*procura_no(node*raiz,int val){
    if(raiz->val==val || raiz==NULL){
        return raiz;
    }
    node*esquerda=procura_no(raiz->esquerda,val);
    if(esquerda!=NULL){
        return esquerda;
    }
    return procura_no(raiz->direita, val);
}

int conta_no(node*raiz){
    if(raiz==NULL){
        return 0;
    }
    return conta_no(raiz->esquerda)+conta_no(raiz->direita)+1;
}

int altura(node*raiz){
    if(raiz==NULL){
        return 0;
    }
    int h_esquerda=altura(raiz->esquerda);
    int h_direita=altura(raiz->direita);
    if(h_direita>h_esquerda){
        return h_direita+1;
    }
    else{
        return h_esquerda+1;
    }
}

void imprime_pre_ordem(node*raiz){
    if(raiz==NULL){
        return;
    }
    printf("%d ", raiz->val);
    imprime_pre_ordem(raiz->esquerda);
    imprime_pre_ordem(raiz->direita);
}

void imprime_pos_ordem(node*raiz){
     if(raiz==NULL){
        return;
    }
    imprime_pre_ordem(raiz->esquerda);
    imprime_pre_ordem(raiz->direita);
    printf("%d ", raiz->val);
}
void imprime_in_ordem(node*raiz){
     if(raiz==NULL){
        return;
    }
    imprime_pre_ordem(raiz->esquerda);
    printf("%d ", raiz->val);
    imprime_pre_ordem(raiz->direita);
}
