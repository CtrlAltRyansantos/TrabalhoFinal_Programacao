#include <stdio.h>
#include <stdlib.h>
#include "fila_fifo.h"


Fila* f_inicializar (void){
    /* "instancia" e retorna um ponteiro para fila*/
    Fila *fila;
    fila = (Fila *)(malloc(sizeof(Fila)));
    
    if( fila != NULL){
        fila->head = NULL;
        fila->tail = NULL;
        fila->tamanho = 0; 
    }

    return fila;
}

No_Fila* cria_no(int chave, int valor){
    /* funcao auxiliar para criacao de nos do tipo fila */
    No_Fila *no;
    no = (No_Fila *)(malloc(sizeof(No_Fila)));

    if(no != NULL){
        no->chave = chave;
        no->valor = valor;
        no->proximo = NULL;
    }
    return no;
}


int checa_unicidade(No_Fila *no, int key) { 
    /* funcao auxiliar para manter a unicidade de indice */
    if (no == NULL) {
        return 1; /* chegou ao final sem encontrar a chave */
    }
    if (no->chave == key) {
        return 0;  
    }
    return checa_unicidade(no->proximo, key); /* continua verificando recursivamente */
}


int f_inserir (Fila *fila, int chave, int valor){
    /* insere no fim da fila, ou em primeiro/ultimo em caso de fila vazia */
    No_Fila *no;
    no = cria_no(chave, valor);

    if(no == NULL){
        return 0;
    }

    if(!checa_unicidade(fila->head, chave)){
        return 0;
    }

    if(fila->tamanho == 0){
        fila->tail = no;
        fila->head = no;
    }
    else{
        fila->tail->proximo = no;
        fila->tail = no;
    }
    fila->tamanho++; 
    return 1;
}
    

int f_obter_proxima_chave (Fila *fila){
     /* retorna a proxima chave (numero da conta) a ser chamada REMOVE o elemento da fila */
    No_Fila *aux;
    int chave;

    if (fila->tamanho == 0) {
        return -1;
    }

    aux = fila->head;
    chave = f_consultar_proxima_chave(fila);
    fila->head = aux->proximo;

    if(fila->head == NULL){
        fila->tail = NULL;
    }

    fila->tamanho--;
    free(aux);
    return chave;
}


int f_consultar_proxima_chave (Fila *fila){
    /* retorna a proxima chave (numero da conta) a ser chamada SEM REMOVER o elemento */
    if(fila != NULL && fila->head != NULL){
        return fila->head->chave;
    }   
    else{
        return -1; /* retorna -1 caso a fila esteja vazia ou nao exista */
    }
}

int f_consultar_proximo_valor (Fila *fila){
    /* retorna o proximo valor (qtd de operacoes) a ser chamada SEM REMOVER */
    if(fila != NULL && fila->head != NULL){
        return fila->head->valor;
    }   
    else{
        return -1;
    }
}

int f_num_elementos (Fila *fila){
    /* retorna a quantidade de nos presentes na fila */
    if(fila != NULL){
        return fila->tamanho;
    }   
    else{
        return 0;
    }
}

int f_consultar_chave_por_posicao (Fila *fila, int posicao){
    /* retorna a chave (numero da conta) na n-esima posicao da fila */
    No_Fila *atual;
    int i;

    atual = fila->head;

    if(posicao > fila->tamanho || posicao < 1){
        return -1;
    }

    for(i = 1; i < posicao; i++){
        atual = atual->proximo;
    }
    return atual->chave;
}

int f_consultar_valor_por_posicao (Fila *fila, int posicao){
    /* retorna o valor (qtd de operacoes) na n-esima posicao  da fila*/
    No_Fila *atual;
    int i;

    atual = fila->head;

    if(posicao > fila->tamanho || posicao < 1){
        return -1;
    }

    for(i = 1; i < posicao; i++){
        atual = atual->proximo;
    }
    return atual->valor;
}
