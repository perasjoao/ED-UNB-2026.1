#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node{
    int val;
    struct node*next;
}node;

typedef struct pilha{
    node*top;
}pilha;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

pilha*create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

bool vazia(pilha*p){
    return p->top==NULL;
}

int seek(pilha*p){
    return p->top->val;
}

void push(pilha*p,int val){
    node*n=create_node(val);
    n->next=p->top;
    p->top=n;
}

int pop(pilha*p){
    int save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    return save;
}

pilha*ordena_pilha(pilha*p){ //{4,5,3,2}
    pilha*ordenada=create_pilha();
    pilha*aux=create_pilha();
    while(!vazia(p)){
        while(!vazia(ordenada) && seek(ordenada)<seek(p)){
            push(aux,pop(ordenada));
        }
        push(ordenada,pop(p));
        while(!vazia(aux)){
            push(ordenada,pop(aux));
        }
    }
    free(aux);
    return ordenada;
}

void imprime_pilha(pilha*p){
    node*q=p->top;
    while(q!=NULL){
        printf("%d -> ", q->val);
        q=q->next;
    }
    puts("");
}

int main(){
    pilha*p=create_pilha();
    push(p,2);
    push(p,3);
    push(p,5);
    push(p,4);
    imprime_pilha(p);
    pilha*ordenada=ordena_pilha(p);
    imprime_pilha(ordenada);
}