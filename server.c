#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdbool.h>
#include "database.h"

bool unsaved_changes = false;

bool validate_name(char *name) {
    if (strlen(name) > 31) {
        return false;
    }
    for (const char *p = name; *p; p++) {
        if (!isprint((unsigned char)*p) || *p == ',') {
            return false;
        }
    }
    return true;
}

void handle_client_command(Database *db, struct NetworkCommand *cmd, int client_socket) {
    switch (cmd->type) {
        case LIST: {
            size_t count = db->size;
            write(client_socket, &count, sizeof(count));
            write(client_socket, db->records, sizeof(Record) * count);
            break;
        }
        case ADD: {
            if (!validate_name(cmd->requester_name) || !validate_name(cmd->item_name)) {
                int error = -1;
                write(client_socket, &error, sizeof(error));
                break;
            }

            Record new_record;
            strncpy(new_record.requester_name, cmd->requester_name, sizeof(new_record.requester_name) - 1);
            strncpy(new_record.item_name, cmd->item_name, sizeof(new_record.item_name) - 1);
            new_record.date_requested = time(NULL);
            new_record.naughty_or_nice = true;

            bool success = db_add_record(db, new_record);
            write(client_socket, &success, sizeof(success));
            unsaved_changes = true;
            break;
        }
        case UPDATE: {
            Record *record = db_lookup(db, cmd->requester_name);
            if (!record || !validate_name(cmd->item_name)) {
                int error = -1;
                write(client_socket, &error, sizeof(error));
                break;
            }

            strncpy(record->item_name, cmd->item_name, sizeof(record->item_name) - 1);
            record->date_requested = time(NULL);
            record->naughty_or_nice = false;

            bool success = true;
            write(client_socket, &success, sizeof(success));
            unsaved_changes = true;
            break;
        }
        case SAVE: {
            char *path = "db.csv";
            bool success = db_write_csv(db, path);
            unsaved_changes = false;
            write(client_socket, &success, sizeof(success));
            break;
        }
        case EXIT: {
            int success = 1;
            write(client_socket, &success, sizeof(success));
            break;
        }
        case SHUTDOWN: {
            int success = 1;
            write(client_socket, &success, sizeof(success));
            return;
        }
    }
}

int main(void) {
    Database db;
    db_init(&db, 10);
    
    char *path = "db.csv";
    if (!db_load_csv(&db, path)) {
        perror("Failed to load records\n");
        return 1;
    }
    printf("Loaded %ld records\n", db.size);

    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        return 1;
    }

    // normal socket setup
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(3129);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // binding the socker
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        return 1;
    }

    // listen the socket from client
    listen(server_socket, 1);
    printf("Awaiting incoming connection.\n");

    while (1) {
        // accepting da client
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // confirmation
        printf("Client connected.\n");


        // get the client input command
        struct NetworkCommand cmd;
        while (read(client_socket, &cmd, sizeof(cmd)) > 0) {
            // if the command is shutdown then we kill this server
            if (cmd.type == SHUTDOWN) {
                if (!unsaved_changes) {
                    printf("WE GOT SHUTDOWN\n");
                    handle_client_command(&db, &cmd, client_socket);
                    close(server_socket);
                    db_free(&db);
                    return 0;
                } else {
                    int error = -1;
                    write(client_socket, &error, sizeof(error));
                    printf("There are unsaved changes, not going to shutdown.");
                }
            } else {
                handle_client_command(&db, &cmd, client_socket);
            }
        }

        close(client_socket);
        printf("Client disconnected.\n");
    }

    // free all the allocated memory stuff
    close(server_socket);
    db_free(&db);
    return 0;
}