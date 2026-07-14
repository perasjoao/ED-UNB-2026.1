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

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

fila* create_fila(){
    fila*f=calloc(1,sizeof(fila));
    return f;
}

int fila_is_empty(fila*f){
    if(f->fim==NULL && f->inicio==NULL)
        return 1;
    return 0;
}

void infilera(fila*f, int val){ // a fila começa no f.inicio e termina no f.fim, entao o primeiro a sair sempre esta no incio
    node*n=create_node(val);
    if(fila_is_empty(f)){
        f->inicio=n;
        f->fim=n;
    }
    f->fim->next=n;
    f->fim=n;
}

int desinfiliera(fila*f){
    if(fila_is_empty(f)){
        return;
    }
    node*remove=f->inicio;
    int save=f->inicio->val;
    f->inicio=remove->next;
    if(f->inicio==NULL){ // se a fila ficar vazia, eu concerto o ponteiro para o fim;
        f->fim=NULL;
    }
    free(remove);
    return save;
}