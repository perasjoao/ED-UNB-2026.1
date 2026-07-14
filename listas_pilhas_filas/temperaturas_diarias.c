#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node{
    int val;
    struct node*next;
}node;

typedef struct pilha{
    node*top;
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

bool vazia(pilha*p){
    return p->top==NULL;
}

int seek(pilha*p){
    return p->top->val;
}

void push(pilha*p, int val){
    node*n=create_node(val);
    n->next=p->top;
    p->top=n;
}

int pop(pilha*p){
    int save=p->top->val;
    node*remove=p->top;
    p->top=p->top->next;
    free(remove);
    return save;
}

int*maior_a_esquerda(int*v,int n){
    int*result=calloc(n,sizeof(int));
    pilha*aux=create_pilha();
        for(int i=n-1; i>=0; i--){
            while(!vazia(aux) && v[i]>=seek(aux)){
                pop(aux);
            }
            if(vazia(aux)){
                result[i]=-1;
            }
            else{
                result[i]=seek(aux);
            }
            push(aux,v[i]);
        }
        return result;
}
int*temperaturas_diarias(int*v, int n){
    int*result=calloc(n,sizeof(int));
    pilha*aux=create_pilha();
    pilha*indices=create_pilha();
        for(int i=n-1; i>=0; i--){
            while(!vazia(aux) && v[i]>=seek(aux)){
                pop(aux);
                pop(indices);
            }
            if(vazia(aux)){
                result[i]=0;
            }
            else{
                result[i]=seek(indices)-i;
            }
            push(indices,i);
            push(aux,v[i]);
        }
        return result;
}


void print(int*v, int n){
    printf("[");
    for(int i=0; i<n; i++){
        printf("%d, ", v[i]);
    }
    puts("]");
}

int main(){
int v[]={73,74,75,71,69,72,76,73};
int*result=temperaturas_diarias(v,8);
print(v,8);
print(result,8);

    return 0;
}