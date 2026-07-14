#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node*next;
}node;

typedef struct pilha{
    node*top;
    node*min;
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

void push_min(pilha*p, int val){
    node*n=create_node(val);
    n->next=p->min;
    p->min=n;
}

void push(pilha*p, int val){
    node*n=create_node(val);
    
    if(p->min==NULL || n->val<=p->min->val){
        push_min(p,n->val);
    }
    n->next=p->top;
    p->top=n;
}

void pop_min(pilha*p){
    node*remove=p->min;
    p->min=p->min->next;
    free(remove);
}

int pop(pilha*p){
    int save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    if(remove->val==p->min->val){
        pop_min(p);
    }
    free(remove);
    return save;
}

int min(pilha*p){
    return p->min->val;
}

void print_pilha(pilha*p){
    node*q=p->top;
    while(q!=NULL){
        printf("%d -> ", q->val);
        q=q->next;
    }
    puts("");
}

int main(){
    pilha*p=create_pilha();
    push(p,-1);
    push(p,1);
    push(p,-2);
    print_pilha(p);
    int popado=pop(p);
   printf("%d\n", min(p));
}