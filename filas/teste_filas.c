#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//implementaçao usando pilhas e filas com O(n)
//da para implementar usando so pilha, voce empilha metade, e depois vai comparando com o resto da str



typedef struct node{
    char val;
    struct node*next;
}node;

typedef struct pilha{
    node*top;
    int size;
}pilha;

typedef struct fila{
    node*fim;
    node*inicio;
    int size;
}fila;

node*create_node(char val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

pilha* create_pilha(){
    pilha*p=calloc(1,sizeof(pilha));
    return p;
}

fila* create_fila(){
    fila*f=calloc(1,sizeof(fila));
    return f;
}

void push(pilha*p, char val){
    node*n=create_node(val);
    n->next=p->top;
    p->top=n;
    p->size++;
}

char pop(pilha*p){
    char save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    p->size--;
    return save;
}

void enfila(fila*f,char val){
    node*n=create_node(val);
    if(f->inicio==NULL){
        f->inicio=n;
        f->fim=n;
    }
    else{
        f->fim->next=n;
        f->fim=n;
    }
    f->size++;
}

char f_seek(fila*f){
    return f->fim->val;
}
char p_seek(pilha*p){
    return p->top->val;
}

char densifila(fila*f){
    char save=f->inicio->val;
    node*remove=f->inicio;
    f->inicio=f->inicio->next;
    free(remove);
    if(f->inicio==NULL)
        f->fim=NULL;
    f->size--;
    return save;
}

void imprime_pilha(pilha*p){
    node*k=p->top;
    printf("PILHA: ");
        while(p!=NULL){
            printf("%d -> ", k->val);
            k=k->next;
        }
        puts("");
}

void imprime_fila(fila*f){
    node*p=f->inicio;
        while(p!=NULL){
            printf("%d -> ", p->val);
            p=p->next;
        }
        puts("");
}

int eh_palindromo(char str[]){
    pilha*p=create_pilha();
    fila*f=create_fila();
    int i;
    for(i=0; str[i]!='C'; i++){
        push(p,str[i]);
    }
    i++;
    for(;str[i]!='\0'; i++){
        enfila(f,str[i]);
    }
 

    if(p->size!=f->size){
        return 0;
    }
  
    while(p->size!=0 && f->size!=0){
        if(pop(p)!=densifila(f)){
            return 0;
        }
    }
    return 1;
}



int main(){
    

    int eh=eh_palindromo("ABABBACABBABA");
    printf("%d\n", eh);
    
    return 0;
}