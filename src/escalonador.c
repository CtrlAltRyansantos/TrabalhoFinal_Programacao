#include <stdio.h>
#include <stdlib.h>
#include "escalonador.h"


void e_inicializar (int caixas, int delta_t, int n_1, int n_2, int n_3, int n_4, int n_5) {
    int i;
    Log *log;
    Escalonador *escalonador;
    escalonador = (Escalonador *)(malloc(sizeof(Escalonador)));

    if(escalonador != NULL){
        
        escalonador->n[0] = n_1;
        escalonador->n[1] = n_2;
        escalonador->n[2] = n_3;
        escalonador->n[3] = n_4;
        escalonador->n[4] = n_5;
        
        escalonador->caixas = caixas;
        escalonador->delta_t = delta_t;

        escalonador->n_count = 0;
        escalonador->prox_classe = 0;
        
        escalonador->timer_caixa = (int*) malloc(caixas * sizeof(int));
        for (i = 0; i < caixas; i++) {
            escalonador->timer_caixa[i] = 0;
        }

        log_inicializar(&log);
        escalonador->log = log;

        for(i = 0; i < 5; i++){
            escalonador->filas[i] = f_inicializar();  /* inicializa 5 filas onde a fila da 
                                                       classe i esta em filas[i-1]  */
        }
    }
}

int e_inserir_por_fila (Escalonador *escalonador, int classe, int num_conta, int qtde_operacoes) {

    if(classe > 5 || classe < 1 || escalonador == NULL){
        return 1;
    }

    return f_inserir(escalonador->filas[classe -1], num_conta, qtde_operacoes);
}


int e_obter_prox_num_conta(Escalonador *escalonador) {
    int classe;
    
    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }
    
    classe = e_consultar_prox_fila(escalonador);
    
    /* incrementa o contador */
    escalonador->n_count++;
    if (escalonador->n_count >= escalonador->n[classe]) {
        escalonador->prox_classe = (classe + 1) % 5;
        escalonador->n_count = 0;
    }
    
    return f_obter_proxima_chave(escalonador->filas[classe]);
}

int e_consultar_prox_num_conta (Escalonador *escalonador) {
    int classe;

    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }
    
    classe = e_consultar_prox_fila(escalonador);

    return f_consultar_proxima_chave(escalonador->filas[classe]);
    
}

int e_consultar_prox_qtde_oper (Escalonador *escalonador) {
    int classe;
    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }
    
    classe = e_consultar_prox_fila(escalonador);
    
    return f_consultar_proximo_valor(escalonador->filas[classe]);
}

int e_consultar_prox_fila(Escalonador *escalonador) {
    /* retorna a proxima fila/classe a ser atendida */
    int classe = escalonador->prox_classe;

    /* itera sobre as filas verificando se estao vazias */
    while (escalonador->filas[classe]->tamanho == 0) {
        classe = (classe + 1) % 5;
        escalonador->prox_classe = classe;
        escalonador->n_count = 0;
    }

    return classe;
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
