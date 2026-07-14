#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node*direita;
    struct node*esquerda;
    struct node*pai;
}node;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

node*create_arvore(int val,node*esquerda,node*direita){
    node*raiz=calloc(1,sizeof(node));
    raiz->val=val;
    raiz->direita=direita;
    raiz->esquerda=esquerda;
    return raiz;
}

node*adiciona_no(node*raiz,int val){
    if(raiz==NULL){
        node*n=create_node(val);
        return n;
    }
    if(val<raiz->val){
        raiz->esquerda=adiciona_no(raiz->esquerda,val);
        raiz->esquerda->pai=raiz;
    }
    else{
        raiz->direita=adiciona_no(raiz->direita,val);
        raiz->direita->pai=raiz;
    }
    return raiz;
}

node*procura_no(node*raiz,int val){
    if( raiz==NULL || raiz->val==val){
        return raiz;
    }
    if(val<raiz->val){
        return procura_no(raiz->esquerda, val);
    }
    else{
        return procura_no(raiz->direita, val);
    }
}

node*minimo(node*raiz){
    if(raiz==NULL || raiz->esquerda==NULL){
        return raiz;
    }
    return minimo(raiz->esquerda);
}

node*ancestral(node*raiz){
    if(raiz->pai==NULL){ // nao acha o sucessor
        return NULL;
    }
    if(raiz->pai->esquerda==raiz){ // tem que achar o primeiro no em que a subarvore esta a direita
        return raiz->pai;
    }
    return ancestral(raiz->pai);
}

node*sucessor(node*raiz){
    if(raiz->direita!=NULL){
        return minimo(raiz->direita);
    }
    else
        return ancestral(raiz);
}

node*maximo(node*raiz){
    if(raiz==NULL || raiz->direita==NULL){
        return raiz;
    }
    return maximo(raiz->direita);
}

node*remove_no(node*raiz, int val){
    if(raiz==NULL){
        return NULL;
    }
    if(val==raiz->val){
        if(raiz->direita==NULL && raiz->esquerda==NULL){
            free(raiz);
            return NULL;
        }
        if(raiz->direita!=NULL && raiz->esquerda!=NULL){
            node*aux=maximo(raiz->esquerda);
            int save=aux->val;
            aux->val=raiz->val;
            raiz->val=save;
            raiz->esquerda=remove_no(raiz->esquerda,val);
            return raiz;
        }
        else{
            node*save;
            if(raiz->direita!=NULL){
                save=raiz->direita;
                raiz->direita->pai=raiz->pai;

            }
            else{
                save=raiz->esquerda;
                raiz->esquerda->pai=raiz->pai;
            }
            free(raiz);
            return save;
        }
    }
    if(val<raiz->val){
        raiz->esquerda=remove_no(raiz->esquerda, val);
    }
    else{
         raiz->direita=remove_no(raiz->direita, val);
    }
    return raiz;
}
