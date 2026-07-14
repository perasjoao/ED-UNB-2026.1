#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node* next;
    struct node*prev;
}node;

typedef struct fila{
    node*inicio;
    node*fim;
    int size;
}fila;

node*create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

fila*create_fila(){
    fila*f=calloc(1,sizeof(fila));
    return f;
}

int primeiro(fila*f){
    return f->inicio->val;
}

void queue_inicio(fila*f,int val){
    node*n=create_node(val);
    if(f->inicio==NULL){
        f->fim=n;
    }
    else{
        f->inicio->prev=n;
    }
     n->next=f->inicio;
    f->inicio=n;
    f->size++;
}

void queue_fim(fila*f,int val){
    node*n=create_node(val);
    if(f->inicio==NULL){
        f->inicio=n;
    }
    else{
        f->fim->next=n;
    }
    n->prev=f->fim;
    f->fim=n;
    f->size++;
}

int dequeue_inicio(fila*f){
    int save=f->inicio->val;
    node*remove=f->inicio;
    f->inicio=f->inicio->next;
    f->inicio->prev=NULL;
    free(remove);
    if(f->inicio==NULL){
        f->fim=NULL;
    }
    f->size--;
    return save;
}

int dequeue_fim(fila*f){
    int save=f->fim->val;
    node*remove=f->fim;
    f->fim=f->fim->prev;
    f->fim->next=NULL;
    free(remove);
    if(f->fim==NULL){
        f->inicio=NULL;
    }
    f->size--;
    return save;
}

int*verifica_janela(int*v,int n){
    int*result=calloc(n/3 * 3, sizeof(int));
    fila*f=create_fila();
    for(int i=0; i<n; i++){
        for(int j=i; j<j+3; j++){
            if(f->inicio==NULL || v[j]>primeiro(f)){
                queue_inicio(f,v[j]);
            }
            else{
                queue_fim(f,v[j]);
            }
        }
        result[i]=dequeue_inicio(f);
        dequeue_fim(f);
        dequeue_fim(f);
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
int v[]={1,3,-1,-3,5,3,6,7};
int*result=verifica_janela(v,8);
print(result,6);

    return 0;
}
