#include "../../include/dserver/document.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#define META_INFO_FILE "meta_info.dat"

Document documentos[MAX_DOCS];
int counter_docs = 0;

void save_meta_info() {
    int fd = open(META_INFO_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0) {
        perror("Erro ao abrir ficheiro para salvar meta-informação");
        return;
    }
    
    ssize_t bytes = write(fd, documentos, sizeof(Document) * counter_docs);
    if (bytes != sizeof(Document)*counter_docs)
        perror("Erro ao salvar meta-informação");
    close(fd);
}

void load_meta_info() {
    int fd = open(META_INFO_FILE, O_RDONLY);
    if (fd < 0) {
        if (errno != ENOENT)
            perror("Erro ao abrir ficheiro para carregar meta-informação");
        return;
    }
    ssize_t bytes = read(fd, documentos, sizeof(Document) * MAX_DOCS);
    if (bytes < 0) {
        perror("Erro ao carregar meta-informação");
        counter_docs = 0;
    } else
        counter_docs = bytes / sizeof(Document); 

    close(fd);
}