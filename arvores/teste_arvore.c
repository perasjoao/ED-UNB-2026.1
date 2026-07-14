#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node *esquerda,*direita, *pai; 
}node;

node*create_arvore(int val, node*esquerda,node*direita){
    node*raiz=calloc(1,sizeof(node));
    raiz->val=val;
    raiz->esquerda=esquerda;
    raiz->direita=direita;
    return raiz;
}

node*inserir(node*raiz,int val){
    if(raiz==NULL){
        node*n=calloc(1,sizeof(node));
        n->val=val;
        return n;
    }
    if(val<raiz->val){
        raiz->esquerda=inserir(raiz->esquerda,val);
        raiz->esquerda->pai=raiz;
    }
    else{
        raiz->direita=inserir(raiz->direita,val);
        raiz->direita->pai=val;
    }
    return raiz;
}

node*procura_no(node*raiz,int val){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->val==val){
        return raiz;
    }
    if(val<raiz->val){
        return procura_no(raiz->esquerda,val);
    }
    else{
        return procura_no(raiz->direita,val);
    }
}

int conta_no(node*raiz){
    if(raiz==NULL){
        return 0;
    }
    return conta_no(raiz->esquerda) + conta_no(raiz->direita) +1;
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
    return h_esquerda+1;
}

void pre_ordem(node*raiz){
    if(raiz==NULL){
        return;
    }
    printf("%d ", raiz->val);
    pre_ordem(raiz->esquerda);
    pre_ordem(raiz->direita);
}

void in_ordem(node*raiz){
    if(raiz==NULL){
        return;
    }
    in_ordem(raiz->esquerda);
    printf("%d ", raiz->val);
    in_ordem(raiz->direita);
}

void pos_ordem(node*raiz){
    if(raiz==NULL){
        return;
    }
    pos_ordem(raiz->esquerda);
    pos_ordem(raiz->direita);
    printf("%d", raiz->val);
}

int numero_folhas(node*raiz){
    if(raiz==NULL){
        return 0;
    }
    if(raiz->direita==NULL && raiz->esquerda==NULL){
        return 1;
    }
    return numero_folhas(raiz->esquerda)+numero_folhas(raiz->direita);
}

node*apaga_folhas(node*raiz, int val){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->direita==NULL && raiz->esquerda==NULL && raiz->val==val){
        free(raiz);
        return NULL;
    }
    raiz->esquerda=apaga_folhas(raiz->esquerda,val);
    raiz->direita=apaga_folhas(raiz->direita,val);
    return raiz;
}


int compara_arvores(node*raiz1,node*raiz2){
    if(raiz1==NULL && raiz2==NULL){
        return 1;
    }
    if(raiz1==NULL || raiz2==NULL){
        return 0;
    }
    if(raiz1->val!=raiz2->val){
        return 0;
    }
    int esq_ok=compara_arvores(raiz1->esquerda,raiz2->esquerda);
    int dir_ok=compara_arvores(raiz1->direita,raiz2->direita);
    if(esq_ok==0 || dir_ok==0){
        return 0;
    }
    return 1;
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

node*maximo(node*raiz){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->direita==NULL){
        return raiz;
    }
    return maximo(raiz->direita);
}

node*ancestral(node*x){
    if(x==NULL){
        return NULL;
    }
    if(x->pai==NULL){
        return NULL;
    }
    if(x->pai->esquerda==x){
        return x->pai;
    }
    return ancestral(x->pai);
}

node*sucessor(node*raiz, node*x){
    if(x->direita!=NULL){
        return maximo(raiz->direita);
    }
    return ancestral(x);
}

node*remover(node*raiz,int val){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->val==val){
        if(raiz->direita==NULL && raiz->esquerda==NULL){
            free(raiz);
            return NULL;
        }
        if(raiz->direita!=NULL && raiz->esquerda==NULL){
            node*proximo=maximo(raiz->esquerda);
            int aux=proximo->val;
            proximo->val=raiz->val;
            raiz->val=aux;
            raiz->esquerda=remover(raiz->esquerda,val);
            return raiz;
        }
        else{
            node*save;
            node*novo;
            if(raiz->direita!=NULL){
                save=raiz;
                raiz->direita->pai=raiz->pai;
                novo=raiz->direita;
                
            }
            else{
                save=raiz;
                raiz->esquerda->pai=raiz->pai;
                novo=raiz->esquerda;
            }
            free(save);
            return novo;

        }
    }
    if(val>raiz->val){
        raiz->direita=remover(raiz->direita,val);
    }
    else{
        raiz->esquerda=remover(raiz->esquerda,val);
    }
    return raiz;
}

node*primeiro_pai_a_direita(node*x){
    if(x==NULL){
        return NULL;
    }
    if(x->pai==NULL){
        return NULL;
    }
    if(x->pai->direita==x){
        return x->pai;
    }
    return primeiro_pai_a_direita(x->pai);
}


node*antecessor(node*x){
    if(x->esquerda!=NULL){
        return maximo(x->esquerda);
    }
    return primeiro_pai_a_direita(x);
}

void imprime_inversa(node*x){
    if(x==NULL){
        return;
    }
    imprime_inversa(x->esquerda);
    imprime_inversa(x->direita);
    printf("%d ", x->val);
}

void seleciona(node*raiz, int i){
    
}