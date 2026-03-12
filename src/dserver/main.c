#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "../../include/struct.h"
#include "../../include/dserver/commands.h"
#include "../../include/dserver/cache.h"
#include "../../include/config.h"

char document_folder[MAX_PATH];

/**
 * @brief Cria um fifo de resposta,
 * processa o pedido que o cliente fornece
 * e encaminha a resposta através do fifo.
 * 
 * @param argc Número de argumentos
 * @param argv Array de argumentos
 * @return int Código de saída do programa (0 ou 1 em caso de erro).
 */
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "É preciso fazer: %s <diretório_dataset> <tamanho_cache>\n", argv[0]);
        exit(1);
    }
    strncpy(document_folder, argv[1], MAX_PATH);
    int size = atoi(argv[2]);
    if (size <= 0) {
        fprintf(stderr, "Erro: Tamanho da cache inválido.\n");
        exit(1);
    }

    load_meta_info();
    init_cache(size);

    if (mkfifo(FIFO_CLTSVR, 0666) == -1 && errno != EEXIST) {
        perror("Erro ao criar FIFO cliente->servidor");
        exit(1);
    }

    printf("Servidor pronto. A ouvir pedidos...\n");

    while (1) {
        ClientRequest req;
        receive_request(&req);

        if (is_parent(&req)) {
            parent_process(&req);
        } else {
            child_process(&req);
        }
    }

    return 0;
}



