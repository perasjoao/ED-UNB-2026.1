#include <stdio.h>
#include <stdlib.h>

typedef struct grafo{
    int**adj;
    int n;
}grafo;


grafo*cria_grafo(int n){
    grafo*g=calloc(1,sizeof(grafo));
    g->adj=calloc(n,sizeof(int*));
        for(int i=0;i<n; i++)
            g->adj[i]=calloc(n,sizeof(int));
        g->n=n;
        return g;
}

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


void insere_aresta(grafo*g, int u, int v){
    g->adj[u][v]=1;
    g->adj[v][u]=1;
}

void remove_aresta(grafo*g,int u, int v){
    g->adj[u][v]=0;
    g->adj[v][u]=0;
}

int tem_aresta(grafo*g,int u, int v){
    return g->adj[u][v] && g->adj[v][u];
}

int grau(grafo*g, int u){
    int cont=0;
    for(int i=0; i<g->n; i++){
        if(g->adj[u][i]){
            cont++;
        }
    }
    return cont;
}

void recomenda_amigos(grafo*g, int u){
    for(int i=0; i<g->n; i++){
        if(g->adj[u][i]){
            for(int w=0; w<g->n; w++){
                if(g->adj[i][w] && w!=u && !g->adj[u][w]){
                    printf("%d\n", w);
                }
            }
        }
    }
}

int busca_rec(grafo*g,int*visitados, int v, int t){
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

int tem_caminho(grafo*g, int s,int t){
    int*visitados=calloc(g->n,sizeof(int));
    int achou=busca_rec(g,visitados,s,t);
    free(visitados);
    return achou;
}

void bota_componentes(grafo*g,int*componentes,int comp, int v){
    componentes[v]=comp;
        for(int w=0; w<g->n; w++){
            if(g->adj[v][w] && componentes[w]==-1){
                bota_componentes(g,componentes,comp,w);
            }
        }
}

int*componentes_conexas(grafo*g){
    int comp=0;
    int*componentes=calloc(g->n,sizeof(int));
    for(int i=0;i<g->n; i++){
        componentes[i]=-1;
    }
    for(int s=0; s<g->n; s++){
        if(componentes[s]==-1){
            bota_componentes(g,componentes,comp,s);
            comp++;
        }
    }
    return componentes;
}

void busca_profunidade(grafo*g, int*pai, int v, int p){
    pai[v]=p;
    for(int w=0; w<g->n; w++){
        if(g->adj[v][w] && pai[w]==-1){
            busca_profunidade(g,pai,w,v);
        }
    }
}


int*acha_caminho(grafo*g, int s){
    int*pai=calloc(g->n, sizeof(int));
    for(int i=0; i<g->n; i++){
        pai[i]=-1;
    }
    busca_profunidade(g,pai,s,s);
    return pai;
}

void busca_topo(grafo*g, int*visitados,int s){
    visitados[s]=1;
    for(int w=0; w<g->n; w++){
        if(g->adj[s][w] && !visitados[w]){
            busca_topo(g,visitados,w);
        }
    }
    printf("%d ", s);
}

void ordena_topologico(grafo*g){
    int*visitado=calloc(g->n,sizeof(int));
        for(int s=0; s<g->n; s++){
            if(!visitado[s]){
                busca_topo(g,visitado,s);
            }
        }
}

int*busca_largura(grafo*g, int s){
    int *pai=calloc(g->n,sizeof(int)),*visitados=calloc(g->n, sizeof(int));
    for(int i=0; i<g->n; i++)
        pai[i]=-1;
    pai[s]=s;
    visitados[s]=1;
    enfileia(s);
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
        free(visitados);
        return pai;
}