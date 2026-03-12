#ifndef CLIENT_RESPONSE_H
#define CLIENT_RESPONSE_H

#include "struct.h"
/**
 * @brief Lê a resposta do servidor através do FIFO servidor-cliente e a imprime no stdout.
 * 
 * @param fifo_client Nome do fifo do cliente 
 */
void send_response(char *fifo_client);

#endif
