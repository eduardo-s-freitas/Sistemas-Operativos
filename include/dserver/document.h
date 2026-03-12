#ifndef DOCUMENT_H
#define DOCUMENT_H

#include "struct.h"

#define MAX_DOCS 1700
#define META_INFO_FILE "meta_info.dat"

extern Document documentos[MAX_DOCS];
extern int counter_docs;

/**
 * @brief Salve a meta-informação atual da estrutura de dados em disco.
 * Tem o objetivo de dar persistência ao código.
 *  */
void save_meta_info();

/**
 * @brief Carrega a meta-informação que está em disco para a estrutura de dados Documentos. 
 * 
 */
void load_meta_info();

#endif
