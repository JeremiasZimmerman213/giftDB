#include "database.h"
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// init dynamic array
void db_init(Database *db, size_t initial_capacity) {
    db->records = malloc(initial_capacity * sizeof(struct Record));
    db->size = 0;
    db->capacity = initial_capacity;
}


// free dynamic array (for when done with it)
void db_free(Database *db) {
    free(db->records);
    db->records = NULL;
    db->size = 0;
    db->capacity = 0;
}

// adding a record to the dyn array
bool db_add_record(Database *db, struct Record new_record) {
    if (db->size == db->capacity) {
        size_t new_capacity = db->capacity * 2;
        struct Record *new_records = realloc(db->records, new_capacity * sizeof(struct Record));
        if (!new_records) {
            return false;
        }
        db->records = new_records;
        db->capacity = new_capacity;
    }
    db->records[db->size++] = new_record;
    return true;
}

// func to look up a record by req. name
struct Record *db_lookup(Database *db, char *requester_name) {
    for (size_t i = 0; i < db->size; ++i) {
        if (strcmp(db->records[i].requester_name, requester_name) == 0) {
            return &db->records[i];
        }
    }
    return NULL;
}

// parse a record
struct Record parse_record(char *line) {
    struct Record record;
    char *t = strtok((char *)line, ",");
    
    strncpy(record.requester_name, t, sizeof(record.requester_name) - 1);
    record.requester_name[sizeof(record.requester_name) - 1] = '\0';

    t = strtok(NULL, ",");
    strncpy(record.item_name, t, sizeof(record.item_name) - 1);
    record.item_name[sizeof(record.item_name) - 1] = '\0';

    t = strtok(NULL, ",");
    record.date_requested = (time_t)atol(t);

    t = strtok(NULL, ",");
    record.naughty_or_nice = (strcmp(t, "true") == 0);

    return record;
}

// load the csv
bool db_load_csv(struct Database *db, char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return false;

    char line[200];
    
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return false;
    }
    
    while (fgets(line, sizeof(line), f)) {
        struct Record record = parse_record(line);
        db_add_record(db, record);
    }

    fclose(f);
    return true;
}

// write to the csv
bool db_write_csv(Database *db, char *path) {
    FILE *f = fopen(path, "w");
    if (!f) return false;

    fprintf(f, "requester_name,item_name,date_requested,naughty_or_nice\n");
    for (size_t i = 0; i < db->size; ++i) {
        struct Record *record = &db->records[i];
        fprintf(f, "%s,%s,%ld,%s\n",
                record->requester_name,
                record->item_name,
                (long)record->date_requested,
                record->naughty_or_nice ? "true" : "false");
    }
    fclose(f);
    return true;
}