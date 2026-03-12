#include "../../include/config.h"
#include "../../include/struct.h"
#include "../../include/dserver/commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/wait.h>


void receive_request(ClientRequest *req) {
    int fd_cltsvr = open(FIFO_CLTSVR, O_RDONLY);
    if (fd_cltsvr < 0) {
        perror("Erro ao abrir FIFO cliente->servidor");
        exit(EXIT_FAILURE);
    }

    ssize_t bytes = read(fd_cltsvr, req, sizeof(ClientRequest));
    close(fd_cltsvr);

    if (bytes != sizeof(ClientRequest)) {
        fprintf(stderr, "Erro ao ler dados ou dados incompletos.\n");
        exit(EXIT_FAILURE);
    }
}

bool is_parent(ClientRequest *req) {
    return (req->command_type == CMD_APPEND ||
            req->command_type == CMD_REMOVE ||
            req->command_type == CMD_SHUTDOWN);
}

void parent_process(ClientRequest *req) {
    ServerResponse res;
    memset(&res, 0, sizeof(res));
    res.status = CMD_PENDING;

    switch (req->command_type) {
        case CMD_APPEND:
            indexing(req, &res);
            break;
        case CMD_REMOVE:
            removing(req, &res);
            break;
        case CMD_SHUTDOWN:
            shutdown(req, &res);
            break;
        default:
            fprintf(stderr, "Comando inválido para execução no pai.\n");
    }
}

void child_process(ClientRequest *req) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Erro no fork()");
        return;
    }

    if (pid == 0) { // Processo filho
        ServerResponse res;
        memset(&res, 0, sizeof(res));
        res.status = CMD_PENDING;

        switch (req->command_type) {
            case CMD_CONSULT:
                consulting(req, &res);
                break;
            case CMD_LINE_SEARCH:
                searching_lines(req, &res);
                break;
            case CMD_DOC_SEARCH:
                searching_docs(req, &res);
                break;
            default:
                fprintf(stderr, "Comando de leitura desconhecido.\n");
        }

        exit(0);
    } else {
        wait(NULL);
    }
}