#include <stdio.h>
#include <stdlib.h>

typedef struct vetor{
    int*dada;
    int capacidade;
    int n;
}vetor;

vetor* create_vetor(int capacidade){
    vetor*v=calloc(1,sizeof(vetor));
    v->capacidade=capacidade;
    v->dada=calloc(capacidade,sizeof(int));
    return v;
}
void destroy_vetor(vetor*v){
    free(v->dada);
    free(v);
}
void aumenta_vetor(vetor*v){
    int*save=v->dada;
    v->dada=calloc(v->capacidade*2,sizeof(int));
    for(int i=0; i<v->n; i++){
        v->dada[i]=save[i];
    }
    free(save);
    v->capacidade*=2;
}

void diminui_vetor(vetor*v){
    int*save=v->dada;
    v->dada=calloc(v->capacidade/2,sizeof(int));
    for(int i=0; i<v->n; i++){
        v->dada[i]=save[i];
    }
    free(save);
    v->capacidade/=4;
}

int acha_valor(vetor*v, int val){
    int i;
    for(i=0; i<v->n && v->dada[i]!=val; i++);
    if(v->dada[i]!=val){
        return -1;
    }
    return i;
}

void add_order(vetor*v, int val){
    if(v->n==v->capacidade){
        aumenta_vetor(v);
    }
    int i;
    for(i=v->n-1;i>=0 && v->dada[i]>val;i--){
        v->dada[i+1]=v->dada[i];
    }
    v->dada[i+1]=val;
    v->n++;
}

//[1,2,3,4,5]  [1,2,4,5,5]
void add(vetor*v,int val){
    if(v->n==v->capacidade){
        aumenta_vetor(v);
    }
    v->dada[v->n++]=val;
}

void remove_vetor(vetor*v, int val){
    if(v->n==v->capacidade/4){
        diminui_vetor(v);
    }
    int i=acha_valor(v,val);
    v->dada[i]=v->dada[v->n-1];
    v->n--;
}

void remove_order(vetor*v,int val){
    if(v->n==v->capacidade/4){
        diminui_vetor(v);
    }
    int i=acha_valor(v,val);
    for(;i<v->n-1;i++){
        v->dada[i]=v->dada[i+1];
    }
    v->n--;
}

void printa_vetor(vetor*v){
    printf("[");
    for(int i=0; i<v->n;i++){
        printf("%d ,", v->dada[i]);
    }
    puts("]");
}

int main(){
vetor*v=create_vetor(5);
    add_order(v,3);
    add_order(v,4);
    add_order(v,1);
    add_order(v,5);
    add_order(v,2);

    printa_vetor(v);
    
    remove_order(v,5);

    printa_vetor(v);

    return 0;
}