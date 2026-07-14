#include <stdio.h>
#include <stdlib.h>


typedef struct node_{
    int val;
    struct node_*next;
    struct node_*prev;
}node;

typedef struct{
    node*inicio;
    node*fim;
    int size;
}list;

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    n->next=n; // deixa mais facil de adicionar a nas listas, porque ja previni alguns erros de encadeamento
    n->prev=n;
    return n;
}

list*create_list(){
    list*l=callor(1,sizeof(list));
    return l;
}

void add_on_top(list*l, int val){
    node*n=create_node(val);
    if(l->size==0){
        l->fim=n;
    }
    else{
        l->inicio->prev=n;
        l->fim->next=n;
        n->next=l->inicio;
    }
    n->prev=l->fim;
    l->inicio=n;
    l->size++;
}

void add_on_end(list*l, int val){
    node*n=create_node(val);
    if(l->size==NULL){
        l->inicio=n;
    }
    else{
        l->fim->next=n;
        n->prev=l->fim;
        n->next=l->inicio;
        l->inicio->prev=n;
    }
     l->fim=n;
     l->size--;
}

void destroy(list* *l_ref){
    list*l=*l_ref;
    node*p=l->inicio;
    node*aux=l->inicio;
    while(p!=l->fim){
        aux=p->next;
        free(p);
        p=aux;
    }
    free(p);
    free(l);
    *(l_ref)=NULL;
}