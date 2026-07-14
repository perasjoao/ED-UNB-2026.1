#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node*next;
}node;

typedef struct pilha{
    node*top;
}pilha;

typedef struct fila{
    node*inicio;
    node*fim;
}fila;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

pilha*create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

fila*create_fila(){
    fila*f=calloc(1,sizeof(fila));
    f->inicio=NULL;
    return f;
}

void push(pilha*p, int val){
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

void enqueue(fila*f, int val){
   node*n=create_node(val);
   if(f->inicio==NULL){
    f->inicio=n;
   }
   else{
    f->fim->next=n;
   }
   f->fim=n;
}


int dequeue(fila*f){
    int save=f->inicio->val;
    node*remove=f->inicio;
    f->inicio=f->inicio->next;
    free(remove);
    if(f->inicio==NULL){
        f->fim=NULL;
    }
    return save;
}

void invert(fila*f,int k){
    fila*reserva=create_fila();
    pilha*aux=create_pilha();
    int cont=0;
    while(cont<k){
        push(aux,dequeue(f));
        cont++;
    }
    while(f->inicio!=NULL){
        enqueue(reserva,dequeue(f));
    }
    while(cont>0){
        enqueue(f,pop(aux));
        cont--;
    }
    while(reserva->inicio!=NULL){
        enqueue(f,dequeue(reserva));
    }
}

void print_fila(fila*f){
    node*p=f->inicio;
    while(p!=NULL){
        printf("%d -> ", p->val);
        p=p->next;
    }
    puts("NULL");
}

int main(){
    fila*f=create_fila();
    enqueue(f,1);
    enqueue(f,2);
    enqueue(f,3);
    enqueue(f,4);
    enqueue(f,5);
    enqueue(f,6);
    print_fila(f);
    invert(f,4);
    print_fila(f);

    return 0;
}