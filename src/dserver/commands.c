#include "../../include/dserver/commands.h"
#include "../../include/dserver/document.h"
#include "../../include/dserver/cache.h"
#include "../../include/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <wait.h>

int open_svrclt(ClientRequest *req, ServerResponse *res) {
    int fd = open(req->fifo_name, O_WRONLY);
    if (fd < 0) {
        res->status = CMD_ERROR;
        snprintf(res->message, sizeof(res->message), "Erro ao abrir FIFO servidor->cliente: %s\n", req->fifo_name);
    }
    return fd;
}



void indexing(ClientRequest *req, ServerResponse *res) {
    int fd_stc = open_svrclt(req, res);
    if (fd_stc >= 0) {
        if (counter_docs >= MAX_DOCS) {
            res->status = CMD_ERROR;
            snprintf(res->message, sizeof(res->message), "Limite de documentos atingido.\n");
        }
        else {
            req->doc.id = counter_docs + 1;
            documentos[counter_docs] = req->doc;
            counter_docs++;

            res->status = CMD_SUCCESS;   
            snprintf(res->message, sizeof(res->message), "Document %d indexed", req->doc.id);
        }
    }
    write(fd_stc, res, sizeof(ServerResponse));
    close(fd_stc);
}

void consulting(ClientRequest *req, ServerResponse *res) {
    if (req->index < 0 || req->index >= counter_docs) {
        res->status = CMD_NOT_FOUND;
        snprintf(res->message, sizeof(res->message), "Índice fora do intervalo de procura.");
    }
    else {
        Document *doc = cache_lookup(req->index);
        if (!doc) {
            doc = &documentos[req->index];
            cache_add(req->index, doc);
        }
        res->status = CMD_SUCCESS;
        snprintf(res->message, sizeof(res->message), "Title: %s\nAuthors: %s\nYear: %s\nPath: %s", 
                doc->title, doc->authors, doc->year, doc->path);
    }
    int fd_stc = open_svrclt(req, res);
    write(fd_stc, res, sizeof(ServerResponse));
    close(fd_stc);
}

void removing(ClientRequest *req, ServerResponse *res) {
    int fd_stc = open_svrclt(req, res);
    if (fd_stc >= 0) {
        if (req->index < 0 || req->index >= counter_docs) {
            res->status = CMD_NOT_FOUND;
            snprintf(res->message, sizeof(res->message), "Indíce fora do intervalo de procura.");
        }
        else {
            cache_remove(req->index);
            cache_update_index(req->index);

            for (int i = req->index; i < counter_docs; i++) {
                documentos[i] = documentos[i + 1];
            }
            counter_docs--;
    
            res->status = CMD_SUCCESS;
            snprintf(res->message, sizeof(res->message), "Index entry %d deleted", req->index + 1);
        }
    }

    write(fd_stc, res, sizeof(ServerResponse));
    close(fd_stc);
}

void searching_lines(ClientRequest *req, ServerResponse *res) {
    int fd_stc = open_svrclt(req, res);
    if(fd_stc >= 0) {
        if (req->index < 0 || req->index >= counter_docs) {
            res->status = CMD_NOT_FOUND;
            snprintf(res->message, sizeof(res->message), "Índice inválido para pesquisa.");
        } else {
            int pipefd[2];
            if (pipe(pipefd) == -1) {
                res->status = CMD_ERROR;
                snprintf(res->message, sizeof(res->message), "Erro ao criar pipe.\n");
                return;
            }
    
            pid_t pid = fork();
    
            if (pid == 0) {
                close(pipefd[0]); // Fecha Leitura
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);
    
                char full_path[MAX_FULL_PATH];
                snprintf(full_path, sizeof(full_path), "%s/%s", document_folder, documentos[req->index].path);
                execlp("grep", "grep", "-c", "-w", req->keyword, full_path, (char *)NULL);
                perror("Erro ao executar grep");
                exit(1);
            } else if (pid > 0) {
                close(pipefd[1]); // Fecha escrita
                char buffer[128];
                ssize_t n = read(pipefd[0], buffer, sizeof(buffer) - 1);
                if (n > 0) {
                    buffer[n] = '\0';
    
                    if (buffer[n - 1] == '\n')
                        buffer[n - 1] = '\0';
                    res->status = CMD_SUCCESS;
                    snprintf(res->message, sizeof(res->message), "%s", buffer);
                } else {
                    res->status = CMD_ERROR;
                    snprintf(res->message, sizeof(res->message), "Erro ao ler resposta do grep.");
                }
    
                close(pipefd[0]);
                wait(NULL);
            } else {
                res->status = CMD_ERROR;
                snprintf(res->message, sizeof(res->message), "Erro no fork.\n");
            }
        }
    }
    
    write(fd_stc, res, sizeof(ServerResponse));
    close(fd_stc);
}

