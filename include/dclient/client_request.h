#ifndef CLIENT_REQUEST_H
#define CLIENT_REQUEST_H 


/**
 * @brief Envia um pedido de indexação de documento ao servidor.
 * 
 * @param title Título do documento.
 * @param authors Autores do documento.
 * @param year Ano de publicação.
 * @param path Caminho do ficheiro do documento.
 */
void index_request(char *title, char *authors, char *year, char *path);

/**
 * @brief Envia um pedido de consulta de documento ao servidor pelo índice fornecido.
 * 
 * @param index Índice do documento a consultar.
 */
void consult_request(char *index);

/**
 * @brief Envia um pedido de remoção de documento ao servidor pelo índice fornecido.
 * 
 * @param index Índice do documento a remover.
 */
void delete_request(char *index);

/**
 * @brief Envia um pedido de pesquisa que irá contar o número de linhas 
 * que contém uma palavra-chave em um documento específico.
 * 
 * @param index Índice do documento a pesquisar.
 * @param keyword Palavra-chave a ser pesquisada.
 */
void search_lines_request(char *index, char *keyword);

/**
 * @brief Envia um pedido de pesquisa por palavra-chave em múltiplos documentos.
 * Permite especificar um número máximo de processos simultâneos.
 * 
 * @param keyword Palavra-chave a ser pesquisada.
 * @param prc Número máximo de processos simultâneos (se NULL, valor padrão é 1).
 */
void search_docs_request(char *keyword, char *prc);

/**
 * @brief Envia um pedido para parar o servidor.
 */
void stop_server_request();

#endif