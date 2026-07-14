#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct node{
    char c;
    struct node* next;
}node;

typedef struct pilha{
    node*top;
}pilha;

node*create_node(char c){
    node*n=calloc(1,sizeof(node));
    n->c=c;
    return n;
}

pilha*create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

bool pilha_vazia(pilha*p){
    if(p->top==NULL){
        return true;
    }
    return false;
}

void push(pilha*p, char c){
    node*n=create_node(c);
    n->next=p->top;
    p->top=n;
}

char pop(pilha*p){
    if(p->top==NULL){
        return '\0';
    }
    char save=p->top->c;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    return save;
}

char peek(pilha*p){
    if(p->top==NULL){
        return '\0';
    }
    return p->top->c;
}


bool balanceada(char str[]){
    pilha*parenteses=create_pilha();
        for(int i=0; str[i]!='\0'; i++){
            if(str[i]=='(' || str[i]==')'){
                push(parenteses,str[i]);
            }
        }
        while(!pilha_vazia(parenteses)){
            int cont_fecha=0;
            int cont_abre=0;
            while(peek(parenteses)!='(' && parenteses->top!=NULL){
                pop(parenteses);
                cont_fecha++; 
            }
            while(peek(parenteses)!=')' && parenteses->top!=NULL){
                pop(parenteses);
                cont_abre++;
            }
            if(cont_abre!=cont_fecha){
                return false;
            }
            if(peek(parenteses)=='\0'){
                return true;
            }
        }
        return true;
}

int main(){
    
    if(balanceada("(a+b)+c)")){
        puts("Balencada");
    }
    else{
        puts("Desbalaceada");
    }

    return 0;
}