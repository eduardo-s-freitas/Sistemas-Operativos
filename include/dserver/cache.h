#ifndef CACHE_H
#define CACHE_H

#include "struct.h"

/**
 * @brief Inicializa uma cache com todos os valores valid como falso
 * 
 */
void init_cache();

/**
 * @brief Verifica se um Documento válido, dado um índice, está em cache
 * 
 * @param index Índice a procurar na cache
 * @return Document* Devolve o Documento caso ele esteja em cache, se não retorna NULL 
 */
Document *cache_lookup(int index);

/**
 * @brief Adiciona um documento na cache
 * 
 * @param index Índice da cache em que o documento será inserido
 * @param doc Documento a ser adicionado
 */
void cache_add(int index, Document *doc);

/**
 * @brief Remove um documento da cache
 * 
 * @param index Índice do documento a remover
 */
void cache_remove(int index);

/**
 * @brief Atualiza os índices dos documentos na cache após remover um documento da estrutura de dados
 * 
 * @param removed_index Índice do documento removido
 */
void cache_update_index(int removed_index);

#endif
