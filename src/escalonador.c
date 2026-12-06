#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "escalonador.h"

#define DEBUG 1

static const char *mapa[] = {
    "Pocketnaro",
    "Ouro",  
    "Prata", 
    "Bronze",
    "Leezu"
 };

int valor_de(const char *classe) {
    /* retorna o numero da classe associado ao nome, segundo o mapeamento 
       retorna -1 caso nome da classe seja invalido */
    int i;

    for (i = 0; i < 5; i++) {
        if (strcmp(classe, mapa[i]) == 0) {
            return i + 1;
        }
    }
    return -1;
}

char const *nome_de(int classe) {
    /* retorna o nome da classe associado ao numero, segundo o mapeamento
       retorna -1 caso numero seja invalido */
    if (classe < 1 || classe > 5) {
        return "invalido";
    }

    return mapa[classe - 1];
}

void e_inicializar (Escalonador *escalonador, int caixas, int delta_t,
                    int n_1, int n_2, int n_3, int n_4, int n_5) {
                        
    /* inicializa o escalonador e seus atributos */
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
            perror("ERRO NA ALOCACAO DO TIMER_CAIXA\n");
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
        // perror('ERRO NA INICIALIZACAO DO ESCALONADOR\n');
    }
}

int e_inserir_por_fila (Escalonador *escalonador, int classe, int num_conta, int qtde_operacoes) {
    /* insere o cliente na fila da sua classe */

    if(classe > 5 || classe < 1 || escalonador == NULL){
        return 0;
    }

    return f_inserir(escalonador->filas[classe - 1], num_conta, qtde_operacoes);
}


int e_obter_prox_num_conta(Escalonador *escalonador) {
    /* retorna o numero de conta do proximo cliente a ser atendido, 
       retirando-o da fila
       
       retorna -1 caso a fila esteja vazia 
    */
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
    /* retorna o numero de conta do proximo cliente a ser atendido, 
       sem o retirar da fila
       
       retorna -1 caso a fila esteja vazia 
    */
    int classe;

    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }
    
    classe = e_consultar_prox_fila(escalonador);

    return f_consultar_proxima_chave(escalonador->filas[classe]);
    
}

int e_consultar_prox_qtde_oper (Escalonador *escalonador) {
    /* retorna a quantidade de operacoes do proximo cliente a ser atendido
       
       retorna -1 caso a fila esteja vazia
    */
    int classe;
    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }
    
    classe = e_consultar_prox_fila(escalonador);
    
    return f_consultar_proximo_valor(escalonador->filas[classe]);
}

int e_consultar_prox_fila(Escalonador *escalonador) {
    /* retorna a proxima fila/classe a ser atendida (0 a 4) */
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
    /* retorna a quantidade total de clientes esperando para ser atendidos 
    
       retorna -1 caso a fila esteja vazia
    */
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
    /* retorna o tempo de atendimento do proximo cliente a ser atendido
    
       retorna -1 caso a fila esteja vazia
    */
    int K;

    if(escalonador == NULL || e_consultar_qtde_clientes(escalonador) == 0){
        return -1;
    }

    K = e_consultar_prox_qtde_oper(escalonador);

    return K * escalonador->delta_t;
}

int e_conf_por_arquivo (Escalonador *escalonador, char *nome_arq_conf) {
    /* le o arquivo de entrada (configuracao) e salva as configuracoes 
       no escalonador */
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
        printf("delta T = %d\n", delta_t);
        printf("n_1 = %d\n", n_1);
        printf("n_2 = %d\n", n_2);
        printf("n_3 = %d\n", n_3);
        printf("n_4 = %d\n", n_4);
        printf("n_5 = %d\n", n_5);
    }

    e_inicializar(escalonador, n_caixas, delta_t, n_1, n_2, n_3, n_4, n_5);

    while (fscanf(arq, "%10s - conta %d - %d operacao(oes)", nome_classe, &conta, &qtde_op) == 3) {
    classe = valor_de(nome_classe);

    if (classe == -1) {
        fprintf(stderr, "classe invalida: '%s'\n", nome_classe);
        fclose(arq);
        return 0;
    }
    if (!e_inserir_por_fila(escalonador, classe, conta, qtde_op)) {
        fprintf(stderr, "falha ao inserir: classe=%d conta=%d op=%d\n", classe, conta, qtde_op);
        fclose(arq);
        return 0;
    }
}

    fclose(arq);
    return 1;
}

