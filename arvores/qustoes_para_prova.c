#include<stdio.h>
#include<stdlib.h>

typedef struct no *p_no;

struct no {
	int chave;
	p_no esq, dir;
};

p_no inserir(p_no raiz, int x) {
	p_no novo;
	if (raiz == NULL) {
		novo = malloc(sizeof(struct no));
		novo->esq = novo->dir = NULL;
		novo->chave = x;
		return novo;
	}
	if (x < raiz->chave)
		raiz->esq = inserir(raiz->esq, x);
	else
		raiz->dir = inserir(raiz->dir, x);
	return raiz;
}

int numero_nos(p_no raiz){
    if(raiz==NULL){
        return 0;
    }
    return numero_nos(raiz->dir)+numero_nos(raiz->esq)+1;
}

int altura(p_no raiz){
    if(raiz==NULL){
        return 0;
    }
    int h_esquerda=altura(raiz->esq);
    int h_direita=altura(raiz->dir);
    if(h_direita>h_esquerda){
        return h_direita+1;
    }
    return h_esquerda+1;
}

void inordem(p_no raiz){
    if(raiz==NULL){
        return;
    }
    inordem(raiz->esq);
    printf("%d ",raiz->chave);
    inordem(raiz->dir);
}

int folhas(p_no raiz){
    if(raiz==NULL){
        return 0;
    }
    if(raiz->dir==NULL && raiz->esq==NULL){
        return 1;
    }
    return folhas(raiz->dir)+folhas(raiz->esq);
}

p_no buscar(p_no raiz, int chave){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->chave==chave){
        return raiz;
    }
    if(chave<raiz->chave){
        return buscar(raiz->esq, chave);
    }
    return buscar (raiz->dir, chave);
}

p_no minimo(p_no raiz){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->esq==NULL){
        return raiz;
    }
    return minimo(raiz->esq); 
}

p_no remove_rec(p_no raiz, int chave){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->chave==chave){
        if(raiz->dir==NULL && raiz->esq==NULL){
            free(raiz);
            return NULL;
        }
        if(raiz->dir!=NULL && raiz->esq!=NULL){
            p_no novo=minimo(raiz->dir);
            int aux=novo->chave;
            novo->chave=raiz->chave;
            raiz->chave=aux;
            raiz->dir=remove_rec(raiz->dir,novo->chave);
            return raiz;
        }
        else{
            p_no save;
            if(raiz->dir!=NULL){
                save=raiz->dir;
            }
            else{
                save=raiz->esq;
            }
            free(raiz);
            return save;
        }
    }
    if(chave<raiz->chave){
        raiz->esq=remove_rec(raiz->esq,chave);
    }
    else{
        raiz->dir=remove_rec(raiz->dir,chave);
    }
    return raiz;
}

p_no remove_sucessor(p_no raiz){
    p_no x=minimo(raiz->dir);
    return remove_rec(raiz,x->chave);
}