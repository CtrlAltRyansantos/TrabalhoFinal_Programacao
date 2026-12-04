#include <stdio.h>
#include <stdlib.h>
#include "escalonador.h"


void e_inicializar (int caixas, int delta_t, int n_1, int n_2, int n_3, int n_4, int n_5){
    int i;
    Escalonador *escalonador;
    escalonador = (Escalonador *)(malloc(sizeof(Escalonador)));

    if(escalonador != NULL){

        escalonador->n_1 = n_1;
        escalonador->n_2 = n_2;
        escalonador->n_3 = n_3;
        escalonador->n_4 = n_4;

        escalonador->caixas = caixas;
        escalonador->delta_t = delta_t;

        for(i = 0; i < 5; i++){
            escalonador->filas[i] = f_inicializar();  /* inicializa 5 filas onde a fila da 
                                                       classe i esta em filas[i-1]  */
        }
    }
}

int e_inserir_por_fila (Escalonador *escalonador, int classe, int num_conta, int qtde_operacoes){

    if(classe > 5 || classe < 1 || escalonador == NULL){
        return 1;
    }

    return f_inserir(escalonador->filas[classe -1], num_conta, qtde_operacoes);
}


int e_obter_prox_num_conta(Escalonador *escalonador){
    int i;
    if(escalonador == NULL){
        return -1;
    }
    for(i = 0; i < 5; i++){
        if(escalonador->filas[i]->tamanho){
            return f_obter_proxima_chave(escalonador->filas[i]);
        }
    }
}

int e_consultar_prox_num_conta (Escalonador *escalonador){
    int i;
    if(escalonador == NULL){
        return -1;
    }
    for(i = 0; i < 5; i++){
        if(escalonador->filas[i]->tamanho){
            return f_consultar_proxima_chave(escalonador->filas[i]);
        }
    }
}

int e_consultar_prox_qtde_oper (Escalonador *escalonador){
    int i;
    if(escalonador == NULL){
        return -1;
    }
    for(i = 0; i < 5; i++){
        if(escalonador->filas[i]->tamanho){
            return f_consultar_proximo_valor(escalonador->filas[i]);
        }
    }
}

int e_consultar_prox_fila (Escalonador *escalonador){
    int i;
    if(escalonador == NULL){
        return -1;
    }
    for(i = 0; i < 5; i++){
        if(escalonador->filas[i]->tamanho){
            return i +1; /* classe i + 1*/
        }
    }
    return -1; /* nao tinha gente pra ser atendido */
}

int e_consultar_qtde_clientes (Escalonador *escalonador){ 
    int i, quantidade = 0;
    if(escalonador == NULL){
        return -1;              /* essa aqui poderia ser um atributo do escalonador
                            sempre que adicionar ou remover de alguam fila ele alteraria
                            int escalonador.quantidade_clientes apesar de ser so 5 iteracoes*/
    }
    for(i = 0; i < 5; i++){
        if(escalonador->filas[i]->tamanho){
            quantidade += escalonador->filas[i]->tamanho;
        }        
    }
    return quantidade;
}

int e_consultar_tempo_prox_cliente (Escalonador *escalonador);
int e_conf_por_arquivo (Escalonador *escalonador, char *nome_arq_conf);
void e_rodar (Escalonador *escalonador, char *nome_arq_in, char *nome_arq_out);
