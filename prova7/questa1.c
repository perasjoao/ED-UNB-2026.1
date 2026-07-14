#include <stdio.h>
#include <stdlib.h>

typedef struct grafo *p_grafo;

struct grafo {
	int **adj;
	int n;
};

p_grafo criar_grafo(int n) {
	int i, j;
	p_grafo g = malloc(sizeof(struct grafo));
	g->n = n;
	g->adj = malloc(n * sizeof(int *));
	for (i = 0; i < n; i++)
		g->adj[i] = malloc(n * sizeof(int));
	for (i = 0; i < n; i++)
		for (j = 0; j < n; j++)
			g->adj[i][j] = 0;
	return g;
}

void insere_aresta(p_grafo g, int u, int v) {
	g->adj[u][v] = 1;
	g->adj[v][u] = 1;
}

void imprime_arestas(p_grafo g) {
	int u, v;
	for (u = 0; u < g->n; u++)
		for (v = u + 1; v < g->n; v++)
			if (g->adj[u][v])
				printf("%d,%d\n", u, v);
}

void destroi_grafo(p_grafo g) {
	int i;
	for (i = 0; i < g->n; i++)
		free(g->adj[i]);
	free(g->adj);
	free(g);
}

int busca_rec(p_grafo g, int *visitado , int v, int t) {
	if(v==t){
        return 1;
    }
    visitado[v]=1;
    for(int w=0; w<g->n; w++){
        if(g->adj[v][w] && !visitado[w]){
            if(busca_rec(g,visitado,w,t)){
                return 1;
            }
        }
    }
    return 0;
}

int existe_caminho(p_grafo g, int s, int t) {
    int*visitados=calloc(g->n,sizeof(int));
    int achou=busca_rec(g,visitados,s,t);
    free(visitados);
    return achou;
}
