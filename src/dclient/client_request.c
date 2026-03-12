#include "../../include/dclient/client_request.h"
#include "../../include/dclient/client_response.h"
#include "../../include/config.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

/**
 * @brief Envia um pedido para o servidor através do FIFO cliente-servidor.
 * Após o envio, chama a função para receber a resposta do servidor.
 * 
 * @param req Ponteiro para a estrutura ClientRequest a ser enviada.
 */
void send_request(ClientRequest *req) {
    int fd = open(FIFO_CLTSVR, O_WRONLY);
    if (fd < 0) {
        perror("Erro ao abrir FIFO cliente->servidor");
        exit(1);
    }

    if (write(fd, req, sizeof(ClientRequest)) != sizeof(ClientRequest)) {
        perror("Erro ao escrever no FIFO cliente->servidor");
        close(fd);
        exit(1);
    }

    close(fd);

    send_response(req->fifo_name);

    unlink(req->fifo_name);
}

/**
 * @brief Cria e inicializa um pedido de cliente com o tipo de comando especificado.
 * 
 * @param cmd Tipo de comando solicitado.
 * @return Estrutura ClientRequest.
 */
ClientRequest create_request(CommandType cmd) {
    ClientRequest req;
    memset(&req, 0, sizeof(req));
    req.command_type = cmd;

    snprintf(req.fifo_name, sizeof(req.fifo_name), "tmp/fifo_cliente_%d", getpid());

    if (mkfifo(req.fifo_name, 0666) == -1) {
        if (errno != EEXIST) {
            perror("Erro ao criar FIFO de resposta do cliente");
            exit(1);
        }
    }

    return req;
}

void index_request(char *title, char *authors, char *year, char *path) {
    ClientRequest req = create_request(CMD_APPEND);
    strcpy(req.doc.title, title);
    strcpy(req.doc.authors, authors);
    strcpy(req.doc.year, year);
    strcpy(req.doc.path, path);

    send_request(&req);
}

void consult_request(char *index) {
    ClientRequest req = create_request(CMD_CONSULT);
    req.index = atoi(index) - 1;

    send_request(&req);
}

void delete_request(char *index) {
    ClientRequest req = create_request(CMD_REMOVE);
    req.index = atoi(index) - 1;

    send_request(&req);
}

void search_lines_request(char *index, char *keyword) {
    ClientRequest req = create_request(CMD_LINE_SEARCH);
    strcpy(req.keyword, keyword);
    req.index = atoi(index) - 1;

    send_request(&req);
}

void search_docs_request(char *keyword, char *prc) {
    ClientRequest req = create_request(CMD_DOC_SEARCH);
    strcpy(req.keyword, keyword);
    req.n_prc = prc ? atoi(prc) : 1;

    send_request(&req);
}

void stop_server_request() {
    ClientRequest req = create_request(CMD_SHUTDOWN);

    send_request(&req);
}
