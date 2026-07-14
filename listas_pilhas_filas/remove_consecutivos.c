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
    if(p->top==NULL){
        return '\0';
    }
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

void remove_repeticoes(char str[]){
    pilha*corregi=create_pilha();
    for(int i=(strlen(str)-1);i>=0;i--){
        if(str[i]==seek(corregi)){
            continue;
        }
        push(corregi,str[i]);
        printf("TOPO: %c\n",seek(corregi));
    }
    int i;
    for(i=0; seek(corregi)!='\0';i++){
        str[i]=pop(corregi);
        printf("STR[%d]= %c\n", i, str[i]);
    }
    str[i]='\0';
}


void remove_consecutivos(char str[]){
    pilha*corregi=create_pilha();
    for(int i=(strlen(str)-1);i>=0;i--){
        if(str[i]==seek(corregi)){
            pop(corregi);
            continue;
        }
        push(corregi,str[i]);
    }
    int i;
    for(i=0; seek(corregi)!='\0';i++){
        str[i]=pop(corregi);
    }
    str[i]='\0';
    free(corregi);
}

int main(){
char str[]="ABBACA";
    printf("%s\n", str);
    remove_consecutivos(str);
    printf("%s\n", str);

    return 0;
}