void searching_docs(ClientRequest *req, ServerResponse *res) {
    int fd_stc = open_svrclt(req, res);

    if (fd_stc >= 0) {
        char buffer[MAX_LINE] = "[ ";
        int offset = 2;
        int processos_ativos = 0;
        int resultados[counter_docs];
        pid_t pids[counter_docs];
        int resultado_count = 0;

        for (int i = 0; i < counter_docs; i++) {
            pid_t pid = fork();

            if (pid == 0) {
                char full_path[MAX_FULL_PATH];
                snprintf(full_path, sizeof(full_path), "%s/%s", document_folder, documentos[i].path);

                if (access(full_path, F_OK) != 0) {
                    perror("Ficheiro não encontrado:");
                    exit(1);
                }
                execlp("grep", "grep", "-q", req->keyword, full_path, (char *)NULL);
                perror("Erro ao executar grep");
                exit(1);
            } 
            else if (pid > 0) {
                pids[i] = pid;
                processos_ativos++;
            }
            else {
                perror("Erro no fork");
            }

            // verifica se pode continuar o for e adicionar mais um processo ou precisa esperar um processo acabar
            if (processos_ativos >= req->n_prc) {
                int status;
                pid_t end_pid = wait(&status);
                processos_ativos--;

                if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                    for (int j = 0; j <= i; j++) {
                        if (pids[j] == end_pid) {
                            resultados[resultado_count++] = documentos[j].id;
                            break;
                        }
                    }
                }
            }
        }

        //Pai espera os filhos que possam estar a correr ainda
        while (processos_ativos > 0) {
            int status;
            pid_t end_pid = wait(&status);
            processos_ativos--;

            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                for (int j = 0; j <= counter_docs; j++) {
                    if (pids[j] == end_pid) {
                        resultados[resultado_count++] = documentos[j].id;
                        break;
                    }
                }
            }
        }

        for (int j = 0; j < resultado_count; j++) {
            offset += snprintf(buffer + offset, MAX_LINE - offset, "%d, ", resultados[j]);
        }

        if (offset > 2) {
            buffer[offset - 2] = ' ';
            buffer[offset - 1] = ']';
            buffer[offset] = '\0';
        } 
        else {
            buffer[offset] = ']';
            buffer[offset + 1] = '\0';
        }

        res->status = CMD_SUCCESS;
        snprintf(res->message, sizeof(res->message), "%s", buffer); 
    }
    write(fd_stc, res, sizeof(ServerResponse));
    close(fd_stc);
}


void shutdown(ClientRequest *req, ServerResponse *res) {
    save_meta_info();
    int fd_stc = open_svrclt(req, res);
    
    if (fd_stc >= 0) {
        res->status = CMD_SUCCESS;
        snprintf(res->message, sizeof(res->message), "Server is shutting down.");
    }

    write(fd_stc, res, sizeof(ServerResponse));
    close(fd_stc);
    unlink(FIFO_CLTSVR);
    exit(0);
}