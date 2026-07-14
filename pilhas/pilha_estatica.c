#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int*data;//ponteiro para o vetor alocado dinamicamente
    int size;
    int top;
}stack;

stack* create_stack(int n){
    stack*s=calloc(1,sizeof(stack));
    int*d=calloc(n,sizeof(int));
    s->data=d;
    s->size=n;
    s->top=-1;
    return s;
}

void destoy_stack(stack** stack_ref){
    stack*s=*stack_ref;
    free(s->data);
    free(s);
    *stack_ref=NULL;
}

int stack_empty(stack*s){
    if(s->top==-1){
        return 1;
    }
    return 0;
}

int stack_full(stack*s){
    if(s->top==s->size-1){
        return 1;
    }
    return 0;
}

void stack_push(stack*s, int n){
    if(stack_full(s)){
        puts("A pilha esta cheia!");
        return;
    }
    s->data[++s->top]=n;
}

int stack_pop(stack*s){
    if(stack_empty(s)){
        puts("A pilha esta vazia!");
        return 0;
    }
    int val=s->data[s->top];
    s->data[s->top]=0;
    s->top--;
    return val;
}

int stack_peek(stack*s){
    if(stack_empty(s)){
        puts("A pilha esta vazia!");
        return 0;
    }
    return s->data[s->top];
}

void print_pilha(stack*s){
    for(int i=0; i<=s->top;i++){
        printf("%d ,",s->data[i]);
    }
    puts("");
}

int main(){
stack*pilha=create_stack(4);
    stack_push(pilha,1);
    stack_push(pilha,2);
    stack_push(pilha,3);
    stack_push(pilha,4);
    print_pilha(pilha);
    stack_push(pilha,5);
    print_pilha(pilha);
    int pop=stack_pop(pilha);
    printf("pop=%d", pop);
    print_pilha(pilha);
    int peek=stack_peek(pilha);
    printf("%d\n", peek);




    return 0;
}
