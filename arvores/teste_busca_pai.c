#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node *esquerda,*direita,*pai;
}node;

node* create_arvore(int val, node*esquerda, node*direita){
    node*raiz=calloc(1,sizeof(node));
    raiz->val=val;
    raiz->direita=direita;
    raiz->esquerda=esquerda;
    return raiz;
}

node*adiciona(node*raiz,int val){
    if(raiz==NULL){
        node*n=calloc(1,sizeof(node));
        n->val=val;
        return n;
    }
    if(val<raiz->val){
        raiz->esquerda=adiciona(raiz->esquerda,val);
        raiz->esquerda->pai=raiz;
    }
    else{
        raiz->direita=adiciona(raiz->direita,val);
        raiz->direita->pai=raiz;
    }
    return raiz;
}

node*procura_sem_ordem(node*raiz, int val){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->val==val){
        return raiz;
    }
    node*achei_na_esquerda=procura_sem_ordem(raiz->esquerda,val);
    if(achei_na_esquerda!=NULL){
        return achei_na_esquerda;
    }
    return procura_sem_ordem(raiz->direita,val);
}

node* procura_no(node*raiz,int val){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->val==val){
        return raiz;
    }
    if(val<raiz->val){
        return procura_no(raiz->esquerda, val);
    }
    else{
        return procura_no(raiz->direita,val);
    }
}

int numero_nos(node*raiz){
    if(raiz==NULL){
        return 0;
    }
    return numero_nos(raiz->direita) + numero_nos(raiz->esquerda)+1;
}

int conta_folha(node*raiz){
    if(raiz==NULL){
        return 0;
    }
    if(raiz->direita==NULL && raiz->esquerda==NULL){
        return 1;
    }
    return conta_folha(raiz->direita)+conta_folha(raiz->esquerda);
}

node*minimo(node*raiz){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->esquerda==NULL){
        return raiz;
    }
    return minimo(raiz->esquerda);
}

node*ancestral_a_esquerda(node*x){
    if(x==NULL){
        return NULL;
    }
    if(x->pai==NULL){
        return NULL;
    }
    if(x->pai->esquerda==x){
        return x->pai;
    }
    ancestral_a_esquerda(x->pai);
}

node*sucessor(node*x){
    if(x->direita!=NULL){
        return minimo(x->direita);
    }
    return ancestral_a_esquerda(x);
}