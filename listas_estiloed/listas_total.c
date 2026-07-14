#include <stdio.h>
#include <stdlib.h>

typedef struct node_{
    int val;
    struct node_*next;
}node;


node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

node* create_list(){
    return NULL;
}

node*add_list(node*list, int val){
    node*n=create_node(val);
    n->next=list;
    return n;
}

void imprime_list(node*list){
    node*p=list;
    while(p!=NULL){
        printf("%d -> ", p->val);
        p=p->next;
    }
    puts("NULL");
}

node* inverte_list(node*list){
    if(list==NULL)
        return NULL;
    node*invertida=create_list();
    while(list!=NULL){
        invertida=add_list(invertida,list->val);
        list=list->next;        
    }
    return invertida;
}


node*copia_list(node*list){
    node*copia=create_node(list->val);
        while(list->next!=NULL){
            list=list->next;
            copia->next=create_node(list->val);
        }
        return copia;
}

node*concatena_list(node*list1, node*list2){
    node*p=list1;
        while(p->next!=NULL){
            p=p->next;
        }
        p->next=list2;
        return list1;
}

int acha_meio(node*list){
    node*fast=list;
    node*slow=list;
    while(fast!=NULL && fast->next!=NULL){
        slow=slow->next;
        fast=fast->next->next;
    }

    return slow->val;
}

node*acha_final(node*list){
    while(list->next!=NULL){
        list=list->next;
    }
    return list;
}



int eh_palindromo(node*list){
    node*invertida=inverte_list(list);
    while(list!=NULL && invertida!=NULL){
        if(list->val!=invertida->val){
            return 0;
        }
        list=list->next;
        invertida=invertida->next;
    }
    return 1;
}

node*remove_list(node*list, int val){
    node*save=list;
    node*p=list;
    node*aux=p;
        while(p!=NULL && p->val!=val){
            aux=p;
            p=p->next;
        }
        if(p!=NULL){
            if(p==list){
                aux=p->next;
                free(p);
                return aux;
            }
            aux->next=p->next;
            free(p);
        }
         return save;
}

node*add_list_order(node*list, int val){
        node*n=create_node(val);
        node*p=list;
        node*aux=list;
        if(list==NULL){
            return n;
        }

        while(p->val<=val && p!=NULL){
            aux=p;
            p=p->next;
        }
        if(p==NULL){
            aux->next=n;
            return list;
        }
            if(p==list){
                n->next=p;
                return n;
            }
            n->next=p;
            aux->next=n;
            return list;
}


int main(){
node*list=create_list();
    list=add_list(list,1);
    list=add_list(list,2);
    list=add_list(list,3);
    list=add_list(list,4);
    list=add_list(list,3);
    list=add_list(list,2);
    list=add_list(list,1);
    imprime_list(list);
    int meio=acha_meio(list);
    printf("MEIO: %d\n", meio);
    int palindromo=eh_palindromo(list);
    if(palindromo){
        puts("Eh um palindormo!");
    }
    else{
        puts("Nao eh um palindromo");
    }
    return 0;
}
