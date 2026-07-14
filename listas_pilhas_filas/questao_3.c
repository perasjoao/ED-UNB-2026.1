#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node* next;
}node;

typedef struct pilha{
    node*top;
    node*max;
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

int seek(pilha*p){
    return p->top;
}

int max(pilha*p){
    return p->max;
}

void push(pilha*p, int val){
    node*n=create_node(val);
    if(n->val>max(p)){
        p->max=n;
    }
    n->next=p->top;
    p->top=n;
}

int pop(pilha*p){ //oque fazer quando popar o maximo sem precisar percorrer a pilha para ficar O(n)
    
}