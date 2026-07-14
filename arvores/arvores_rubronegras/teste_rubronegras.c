#include <stdio.h>
#include <stdlib.h>

enum Cor {PRETO,VERMELHO};

typedef struct node{
    int val;
    struct node *dir,*esq;
    enum Cor cor;
}node;

node*create_arvore(int val,node*esq,node*dir){
    node*raiz=calloc(1,sizeof(node));
    raiz->cor=PRETO;
    raiz->val=val;
    raiz->dir=dir;
    raiz->esq=esq;
    return raiz;
}

int eh_vermelho(node*a){
    if(a==NULL){
        return 0;
    }
    return a->cor==VERMELHO;
}

int eh_preto(node*a){
    if(a==NULL){
        return 1;
    }
    return a->cor==PRETO;
}

node*rotaciona_esquerda(node*a){
    node*x=a->dir;
    a->dir=x->esq;
    x->esq=a;
    x->cor=a->cor;
    a->cor=VERMELHO;
    return x;
}

node*rotaciona_direita(node*a){
    node*x=a->esq;
    a->esq=x->dir;
    x->dir=a;
    x->cor=a->cor;
    a->cor=VERMELHO;
    return x;
}

void sobe_vermelho(node*a){
    a->cor=VERMELHO;
    a->dir->cor=PRETO;
    a->esq->cor=PRETO;
}

node*adicionar(node*raiz,int val){
    if(raiz==NULL){
        node*n=calloc(1,sizeof(node));
        n->val=val;
        n->cor=VERMELHO;
        return n;
    }
    if(val<raiz->val){
        raiz->esq=adicionar(raiz->esq,val);
    }
    else{
        raiz->dir=adicionar(raiz->dir,val);
    }
    if(eh_preto(raiz->esq) && eh_vermelho(raiz->dir)){
        raiz=rotaciona_esquerda(raiz);
    }
    if(eh_vermelho(raiz->esq) && eh_vermelho(raiz->esq->esq)){
        raiz=rotaciona_direita(raiz);
    }
    if(eh_vermelho(raiz->dir) && eh_vermelho(raiz->esq)){
        sobe_vermelho(raiz);
    }
    return raiz;
}