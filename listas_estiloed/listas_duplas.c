#include <stdio.h>
#include <stdlib.h>


typedef struct node{
    int val;
    struct node* i;
}node;

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

node* create_list(){
    return NULL;
}

node* add_list(node*list, int val){
    node*n=create_node(val);
    if(list==NULL){
        n->i=n;
        return n;
    }
    n->i=list->i;
    return list;
}




node*remove_list(node*list, node*no){
    if(list==no->i){
        free(no);
        return NULL;
    }
    node*ant=no;
    while(ant->i!=no){
        ant=ant->i;
    }
    ant->i=no->i;
    if(no==list){
        list=ant;
    }
    free(no);
    return list;
}

node*concaten_list(node*list1,node*list2){
    if(list1==NULL)
        return list2;
        
    if(list2==NULL)
        return list1;

    node*save=list2->i;
    list2->i=list1->i;
    list1->i=save;
    return list2;
}