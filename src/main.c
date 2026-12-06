#include <stdio.h>
#include <escalonador.h>
#include <stdlib.h>

/* Ryan dos Santos Oliveira - 601412
   Rodrigo Sousa Barbosa    - 595997 */


int main (int narg, char *argv[]){
    int numero;
    char path_in[64], path_out[64];
    Escalonador e;
    
    
    if( narg < 2) {
        printf("passe o numero do arquivo desejado como argumento \n");
        printf("uso: %s /Casos_de_Teste/<numero_do_arquivo>\n", argv[0]);
        return 1;
    }

    if((numero = atoi(argv[1])) < 1 || numero > 9999){
        printf("digite uma entrada valida \n");
        return 1;
    }
    

    /* monta o path de entrada e saida para os casos de teste */
    snprintf(path_in, sizeof(path_in), "Casos_de_Teste/entrada-%04d.txt", numero);
    snprintf(path_out, sizeof(path_out), "outputs/output_saida-%04d.txt", numero);

    e_rodar(&e, path_in, path_out);
}

    