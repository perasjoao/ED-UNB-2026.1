#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//uma pilha monotonica ela sempre mantem uma ordem ordenada entre os elementos
//por exemplo, se o elemento do topo for menor que o que eu quero colocar,
//eu vou dando pop ate que o meu elemento seja o menor da pilha e ele esteja no topo

typedef struct node{
    int val;
    struct node* next;
}node;

typedef struct pilha{
    node*top;
    int size;
}pilha;

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

pilha* create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

void destroy(pilha*q){
    node*p=q->top;
    node*aux;
    while(p!=NULL){
        aux=p->next;
        free(p);
        p=aux;
    }
    free(q);
}

bool empty(pilha*p){
    if(p->top==NULL)
        return true;
    return false;
}

int seek(pilha*p){
    return p->top->val;
}

void push(pilha*p, int val){
    node*n=create_node(val);
    n->next=p->top;
    p->top=n;
    p->size++;
}

int pop(pilha*p){
    int save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    p->size--;
    return save;
}

int* menor_a_esquerda(int*v, int n){
    pilha*minimos=create_pilha();
    int* vetor=calloc(n,sizeof(int));
    for(int i=0; i<n; i++){
      while(!empty(minimos) && seek(minimos)>=v[i]){
        pop(minimos);
      }
      if(empty(minimos)){
        vetor[i]=-1;
      }
      else{
        vetor[i]=seek(minimos);
      }
      push(minimos,v[i]);
    }
    destroy(minimos);
    return vetor;
}

int maior_area(int*v, int n){
    
}



void print(int*v, int n){
    printf("[");
    for(int i=0; i<n; i++){
        printf("%d, ", v[i]);
    }
    puts("]");
}

int main(){
    int v[]={4,5,2,10,8};
    print(v,5);
    int*m=menor_a_esquerda(v,5);
    print(m,5);
}