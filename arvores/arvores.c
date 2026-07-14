#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node*direita;
    struct node*esquerda;
}no_arvore;


no_arvore*create_node(int val){
    no_arvore*n=calloc(1,sizeof(no_arvore));
    n->val=val;
    return n;
}

no_arvore* create_arvore(){
    return NULL;
}

no_arvore* inseriri(no_arvore*raiz,int val){
    if(raiz==NULL){
        no_arvore*n=create_node(val);
        return n;
    }
    if(val>=raiz->val){
        raiz->direita=inseriri(raiz->direita,val);
    }
    if(val<raiz->val){
        raiz->esquerda=inseriri(raiz->esquerda,val);
    }
    return raiz;
}

void emprime_arvore(no_arvore*raiz){
    if(raiz==NULL){
        return;
    }
    printf("%d ", raiz->val);
    emprime_arvore(raiz->esquerda);
    emprime_arvore(raiz->direita);
}


void emprime_ordenado(no_arvore*raiz){
    if(raiz==NULL){
        return;
    }
    emprime_ordenado(raiz->esquerda);
    printf("%d ", raiz->val);
    emprime_ordenado(raiz->direita);
}
int main(){
    no_arvore*arvore=create_arvore(); // a arvore é um ponteiro para raiz;
    arvore=inseriri(arvore,30);
    arvore=inseriri(arvore,10);
    arvore=inseriri(arvore,50);
    arvore=inseriri(arvore,15);
    emprime_arvore(arvore);
    puts("");
    emprime_ordenado(arvore);

}