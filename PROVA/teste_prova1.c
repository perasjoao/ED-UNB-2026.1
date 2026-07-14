#include <stdlib.h>
#include <stdio.h>

typedef struct no *p_no;
 
struct no {
    int dado;
    p_no prox;
};
 
p_no criar_lista () {
    return NULL;
}

p_no inserir_circular(p_no lista,int valor){
    p_no n=calloc(1,sizeof(struct no));
    n->dado=valor;
    n->prox=NULL;
    if(lista==NULL){
        n->prox=n;
        return n;
    }
    n->prox=lista->prox;
    lista->prox=n;
    return lista;
}

p_no remover_circular(p_no lista,p_no no){
    if(lista==NULL){
        return NULL;
    }
    if(lista->prox==lista && no==lista){
        free(no);
        return NULL;
    }
    p_no p=no->prox;
        while(p->prox!=no){
            p=p->prox;
        }
        if(lista==no){
            lista=p;
        }
        p->prox=no->prox;
        free(no);
        return lista;
}

void imprimir_lista_circular (p_no lista) {
    p_no atual = lista->prox;
    do {
        printf("%d ", atual->dado);
        atual = atual->prox;
    } while (atual != lista->prox);
    printf("\n");
}

int main(){
    p_no l=criar_lista();
    l=inserir_circular(l,1);
    l=inserir_circular(l,2);
    l=inserir_circular(l,3);
    l=inserir_circular(l,4);
    imprimir_lista_circular(l);

}