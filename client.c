#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>
#include <ctype.h>
#include "database.h"

void print_records(Record *records, size_t count) {
    printf("Requester | Gift             | Date               | Nice\n");
    printf("----------+------------------+--------------------+------\n");
    
    for (size_t i = 0; i < count; i++) {
        struct tm *tm = localtime(&records[i].date_requested);
        char date[32];
        strftime(date, sizeof(date), "%Y-%m-%d %I:%M%p", tm);
        
        printf("%-10s | %-16s | %-19s | %s\n", 
               records[i].requester_name, 
               records[i].item_name, 
               date, 
               records[i].naughty_or_nice ? "yes" : "no");
    }
}

int main() {
    int sock;
    struct sockaddr_in address;

    // socket stuff
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (-1 == sock) {
        perror("socket");
        return 1;
    }

    // server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1 aka localhost
    address.sin_port = htons(3129);

    // Connect to server
    if (-1 == connect(sock, (struct sockaddr*)&address, sizeof(address))) {
        perror("connect");
        return 1;
    }
    printf("Connected to server.\n");

    // inf loop till client leaves
    while (1) {
        struct NetworkCommand cmd = {0};
        char input[64];
        char command[32], name[32], item[32];

        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (sscanf(input, "%31s %31[^\n]", command, name) == 2) {
            if (strcmp(command, "add") == 0) {
                cmd.type = ADD;
                strncpy(cmd.requester_name, name, sizeof(cmd.requester_name) - 1);
                
                printf("Item: ");
                fgets(item, sizeof(item), stdin);
                item[strcspn(item, "\n")] = '\0';
                strncpy(cmd.item_name, item, sizeof(cmd.item_name) - 1);
                
                write(sock, &cmd, sizeof(cmd));
                bool success;
                read(sock, &success, sizeof(success));
                printf("%s\n", success ? "Add successful." : "Add failed.");
            }
            else if (strcmp(command, "update") == 0) {
                cmd.type = UPDATE;
                strncpy(cmd.requester_name, name, sizeof(cmd.requester_name) - 1);
                
                printf("New Item: ");
                fgets(item, sizeof(item), stdin);
                item[strcspn(item, "\n")] = '\0';
                strncpy(cmd.item_name, item, sizeof(cmd.item_name) - 1);
                
                write(sock, &cmd, sizeof(cmd));
                bool success;
                read(sock, &success, sizeof(success));
                printf("%s\n", success ? "Update successful." : "Update failed.");
            }
        }
        else if (strcmp(command, "list") == 0) {
            cmd.type = LIST;
            write(sock, &cmd, sizeof(cmd));
            
            size_t count;
            read(sock, &count, sizeof(count));
            
            Record *records = malloc(sizeof(Record) * count);
            read(sock, records, sizeof(Record) * count);
            
            print_records(records, count);
            free(records);
        }
        else if (strcmp(command, "save") == 0) {
            cmd.type = SAVE;
            write(sock, &cmd, sizeof(cmd));
            
            bool success;
            read(sock, &success, sizeof(success));
            printf("%s\n", success ? "Database saved." : "Save failed.");
        }
        else if (strcmp(command, "exit") == 0) {
            cmd.type = EXIT;
            write(sock, &cmd, sizeof(cmd));
            bool success;
            read(sock, &success, sizeof(success));
            break;
        }
        else if (strcmp(command, "shutdown") == 0) {
            cmd.type = SHUTDOWN;
            write(sock, &cmd, sizeof(cmd));
            int response;
            read(sock, &response, sizeof(response));
            if (response == -1) {
                printf("can't shutdown, there are unsaved changes\n");
                continue;
            }
            printf("shut down\n");
            break;
        }
        else {
            printf("Unknown command.\n");
        }
    }

    close(sock);
    return 0;
}