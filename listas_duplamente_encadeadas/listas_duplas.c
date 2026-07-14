#include <stdio.h>
#include <stdlib.h>

typedef struct node_{
    int val;
    struct node_*next;
    struct node_*prev;
}node;

typedef struct{
    int size;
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

void add_list_top_nao_simples(list*l, int val){
    node*n=create_node(val);
    
    if(l->size==0){
        l->inicio=n;
        l->fim=n;
        l->size++;
        return;
    }
    
    n->next=l->inicio;
    l->inicio->prev=n;
    l->inicio=n;
    l->size++;
    
}

void add_list_top(list*l, int val){
    node*n=create_node(val);

    n->next=l->inicio;

    if(l->size==0){
        l->fim=n;
    }
    else{
        l->inicio->prev=n;
    }

    l->inicio=n;
    l->size++;
}

void add_list_end(list*l, int val){
    node*n=create_node(val);
    if(l->size==0){
        l->inicio=n;
    }
    else{
        l->fim->next=n;
    }
    n->prev=l->fim;
    l->fim=n;
    l->size++;
}

void remove_list(list*l, int val){
    node*p=l->inicio;
        while(p!=NULL && p->val!=val){
            p=p->next;
        }
        if(p!=NULL){
            if(l->fim==p){
                l->fim=p->prev;
            }
            if(l->inicio==p){
                l->inicio=p->next;
            }
            else{
                p->prev->next=p->next;
            }
            free(p);
        }
        l->size--;
}

void print_list(list*l){
    node*p=l->inicio;
    while(p!=NULL){
        printf("%d -> ",p->val);
        p=p->next;
    }
    printf("NULL\n");
}

void print_list_invert(list*l){
    node*p=l->fim;
    while(p!=NULL){
        printf("%d <- ", p->val);
        p=p->prev;
    }
    printf("NULL\n");
}


void destroy_list(list** list_ref){
    list*l=*list_ref;
    node*p=l->inicio;
    node*aux=l->inicio;
    while(p!=NULL){
        aux=p->next;
        free(p);
        p=aux;
    }
    free(l);
    *list_ref=NULL;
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