#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node*next;
    struct node*prev;
}node;

typedef struct stack{
    node*top;
    node*inicio;
}stack;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}


stack* create_stack(){
    stack* s=calloc(1,sizeof(stack));
    return s;
}

void stack_push(stack*s,int val){
    node*n=create_node(val);

    if(s->top==NULL){
        s->inicio=n;
    }
    else{
        s->top->next=n;
    }
    n->prev=s->top;
    s->top=n;
}
#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node*next;
    struct node*prev;
}node;

typedef struct stack{
    node*top;
    node*inicio;
}stack;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}


stack* create_stack(){
    stack* s=calloc(1,sizeof(stack));
    return s;
}

void stack_push(stack*s,int val){
    node*n=create_node(val);

    if(s->top==NULL){
        s->inicio=n;
    }
    else{
        s->top->next=n;
    }
    n->prev=s->top;
    s->top=n;
}

int stack_pop(stack*s){
    if(s->inicio==NULL && s->top==NULL){
        printf("a pilha esta vazia!\n");
        return -1;
    }
    int save=s->top->val;

    node*remove=s->top;
    s->top=remove->prev;
    free(remove);
    if(s->top!=NULL){
        s->top->next=NULL;
    }
    else{
        s->inicio=NULL;
    }

    return save;
}

int peek(stack*s){

    if(s->top==NULL){
        puts("a pilha esta vazia!");
        return -1;
    }
    return s->top->val;
}

void print_pilha(stack*s){
    node*p=s->top;
    while(p!=NULL){
        printf("%d -> ",p->val);
        p=p->prev;
    }
    puts("");
}

int main(){
stack*s=create_stack();
    stack_push(s,3);
    stack_push(s,2);
    stack_push(s,1);

    print_pilha(s);



    int seekado=peek(s);

    printf("ACHEI: %d\n", seekado);

    return 0;
}
