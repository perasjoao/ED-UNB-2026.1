#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    node*next;
}node;

typedef struct fila{
    node*inicio;
    node*fim;
}fila;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

void enqueue(fila*f, int val){
    
}