void e_rodar (Escalonador *escalonador, char *nome_arq_in, char *nome_arq_out) {
    /* recebe o arquivo de entrada e roda a simulacao, escrevendo o resultado
       no arquivo de saida*/
    FILE *output;
    int char_count;
    int T, T_restante, caixa;
    int conta, num_classe, tempo, qtde_op, qtde_clientes;
    char nome_classe[10];
    
    /* estatisticas */
    float t_medio, media_op = 0.0;
    int qtde_op_por_classe[] = {0, 0, 0, 0, 0};
    int *cliente_por_caixa;

    if (escalonador == NULL || nome_arq_in == NULL || nome_arq_out == NULL) {
        perror("ERRO AO RODAR SIMULACAO\n");
        return;
    }

    /* inicializa o escalonador com as configs do input, retornando caso haja erro */
    if (!e_conf_por_arquivo(escalonador, nome_arq_in)) {
        perror("ERRO AO LER ARQUIVO\n");
        return;
    }

    output = fopen(nome_arq_out, "w");

    if (output == NULL) {
        perror("ERRO AO ESCREVER ARQUIVO");
        return;
    }

    cliente_por_caixa = (int*) malloc(escalonador->caixas * sizeof(int));
    for (caixa = 0; caixa < escalonador->caixas; caixa++) {
        cliente_por_caixa[caixa] = 0;
    }

    /* comeco da simulacao */
    for (T = 0; e_consultar_qtde_clientes(escalonador) > 0; T++) {

        /* itera sobre os caixas, chamando clientes para os caixas livres*/
        for (caixa = 0; caixa < escalonador->caixas; caixa++) {
            
            if (escalonador->timer_caixa[caixa] <= 0 && e_consultar_qtde_clientes(escalonador) > 0) {
                cliente_por_caixa[caixa]++;
                
                num_classe = e_consultar_prox_fila(escalonador) + 1;
                strcpy(nome_classe, nome_de(num_classe));
                tempo = e_consultar_tempo_prox_cliente(escalonador);
                qtde_op = e_consultar_prox_qtde_oper(escalonador);
                qtde_op_por_classe[num_classe - 1] += qtde_op;
                
                /* remove cliente da fila */
                conta = e_obter_prox_num_conta(escalonador);
                
                /* incerementar timer do caixa */
                escalonador->timer_caixa[caixa] += tempo;
                
                /* salvar registro no log */
                log_registrar(&escalonador->log, conta, num_classe, T, caixa + 1, tempo);

                /* escrever no output */
                char_count = fprintf(output, "T = %d min: Caixa %d chama da categoria %s cliente da conta %d para realizar %d operacao(oes).\n",
                                     T, caixa + 1, nome_classe, conta, qtde_op);
                if (char_count < 0) {
                    perror("ERRO AO ESCREVER ARQUIVO");
                    return;
                }
            }

            escalonador->timer_caixa[caixa]--;
        }

    }

    /* checa tempo ate ultimo cliente terminar de ser atendido*/
    T_restante = 0;
    for (caixa = 0; caixa < escalonador->caixas; caixa++) {
        if (escalonador->timer_caixa[caixa] > T_restante) {
            T_restante = escalonador->timer_caixa[caixa];
        }
    }
    /* incrementa tempo restante ao tempo total */
    T = T + T_restante;


    /* imprimindo estatisticas finais */
    char_count = fprintf(output, "Tempo total de atendimento: %d minutos.\n", T);
    if (char_count < 0) {
        perror("ERRO AO ESCREVER ARQUIVO");
        return;
    }

    for (num_classe = 1; num_classe < 6; num_classe++) {
        strcpy(nome_classe, nome_de(num_classe));
        if(strcmp(nome_classe, "Leezu") == 0){
            strcpy(nome_classe, "Comuns");
        }
        qtde_clientes = log_obter_contagem_por_classe(escalonador->log, num_classe);
        t_medio = log_media_por_classe(escalonador->log, num_classe);

        char_count = fprintf(output, "Tempo medio de espera dos %d clientes %s: %.2f\n", qtde_clientes, nome_classe, t_medio);
        if (char_count < 0) {
            perror("ERRO AO ESCREVER ARQUIVO");
            return;
        }
    }

    for (num_classe = 1; num_classe < 6; num_classe++) {
        strcpy(nome_classe, nome_de(num_classe));
        media_op = (float) qtde_op_por_classe[num_classe - 1] / log_obter_contagem_por_classe(escalonador->log, num_classe);

        char_count = fprintf(output, "Quantidade media de operacoes por cliente %s = %.2f\n", nome_classe, media_op);
        if (char_count < 0) {
            perror("ERRO AO ESCREVER ARQUIVO");
            return;
        }
    }

    for (caixa = 0; caixa < escalonador->caixas; caixa++) {
        char_count = fprintf(output, "O caixa de número %d atendeu %d clientes.\n", caixa + 1, cliente_por_caixa[caixa]);
        if (char_count < 0) {
            perror("ERRO AO ESCREVER ARQUIVO");
            return;
        }
    }

    fclose(output);
    free(cliente_por_caixa);
    free(escalonador->timer_caixa);
}
