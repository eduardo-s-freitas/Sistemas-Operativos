#ifndef COMMANDS_H
#define COMMANDS_H

#include "document.h"

/**
 * @brief Abre o FIFO servidor->cliente para escrita e prepara resposta em caso de erro.
 * 
 * @param res Ponteiro para a estrutura ServerResponse que será atualizada em caso de falha.
 * @return int Descritor de ficheiro aberto, ou -1 em caso de erro.
 */
int open_svrclt(ClientRequest *req, ServerResponse *res);

/**
 * @brief Indexa (adiciona) um novo documento à estrutura de dados.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com os dados do documento a ser indexado.
 * @param res Ponteiro para a estrutura ServerResponse onde será escrita a resposta.
 */
void indexing(ClientRequest *req, ServerResponse *res);

/**
 * @brief Consulta as informações de um documento dado o seu índice.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com o índice do documento.
 * @param res Ponteiro para a estrutura ServerResponse para enviar as informações do documento.
 */
void consulting(ClientRequest *req, ServerResponse *res);

/**
 * @brief Remove um documento da estrutura de dados.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com o índice do documento a remover.
 * @param res Ponteiro para a estrutura ServerResponse para enviar a resposta da operação.
 */
void removing(ClientRequest *req, ServerResponse *res);

/**
 * @brief Pesquisa em quantas linhas de um documento aparece a palavra-chave.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com palavra-chave e índice do documento a pesquisar.
 * @param res Ponteiro para a estrutura ServerResponse com o número de vezes.
 */
void searching_lines(ClientRequest *req, ServerResponse *res);

/**
 * @brief Pesquisa o índice dos documentos da estrutura de dados que contêm a palavra-chave.
 * Irá criar filhos até que chegue no limite de processos filhos pedidos, quando chegar, ele irá
 * esperar um filho terminar para criar outro que mantenha o número de processos ativos em simultâneo.
 * 
 * @param req Ponteiro para a estrutura ClientRequest com a palavra-chave a procurar.
 * @param res Ponteiro para a estrutura ServerResponse com a lista de índices dos documentos encontrados.
 */
void searching_docs(ClientRequest *req, ServerResponse *res);

/**
 * @brief Encerra o servidor e salva o estado atual dos documentos.
 * 
 * @param res Ponteiro para a estrutura ServerResponse.
 */
void shutdown(ClientRequest *req, ServerResponse *res);

#endif