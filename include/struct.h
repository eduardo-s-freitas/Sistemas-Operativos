#ifndef STRUCT_H
#define STRUCT_H

#include <stdbool.h>


#define MAX_TITLE 200
#define MAX_AUTHORS 200
#define MAX_PATH 64
#define MAX_FULL_PATH 128
#define MAX_YEAR 5
#define MAX_LINE 512
#define FIFO_NAME_SIZE 32


typedef struct {
    int id;
    char title[MAX_TITLE];
    char authors[MAX_AUTHORS];
    char year[MAX_YEAR];
    char path[MAX_PATH];
} Document;

typedef enum {
    CMD_APPEND = 1,
    CMD_CONSULT,
    CMD_REMOVE,
    CMD_LINE_SEARCH,
    CMD_DOC_SEARCH,
    CMD_SHUTDOWN
} CommandType;

typedef enum {
    CMD_PENDING = 1,
    CMD_SUCCESS,
    CMD_ERROR,
    CMD_NOT_FOUND
} Status;

typedef struct {
    CommandType command_type;
    Document doc;
    int index;
    char keyword[MAX_LINE];
    int n_prc;
    char fifo_name[FIFO_NAME_SIZE];
} ClientRequest;

typedef struct {
    Status status;
    char message[MAX_LINE];
} ServerResponse;

typedef struct {
    int index;
    Document doc;
    bool valid;
    unsigned last_access;
} CacheEntry;


#endif