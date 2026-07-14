#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    struct node*next;
    int val;
}node;

typedef struct stack{
    node*top;
}stack;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;

    return n;
}

node* create_stack(){
    stack*s=calloc(1,sizeof(stack));
    return s;
}

void stack_push(stack*s, int val){
    node*n=create_node(val);
    n->next=s->top;
    s->top=n;
}

int stack_pop(stack*s){
    int save=s->top->val;
    node*remove=s->top;
    s->top=s->top->next;
    free(remove);
    return save;
}




