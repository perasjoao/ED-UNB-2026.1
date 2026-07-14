#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct node{
    struct node*i;
    struct node*prev;
    int val;
}node;

typedef struct list{
    node*fim;
    node*inicio;
}list;

node* create_node(int val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

list* create_list(){
    list*l=calloc(1,sizeof(list));
    return l;
}

void add_list_top(list*l,int val){
    node*n=create_node(val);
    if(l->fim==NULL && l->inicio==NULL){
        l->fim=n;
    }
    else{
        l->inicio->prev=n;
    }
    n->i=l->inicio;
    l->inicio=n;
}

void remove_list(list*l, int val){
    node*p=l->inicio;
        while(p!=NULL && p->val!=val){
            p=p->i;
        }
        if(p!=NULL){
            if(p==l->fim){
                l->fim=p->prev;
            }
            if(p==l->inicio){
                l->inicio=p->i;
            }
            else{
                p->prev->i=p->i;
                free(p);
            }
        }
}

void add_list_order(list*l, int val){

    node*n=create_node(val);

    if(l->fim==NULL && l->inicio==NULL){
        l->fim=n;
        l->inicio=n;
        return;
    }
    node*p=l->inicio;
        while(p->val<val && p->i!=NULL){
            p=p->i;
        }
       if(p==l->inicio){
          n->i=p;
          p->prev=n;
          l->inicio=n;
          return;
       }
       if(p==l->fim){
            p->prev->i=n;
            n->prev=p->prev;
            n->i=p;
            p->prev=n;
            return;
       }
       p->prev->i=n;
       n->i=p;
       n->prev=p;
       p->prev=n;
       return;
        
}

void remove_all(list*l, int val){
    node*p=l->inicio;
    node*aux=p;
        while(p!=NULL){
            aux=p->i;
            if(p->val==val){
                if(p==l->fim){
                    l->fim=p->prev;
                }
                if(p==l->inicio){
                    l->inicio=p->i;
                }
                else{
                    p->prev->i=p->i;
                }
                free(p);
            }
            p=aux;
        }
}

void divide_list(list*l){
    node*j=l->inicio;
    node*i=l->inicio;

    for(;i!=NULL; i=i->i){
        if(i->val%2==0){
            int aux=j->val;
            j->val=i->val;
            i->val=aux;
            j=j->i;
        }
    }
}

void destroy(list**l_ref){
    list*l=*l_ref;
    node*p=l->inicio;
    node*aux=p;
        while(p!=NULL){
            aux=p->i;
            free(p);
            p=aux;
        }
        free(l);
        *l_ref=NULL;
}

void revert(node*inicio,node*fim){
    node*p=fim;
    node*f=inicio;
        while(p!=f){
            int aux=p->val;
            p->val=f->val;
            f->val=aux;

            if(f->i==p || p->prev==f){
                break;
            }

            f=f->i;
            p=p->prev;
        }
}

void revert_part(list*l,int k){
    node*p=l->inicio;
    int count=0;
        while(count!=k-1){
            p=p->i;
            count++;
        }
        revert(l->inicio,p);
}


void print_list(list*l){
    node*p=l->inicio;
    while(p!=NULL){
        printf("%d -> ",p->val);
        p=p->i;
    }
    printf("NULL\n");
}

int tamanho_list(list*l){
    node*p=l->inicio;
    int size=0;
        while(p!=NULL){
            p=p->i;
            size++;
        }

        return size;
}


node* descobre_no(list*l1, list*l2){
    // a idea eu andar a maior lista ate que o tamanho nas duas seja igual
    //porque se o tamanho for igual, entao se houver nós iguais, eles estao na mesma posição

    int tamanho_list1=tamanho_list(l1);
    int tamanho_list2=tamanho_list(l2);

    int dif=abs(tamanho_list1-tamanho_list2);
    if(tamanho_list2>tamanho_list1){
        list*aux=l1;
        l1=l2;
        l2=aux;
    }
    node* new_inicio=l1->inicio;
    node*inicio2=l2->inicio;
        while(dif!=0){
            new_inicio=new_inicio->i; // começar a comparar do ponto que a lista tenham o mesmo tamanho
            dif--;
        }
        while(new_inicio!=NULL){
            if(new_inicio==inicio2){
                return inicio2;
            }
            new_inicio=new_inicio->i;
            inicio2=inicio2->i;
        }
        return NULL;
}

list* soma_listas(list*l1,list*l2){
    node*fim_1=l1->fim;
    node*fim_2=l2->fim;

    list*resultado=create_list();

    while(fim_1!=NULL && fim_2!=NULL){
        int val1=fim_1->val;
        int val2=fim_2->val;
        add_list_top(resultado,(val1+val2)%10);
        if(fim_2->prev!=NULL)
            fim_2->prev->val+=(val1+val2)/10;
        else
            fim_1->prev->val+=(val1+val2)/10;
        fim_1=fim_1->prev;
        fim_2=fim_2->prev;
    }

    while(fim_1!=NULL){
        add_list_top(resultado,fim_1->val);
        fim_1=fim_1->prev;
    }
    while(fim_2!=NULL){
        add_list_top(resultado,fim_2->val);
        fim_2=fim_2->prev;
    }

    return resultado;
    
}

void rotate_list(list*l, int k){
    node*p=l->fim;
    node*aux=p;
        while(k>0){
            aux=p;
            add_list_top(l,p->val);
            p=p->prev;
            free(aux);
            p->i=NULL;
            k--;
        }
}

int main(void){
    list*l=create_list();
    add_list_top(l,7);
    add_list_top(l,0);
    add_list_top(l,1);
    print_list(l);

    list*l2=create_list();
    add_list_top(l2,3);
    add_list_top(l2,2);
    
    
    print_list(l2);

    list*resultado=soma_listas(l,l2);

    print_list(resultado);

    rotate_list(resultado,4);

    print_list(resultado);
    return 0;
}