#include <stdio.h>
#include <stdlib.h>

typedef struct fila *p_fila;

struct fila {
	int *v;
	int ini, fim, N, qtd;
};

p_fila criar_fila(int N) {
	p_fila f;
	f = malloc(sizeof(struct fila));
	f->v = malloc(N * sizeof(int));
	f->ini = 0;
	f->fim = 0;
	f->N = N;
	f->qtd = 0;
	return f;
}
void enfileira(p_fila f, int valor) {
    f->v[f->fim]=valor;
    f->fim=(f->fim+1)%f->N;
    f->qtd++;
}

int desenfileira(p_fila f) {
	int save=f->v[f->ini];
    f->ini=(f->ini+1)%f->N;
    f->qtd--;
    return save;
}


void imprime_fila(p_fila f) {
    int k=f->ini;
	for(int i=0;i!=f->qtd; k=(k+1)%f->N, i++){
        printf("%d ", f->v[k]);
    }
    printf("\n");
}

void destroi_fila(p_fila f) {
	free(f->v);
	free(f);
}

int main () {
	int num;
	p_fila f;

	f = criar_fila (10);

	// Insere
	scanf("%d", &num);
    while(num != 0) {
        enfileira(f, num);
        scanf("%d", &num);
    }
    imprime_fila(f);

    // Remove
	scanf("%d", &num);
	for (; num > 0; num--)
		desenfileira(f);
	imprime_fila(f);

	// Insere
	scanf("%d", &num);
    while(num != 0) {
        enfileira(f, num);
        scanf("%d", &num);
    }
    imprime_fila(f);

	destroi_fila(f);

	return 0;
}
