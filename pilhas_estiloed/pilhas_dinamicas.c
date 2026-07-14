#include <stdio.h>
#include <stdlib.h>
typedef struct node{
    int val;
    struct node*next;
}node;

typedef struct stack{
    node*top;
}stack;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

stack* create_stack(){
    stack*s=calloc(1,sizeof(stack));
    return s;
}

void destroy(stack**s_ref){
    stack*s=*s_ref;
    node*p=s->top;
    node*aux=p;
        while(p!=NULL){
            aux=p->next;
            free(p);
            p=aux;
        }
        free(s);
        *s_ref=NULL;
}

void stack_push(stack*s, int val){
    node*n=create_node(val);
    n->next=s->top;
    s->top=n;
}

int stack_peek(stack*s){
    if(s->top==NULL){
        puts("pilha esta vazia!");
        return -1;
    }
    return s->top->val;
}

int stack_pop(stack*s){
    if(s->top==NULL){
        puts("a pilha esta vazia!");
        return -1;
    }
    int save=s->top->val;
    node*remove=s->top;
    s->top=s->top->next;
    free(remove);
    return save;
}

void print_list(stack*s){
    node*p=s->top;
    while(p!=NULL){
        printf("%d -> ",p->val);
        p=p->next;
    }
    puts("NULL");
}

int main(){
    stack*s=create_stack();
    stack_push(s,4);

    print_list(s);

    int popado=stack_pop(s);

    printf("popado= %d\n", popado);
    print_list(s);
    return 0;
}
