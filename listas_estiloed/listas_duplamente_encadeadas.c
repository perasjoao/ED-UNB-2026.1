#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    struct node*i;
    struct node*prev;
    int val;
}node;

typedef struct list{
    node*fim;
    node*inicio;
}list;

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

list* create_list(){
    list*l=calloc(1,sizeof(list));
    return l;
}

void add_list_top(list*l,int val){
    node*n=create_node(val);
    if(l->fim==NULL && l->inicio==NULL){
        l->fim=n;
    }
    else{
        l->inicio->prev=n;
    }
    n->i=l->inicio;
    l->inicio=n;
}

void remove_list(list*l, int val){
    node*p=l->inicio;
        while(p!=NULL && p->val!=val){
            p=p->i;
        }
        if(p!=NULL){
            if(p==l->fim){
                l->fim=p->prev;
            }
            if(p==l->inicio){
                l->inicio=p->i;
            }
            else{
                p->prev->i=p->i;
                free(p);
            }
        }
}

void add_list_order(list*l, int val){

    node*n=create_node(val);

    if(l->fim==NULL && l->inicio==NULL){
        l->fim=n;
        l->inicio=n;
        return;
    }
    node*p=l->inicio;
        while(p->val<val && p->i!=NULL){
            p=p->i;
        }
       if(p==l->inicio){
          n->i=p;
          p->prev=n;
          l->inicio=n;
          return;
       }
       if(p==l->fim){
            p->prev->i=n;
            n->prev=p->prev;
            n->i=p;
            p->prev=n;
            return;
       }
       p->prev->i=n;
       n->i=p;
       n->prev=p;
       p->prev=n;
       return;
        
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
    add_list_top(l,6);
    add_list_top(l,5);
    add_list_top(l,4);
    print_list(l);
    add_list_order(l,3);
    print_list(l);
    return 0;
}