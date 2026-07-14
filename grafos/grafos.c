#include <stdio.h>
#include <stdlib.h>

typedef struct grafo{
    int**adj;
    int n;
}grafo;

typedef struct fila{
    int*bataa;
    int nasas;
}fila;

fila*create_fila(){}

void enfileia(){}
int desinfileira(){}
int fila_vazia(){}
grafo* cria_grafo(int n){
    grafo*g=calloc(1,sizeof(grafo));
    g->adj=calloc(n,sizeof(int*));
    for(int i=0; i<n; i++){
        g->adj[i]=calloc(n,sizeof(int));
    }
    g->n=n;
    return g;
}

int busca_rec(grafo*g, int*visitados, int v, int t){
    visitados[v]=1;
    if(v==t){
        return 1;
    }
    for(int w=0; w<g->n; w++){
        if(g->adj[v][w] && !visitados[w]){
            if(busca_rec(g,visitados,w,t)){
                return 1;
            }
        }
    }
    return 0;
}

int tem_caminho(grafo*g, int s, int t){
    int*visitados=calloc(g->n,sizeof(int));
    int achou=busca_rec(g,visitados,s,t);
    free(visitados);
    return achou;
}

void bota_componente(grafo*g, int*componentes, int comp, int s){
    componentes[s]=comp;
    for(int w=0; w<g->n; w++){
        if(g->adj[s][w] && componentes[w]==-1){
            bota_componente(g,componentes,comp,w);
        }
    }
}

int*componentes_conexas(grafo*g){
    int comp=0;
    int*componentes=calloc(g->n, sizeof(int));
    for(int i=0; i<g->n; i++){
        componentes[i]=-1;    
    }
    for(int s=0; s<g->n; s++){
        if(componentes[s]==-1){
            bota_componente(g,componentes,comp,s);
            comp++;
        }
    }
    return componentes;
}

void busca_profundidade(grafo*g, int*pai, int s, int p){
    pai[s]=p;
        for(int w=0; w<g->n; w++){
            if(g->adj[s][w] && pai[w]==-1){
                busca_profundidade(g,pai,w,w);
            }
        }
}

int*acha_caminho(grafo*g, int s){
    int*pai=calloc(g->n, sizeof(int));
    for(int i=0; i<g->n; i++){
        pai[i]=-1;
    }
}

int*busca_largura(grafo*g, int s){
    int*pai=calloc(g->n, sizeof(int));
    int*visitados=calloc(g->n,sizeof(int));
    for(int i=0; i<g->n; i++) pai[i]=-1;
    fila*f=create_fila();
    visitados[s]=1;
    enfileia(s);
    pai[s]=s;
    int v;
        while(!fila_vazia()){
            v=desinfileira();
                for(int w=0; w<g->n; w++){
                    if(g->adj[v][w] && !visitados[w]){
                        pai[w]=v;
                        visitados[w]=1;
                        enfileia(w);
                    }
                }
        }
        //destroy fila
        free(visitados);
        return pai;
}

