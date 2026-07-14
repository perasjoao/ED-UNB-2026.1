#include<stdio.h>
#include <stdlib.h>

typedef struct vetor *p_vetor;

typedef struct vetor{
    int* dados;
    int capacidade; 
    int n;
}vetor;

p_vetor cria_vetor(int capacidade){
    vetor*v=calloc(1,sizeof(vetor));
    v->dados=calloc(capacidade,sizeof(int));
    v->capacidade=capacidade;
    return v;
}

void adiciona_elemento(vetor*v, int val){
    int i;
    for(i=v->n-1;i>=0 && v->dados[i]>val;i--){
        v->dados[i+1]=v->dados[i];
    }
    v->dados[i+1]=val;
    v->n++;
}

void imprime_vetor(vetor*v){
    for(int i=0; i<v->n; i++){
        printf("%d ,", v->dados[i]);
    }
    puts("");
}

int main(){
    p_vetor v=cria_vetor(5);
    adicionar_elemento(v,3);
    adicionar_elemento(v,5);
    adicionar_elemento(v,1);
    adicionar_elemento(v,2);
    adicionar_elemento(v,4);

    imprime_vetor(v);

    return 0;
}
