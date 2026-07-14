#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    char val;
    struct node*next;
}node;

typedef struct fila{
    node*inicio;
    node*fim;
    int size;
}fila;

node*create_node(char val){
    node*n=calloc(1,sizeof(node));
    n->val=val;
    return n;
}

fila*create_fila(){
    fila*f=calloc(1,sizeof(fila));
    return f;
}

void enqueue(fila*f, char val){
    node*n=create_node(val);
    if(f->size==0){
        f->inicio=n;
        f->fim=n;
    }
    else{
        f->fim->next=n;
        f->fim=n;
    }
    f->size++;
}

char dequeue(fila*f){
    if(f->size==0){
        return'\0';
    }
    char save=f->inicio->val;
    node*remove=f->inicio;
    f->inicio=f->inicio->next;
    free(remove);
    if(f->inicio==NULL){
        f->fim=NULL;
    }
    f->size--;
    return save;
}

void print_fila(fila*f){
    node*p=f->inicio;
        while(p!=NULL){
            printf("%c", p->val);
            p=p->next;
        }
        puts("");
}

void prefixa(char str[]){
    fila*operadores=create_fila();
    fila*numeros=create_fila();
        for(int i=0; str[i]!='\0'; i++){
            if(str[i]=='+' || str[i]=='-' || str[i]=='*' || str[i]=='/' || str[i]=='^'){
                enqueue(operadores,str[i]);
            }
            else if((str[i]>='0' && str[i]<='9')){
                enqueue(numeros,'(');
                enqueue(numeros,str[i]);
                enqueue(numeros,')');
            }
            else if(str[i]=='('){
                enqueue(numeros,'[');
            }
            else{
                enqueue(numeros,']');
            }
        }
        print_fila(operadores);
        print_fila(numeros);
        while(operadores->size>0){
            char operando=dequeue(operadores);
            int cont=0;
            printf("%c", operando);
                while(numeros->size){
                    char numero=dequeue(numeros);
                    if(numero=='(' || numero=='['){
                        continue;
                    }
                    if(numero==']'){
                        break;
                    }
                    if(numero==')'){
                        cont++;
                        if(cont==2){
                            break;
                        }
                        continue;
                    }
                    printf("%c", numero);
                    cont=0;
                }
        }
        int cont=0;
        while(numeros->size){
            char numero=dequeue(numeros);
            if(numero=='(' || numero=='['){
                continue;
            }
            if(numero==']'){
                break;
            }
            if(numero==')'){
                cont++;
                if(cont==2){
                    break;
                }
                continue;
            }
            printf("%c", numero);
            cont=0;
                }
    puts("");
}



int main(){
prefixa("(1+2)*(3)");



    return 0;
}



