#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct node{
    char val;
    struct node*next;
}node;

typedef struct pilha{
    node*top;
}pilha;

node*create_node(char val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

pilha*create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

bool empty(pilha*p){
    return p->top==NULL;
}

char seek(pilha*p){
    return p->top->val;
}

void puhs(pilha*p, char val){
    node*n=create_node(val);
    n->next=p->top;
    p->top=n;
}

char pop(pilha*p, char val){
    char save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    return save;
}

char*pos_fixa(char*str){
    char*posfixa=calloc(strlen(str),sizeof(char));
    posfixa[strlen(str)]='\0';
    for(int i=0; i<strlen(str); i++){
        if(str[i]>='0' && str[i]<='9'){
            posfixa[i]=str[i];
        }
        if(str[i]=='*' || str[i]=='/'){
            while(seek);
        }
    }
}