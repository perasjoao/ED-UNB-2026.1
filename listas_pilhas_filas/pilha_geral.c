#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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

pilha* create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

bool empty(pilha*p){
    if(p->top==NULL){
        return true;
    }
    return false;
}

char seek(pilha*p){
    return p->top->val;
}

void push(pilha*p, char val){
    node*n=create_node(val);
    n->next=p->top;
    p->top=n;
}

char pop(pilha*p){
    if(p->top==NULL){
        return '\0';
    }
    char save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    return save;
}

void inverte_string(char str[]){
    pilha*invertida=create_pilha();
        for(int i=0; str[i]!='\0';i++){
            push(invertida,str[i]);
        }
        int i;
        for(i=0; !empty(invertida); i++){
            str[i]=pop(invertida);
        }
        str[++i]='\0';

        free(invertida);
}

int main(){
char str[]="batata";
    inverte_string(str);
    printf("%s\n", str);


    return 0;
}