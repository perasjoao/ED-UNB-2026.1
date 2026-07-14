#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node* i;
    struct node* prev;
}node;

typedef struct{
    node*inicio;
    node*fim;
    int size;
}list;

list* create_list(){
    list*l=calloc(1,sizeof(list));
    return l;
}

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

int list_is_void(list*l){
    if(!l->size)
        return 1;
    return 0;
}

void add_list_top(list*l, int val){
    node*n=create_node(val);
    if(list_is_void(l)){
        l->fim=n;
    }
    else{
        l->inicio->prev=n;
    }
    n->i=l->inicio;
    l->inicio=n;
    l->size++;
}

void add_list_end(list*l, int val){
    node*n=create_node(val);
    if(list_is_void(l)){
        l->inicio=n;
    }
    else{
        l->fim->i=n;
    }
        n->prev=l->fim;
        l->fim=n;
        l->size++;
}

void remove_list(list*l, int val){
    node*p=l->inicio;
    while(p!=NULL && p->val!=val){
        p=p->i;
    }
    if(p!=NULL){
        if(l->fim==p){
            l->fim=p->prev;
        }
        if(l->inicio==p){
            l->inicio=p->i;
        }
        else{
            p->prev->i=p->i;
        }
        free(p);
    }
    l->size--;
}

void print_list(list*l){
    node*p=l->inicio;
    while(p!=NULL){
        printf("%d -> ",p->val);
        p=p->i;
    }
    printf("NULL\n");
}

int main(void){
    list*l=create_list();
    add_list_end(l,3);
    add_list_top(l,2);
    add_list_top(l,1);
    print_list(l);
    remove_list(l,1);
    print_list(l);
}