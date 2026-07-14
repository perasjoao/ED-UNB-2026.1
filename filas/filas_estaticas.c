#include <stdio.h>
#include <stdlib.h>

typedef struct queue{
    int*data;
    int begin;
    int end;
    int capacity;
    int size;
}queue; 

queue* create_queue(int capacidade){
    queue*q=calloc(1,sizeof(queue));
    q->data=calloc(capacidade,sizeof(int));
    q->capacity=capacidade;
    return q;
}

void enqueue(queue*q, int val){
    if(q->size==q->capacity){
        puts("A fila esta cheia");
        return;
    }
    q->data[q->end++]=val;
    q->end%=q->capacity;
    q->size++;
}

int dequeue(queue*q){
    if(q->size==0){
        puts("A fila esta vazia!");
        return -1;
    }
    int save=q->data[q->begin++];
    q->begin%=q->begin;
    q->size--;
    return save;
}
