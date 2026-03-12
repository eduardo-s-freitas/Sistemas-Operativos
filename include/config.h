#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include "struct.h"

#define FIFO_CLTSVR "tmp/fifo_cltsvr"

/// @brief Diretório dos documentos
extern char document_folder[MAX_PATH];

/**
 * @brief Lê um pedido do cliente a partir do FIFO.
 * 
 * @param req Ponteiro para a estrutura ClientRequest que será preenchida.
 */
void receive_request(ClientRequest *req);

/**
 * @brief Verifica se o comando recebido deve ser tratado pelo processo pai.
 * 
 * @param req Ponteiro para a estrutura ClientRequest.
 * @return true Se o comando for de controle (append, remove ou shutdown).
 * @return false Se o comando for de consulta ou pesquisa.
 */
bool is_parent(ClientRequest *req);

/**
 * @brief Trata comandos que são responsabilidade do processo pai.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com o comando a executar.
 */
void parent_process(ClientRequest *req);

/**
 * @brief Cria um processo filho para tratar comandos de consulta ou pesquisa.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com o comando a executar.
 */
void child_process(ClientRequest *req);

#endif