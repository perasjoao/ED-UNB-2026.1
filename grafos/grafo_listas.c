#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    struct node*next;
    int val;
}node;


typedef struct grafo{
    node**adjacencia;
    int n;
}grafo;

grafo* cria_grafo(int n){
    grafo*g=calloc(1,sizeof(grafo));
    g->n=n;
    g->adjacencia=calloc(n,sizeof(node*));
}

node*insere_lista(node*lista,int v){
    node*n=calloc(1,sizeof(node));
    n->val=v;
    n->next=lista;
    return n;
}

node*remove_lista(node*lista,int val){
    if(lista==NULL){
        return NULL;
    }
    if(lista->val==val){
        node*save=lista->next;
        free(lista);
        return save;
    }
    else{
        lista->next=remove_lista(lista->next,val);
        return lista;
    }
}

void adiciona_aresta(grafo*g, int u, int v){
    g->adjacencia[u]=insere_lista(g->adjacencia[u],v);
    g->adjacencia[v]=insere_lista(g->adjacencia[v],u);
}

void remove_aresta(grafo*g,int u, int v){
    g->adjacencia[u]=remove_lista(g->adjacencia[u], v);
    g->adjacencia[v]=remove_lista(g->adjacencia[v],u);
}
