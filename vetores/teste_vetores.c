#include <stdio.h>
#include <stdlib.h>

typedef struct vetor{
    int*data;
    int capacidade;
    int n;
}vetor;

vetor* create_vetor(int capacidade){
    vetor*v=calloc(1,sizeof(vetor));
    v->data=calloc(capacidade,sizeof(int));
    v->capacidade=capacidade;

    return v;
}

void destroy(vetor*v){
    free(v->data);
    free(v);
}

void aumenta_vetor(vetor*v){
    int*save=v->data;
    v->capacidade*=2;
    v->data=calloc(v->capacidade,sizeof(int));
    for(int i=0; i<v->n; i++){
        v->data[i]=save[i];
    }
}   

void diminui_vetor(vetor*v){
    int*save=v->data;
    v->capacidade/=2;
    v->data=calloc(v->capacidade,sizeof(int));
    for(int i=0; i<v->n; i++){
        v->data[i]=save[i];
    }
}

void add_vetor(vetor*v, int val){
    if(v->n==v->capacidade){
        aumenta_vetor(v);
    }
    v->data[v->n++]=val;
}

void remove_vetor(vetor*v, int posicao){
    if(v->n==v->capacidade/4){
        diminui_vetor(v);
    }
    v->data[posicao]=v->data[v->n-1];
    v->n--;
}

void add_order(vetor*v,int val){
    if(v->n==v->capacidade){
        aumenta_vetor(v);
    }
    int i;
    for(i=v->n-1;i>=0 && v->data[i]>val; i--){
        v->data[i+1]=v->data[i];
    }
    v->data[i+1]=val;
    v->n++;
}

void remove_order(vetor*v, int posicao){
    if(v->n==v->capacidade/4){
        diminui_vetor(v);
    }
    for(int i=posicao; i<v->n-1; i++){
        v->data[i]=v->data[i+1];
    }
    v->n--;
}

void imprime_vetor(vetor*v){
    printf("[");
    for(int i=0; i<v->n;i++){
        printf("%d, ", v->data[i]);
    }
    puts("]");
}

int main(){
    vetor*v=create_vetor(4);
    add_order(v,4);
    add_order(v,3);
    add_order(v,2);
    add_order(v,1);

    imprime_vetor(v);

    printf("CAPACIDADE: %d\n", v->capacidade);

    remove_order(v,0);

    printf("CAPACIDADE: %d\n", v->capacidade);

    imprime_vetor(v);



    return 0;
}