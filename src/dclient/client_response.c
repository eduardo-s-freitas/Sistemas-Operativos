#include "../../include/dclient/client_response.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void send_response(char *fifo_client){
    int fd_svrclt = open(fifo_client, O_RDONLY);
    if (fd_svrclt < 0) {
        perror("Erro ao abrir FIFO servidor->cliente");
        exit(1);
    }

    ServerResponse res;
    ssize_t bytes = read(fd_svrclt, &res, sizeof(res));
    if (bytes <= 0) {
        perror("Erro ao ler resposta do servidor");
        close(fd_svrclt);
        exit(1);
    }

    printf("%s\n", res.message);
    close(fd_svrclt);
    unlink(fifo_client);
}