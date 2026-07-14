#include <stdio.h>
#include <stdlib.h>

enum Cor {PRETO,VERMELHO};

typedef struct node{
    int val;
    struct node *squerda,*direita;
    enum Cor cor;
}node;

node* criar_avore(int val, node*esquerda,node*direita){
    node*raiz=calloc(1,sizeof(node));
    raiz->val=val;
    raiz->direita=direita;
    raiz->squerda=esquerda;
    raiz->cor=PRETO;
    return raiz;
}

int eh_vermelho(node*n){
    if(n==NULL){
        return 0;
    }
    return n->cor==VERMELHO;
}

int eh_preto(node*n){
    if(n==NULL){
        return 1;
    }
    return n->cor==PRETO;
}

node*rotaciona_esquerda(node*a){
    node*x=a->direita;
    a->direita=x->squerda;
    x->squerda=a;
    x->cor=a->cor;
    a->cor=VERMELHO;
    return x;
}

node*rotaciona_direita(node*a){
    node*x=a->squerda;
    a->squerda=x->direita;
    x->direita=a;
    x->cor=a->cor;
    a->cor=VERMELHO;
    return x;
}

void sobe_cor(node*a){
    a->cor=VERMELHO;
    a->direita->cor=PRETO;
    a->squerda->cor=PRETO;
}

node*adiciona(node*raiz, int val){
    if(raiz==NULL){
        node*n=calloc(1,sizeof(node));
        n->val=val;
        n->cor=VERMELHO;
        return n;
    }
    if(val<raiz->val){
        raiz->squerda=adiciona(raiz->squerda,val);
    }
    else{
        raiz->direita=adiciona(raiz->direita,val);
    }
    if(eh_vermelho(raiz->direita) && eh_preto(raiz->squerda)){
        raiz=rotaciona_esquerda(raiz);
    }
    if(eh_vermelho(raiz->squerda) && eh_vermelho(raiz->squerda->squerda)){
        raiz=rotaciona_direita(raiz);
    }
    if(eh_vermelho(raiz->direita) && eh_vermelho(raiz->squerda)){
        sobe_cor(raiz);
    }
    return raiz;
}

node*inserir(node*raiz, int val){
    raiz=adiciona(raiz,val);
    raiz->cor=PRETO;
    return raiz;
}