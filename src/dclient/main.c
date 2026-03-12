#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/dclient/client_request.h"
#include "../../include/dclient/client_response.h"

/**
 * @brief Função principal. Interpreta os argumentos da linha de comando e invoca a operação correspondente.
 * 
 * @param argc Número de argumentos.
 * @param argv Array de argumentos.
 * @return int Código de saída do programa (0 ou 1 em caso de erro).
 */
int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Comando incorreto! Utilize -a, -c, -d, -l, -s ou -f\n");
        return 1;
    }
    else {
        if (argc == 6 && strcmp(argv[1], "-a") == 0)
            index_request(argv[2], argv[3], argv[4], argv[5]);
        else if (argc == 3 && strcmp(argv[1], "-c") == 0)
            consult_request(argv[2]);
        else if (argc == 3 && strcmp(argv[1], "-d") == 0)
            delete_request(argv[2]);
        else if (argc == 4 && strcmp(argv[1], "-l") == 0)
            search_lines_request(argv[2], argv[3]);
        else if ((argc == 3 || argc == 4) && strcmp(argv[1], "-s") == 0)
            search_docs_request(argv[2], argc == 4 ? argv[3] : NULL);  
        else if (argc == 2 && strcmp(argv[1], "-f") == 0)
            stop_server_request();
        else {
            fprintf(stderr, "Comando incorreto! Utilize -a, -c, -d, -l, -s ou -f\n");
            return 1;
        }
    }
    return 0;
}
