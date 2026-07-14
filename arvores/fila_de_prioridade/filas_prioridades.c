#include <stdio.h>
#include <stdlib.h>
typedef struct fila_prioridade{
    int*dado;
    int tamanho, capacidade;
}fila_prioridade;

void troca(int*a,int*b){
    int x=*a;
    *a=*b;
    *b=x;
}

void insere(fila_prioridade*fp,int val){
    fp->dado[fp->tamanho]=val;
    fp->tamanho++;
    sobe_heap(fp,fp->tamanho-1);
}

void sobe_heap(fila_prioridade*fp, int n){
    if(n==0){
        return;//ja é a raiz
    }
    if(fp->dado[n]>fp->dado[(n-1)/2]){
        troca(&fp->dado[n],&fp->dado[(n-1)/2]); // ve se o pai é menor, se sim tem que trocar
        sobe_heap(fp,(n-1)/2); // sobe verificando se depois da troca ele ta no lugar certo;
    }
    return;
}

void desce_heap(fila_prioridade*fp,int n){
    int maior=n;
    int esq=2*n+1;
    int dir=2*n+2;
    // tem que verificar se o possivel filho esta na arvore, se nao nao tem porque comparar ele
    if(dir < fp->tamanho && fp->dado[dir]>fp->dado[maior]){
        maior=dir;
    }
    if(esq < fp->tamanho && fp->dado[esq]>fp->dado[maior]){
        maior=esq;
    }
    if(maior!=n){
        troca(&fp->dado[n], &fp->dado[maior]);
        desce_heap(fp,maior);
    }
    return;
}

int extrai_maximo(fila_prioridade*fp){
    int save=fp->dado[0];
    troca(&fp->dado[0],&fp->dado[fp->tamanho-1]);
    fp->tamanho--;
    desce_heap(fp,0);
    return save;
}

void muda_prioridade(fila_prioridade*fp,int n,int att){
    if(att>fp->dado[n]){
        fp->dado[n]=att;
        sobe_heap(fp,n);
    }
    else{
        fp->dado[n]=att;
        desce_heap(fp,n);
    }
}

