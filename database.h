#ifndef DATABASE_H
#define DATABASE_H

#include <stdbool.h>
#include <time.h>
#include <stddef.h>

#define MAX_NAME_LENGTH 31

// define record struct
struct Record {
    char requester_name[50];
    char item_name[50];
    time_t date_requested;
    bool naughty_or_nice;
};

typedef struct Record Record;

// dynamic array struct
struct Database {
    Record *records;
    size_t size;
    size_t capacity;
};

typedef struct Database Database;

// Common protocol for network communication
enum CommandType {
    LIST,
    ADD,
    UPDATE,
    SAVE,
    EXIT,
    SHUTDOWN
};

// this what we mean by how we send command over the network?
// would this be the "efficient" choice to send data accross network?
struct NetworkCommand {
    enum CommandType type;
    char requester_name[32];
    char item_name[32];
};

// function headers
void db_init(Database *db, size_t initial_capacity);
void db_free(Database *db);
bool db_add_record(Database *db, Record new_record);
Record *db_lookup(Database *db, char *requester_name);
struct Record parse_record(char *line);
bool db_load_csv(Database *db, char *path);
bool db_write_csv(Database *db, char *path);

#endif