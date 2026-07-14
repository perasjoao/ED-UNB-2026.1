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
		novo->dado = x;
		return novo;
	}
	if (x < raiz->dado)
		raiz->esq = inserir(raiz->esq, x);
	else
		raiz->dir = inserir(raiz->dir, x);
	return raiz;
}

int numero_nos(p_no raiz){
    if(raiz==NULL){
        return 0;
    }
    return numero_nos(raiz->esq)+numero_nos(raiz->dir)+1;
}

int altura(p_no raiz){
    if(raiz==NULL){
        return 0;
    }
    int h_esquerda=altura(raiz->esq);
    int h_dir=altura(raiz->dir);
    if(h_dir>h_esquerda){
        return h_dir+1;
    }
    else{
        return h_esquerda+1;
    }
}

void inordem(p_no raiz){
    if(raiz==NULL){
        return;
    }
    inordem(raiz->esq);
    printf("%d ", raiz->dado);
    inordem(raiz->dir);
}

int folhas(p_no raiz){
    if(raiz==NULL){
        return 0;
    }
    if(raiz->esq==NULL && raiz->dir==NULL){
        return 1;
    }
    return folhas(raiz->esq)+folhas(raiz->dir);
}

p_no buscar(p_no raiz, int chave){
    if(raiz==NULL){
        return NULL;
    }
    if(raiz->chave==chave){
        return raiz;
    }
    if(chave<raiz->chave){
        return buscar(raiz->esq,chave);
    }
    else{
        return buscar(raiz->dir,chave);
    }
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

p_no remover_rec(p_no raiz, int chave){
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
            raiz->dir=remover_rec(raiz->dir,novo->chave);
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
        raiz->esq=remover_rec(raiz->esq,chave);
    }
    else{
        raiz->dir=remover_rec(raiz->dir,chave);
    }
    return raiz;
}

void remover_sucessor(p_no raiz){
    p_no x=minimo(raiz->dir);
    raiz->dir=remover_rec(raiz->dir,x->chave);
    return;    
}