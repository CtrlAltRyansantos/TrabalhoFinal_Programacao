#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "escalonador.h"

#define DEBUG 1

struct Mapeamento {
    const char *classe;
    int valor;
};

static const struct Mapeamento mapa[] = {
    {"Pocketnaro", 1},
    {"Ouro",       2},
    {"Prata",      3},
    {"Bronze",     4},
    {"Leezu",      5}
};

int valor_de(const char *classe) {
    /* retorna o numero da classe associado ao nome, segundo o mapeamento 
       retorna -1 caso nome da classe seja invalido */
    int i;

    for (i = 0; i < sizeof(mapa) / sizeof(mapa[0]); i++) {
        if (strcmp(classe, mapa[i].classe) == 0) {
            return mapa[i].valor;
        }
    }
    return -1;
}

void e_inicializar (Escalonador *escalonador, int caixas, int delta_t,
                    int n_1, int n_2, int n_3, int n_4, int n_5) {
                        
    /* uso na main:
       Escalonador escalonador;
       e_inicializar(&escalonador);
       */
    int i;
    Log *log;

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
        if (escalonador->timer_caixa == NULL) {
            printf("ERRO NA ALOCACAO DO TIMER_CAIXA\n");
            return;
        }
        for (i = 0; i < caixas; i++) {
            escalonador->timer_caixa[i] = 0;
        }

        log_inicializar(&log);
        escalonador->log = log;

        for(i = 0; i < 5; i++){
            escalonador->filas[i] = f_inicializar();  /* inicializa 5 filas onde a fila da 
                                                       classe i esta em filas[i-1]  */
        }
    } else {
        printf('ERRO NA INICIALIZACAO DO ESCALONADOR\n');
    }
}

int e_inserir_por_fila (Escalonador *escalonador, int classe, int num_conta, int qtde_operacoes) {

    if(classe > 5 || classe < 1 || escalonador == NULL){
        return 0;
    }

    return f_inserir(escalonador->filas[classe - 1], num_conta, qtde_operacoes);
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
        return -1;
    }
    for(i = 0; i < 5; i++){
        if(escalonador->filas[i]->tamanho){
            quantidade += escalonador->filas[i]->tamanho;
        }        
    }
    return quantidade;
}

int e_consultar_tempo_prox_cliente (Escalonador *escalonador) {
    int K;

    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }

    K = e_consultar_prox_qtde_oper(escalonador);

    return K * escalonador->delta_t;
}

int e_conf_por_arquivo (Escalonador *escalonador, char *nome_arq_conf) {
    FILE *arq;
    int n_caixas, delta_t;
    int n_1, n_2, n_3, n_4, n_5;
    int classe;
    int conta, qtde_op;
    char nome_classe[11];

    if (escalonador == NULL || nome_arq_conf == NULL) {
        return 0;
    }

    arq = fopen(nome_arq_conf, "r");

    if (arq == NULL) return 0;

    /* le o arquivo salvando as informacoes */
    if (fscanf(arq, "qtde de caixas = %d\n", &n_caixas) != 1) {
        fclose(arq);
        return 0;
    }

    if (fscanf(arq, "delta t = %d\n", &delta_t) != 1) {
        fclose(arq);
        return 0;
    }

    if (fscanf(arq, "disciplina de escalonamento = {%d,%d,%d,%d,%d}\n",
        &n_1, &n_2, &n_3, &n_4, &n_5) != 5) {
            fclose(arq);
            return 0;
    }

    if (DEBUG) {
        printf("caixas = %d\n", n_caixas);
        printf("delta t = %d\n", delta_t);
        printf("n_1 = %d\n", n_1);
        printf("n_2 = %d\n", n_2);
        printf("n_3 = %d\n", n_3);
        printf("n_4 = %d\n", n_4);
        printf("n_5 = %d\n", n_5);
    }

    e_inicializar(escalonador, n_caixas, delta_t, n_1, n_2, n_3, n_4, n_5);

    while (fscanf(arq, "%10s - conta %d - %d operacao(oes)", nome_classe, &conta, &qtde_op) == 3) {
        classe = valor_de(nome_classe);
        /* retorna erro se nome_classe nao for valido ou se ocorreu erro na insercao */
        if (classe == -1 || !e_inserir_por_fila(escalonador, classe, conta, qtde_op)) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

void e_rodar (Escalonador *escalonador, char *nome_arq_in, char *nome_arq_out);
