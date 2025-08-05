#include<stdio.h>
/*
Name:Vidya V K
Date:
Description:
Sample Input:
Sample output:
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 12345
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

typedef struct {
    int socket;
    struct sockaddr_in address;
    int index;
} client_t;

client_t *clients[MAX_CLIENTS];
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Broadcast message to all clients
void broadcast_message(char *message, int sender_socket) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] && clients[i]->socket != sender_socket) {
            send(clients[i]->socket, message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

// Handle client communication
void *handle_client(void *arg) {
    client_t *cli = (client_t *)arg;
    char buffer[BUFFER_SIZE];

    printf("Client %d connected.\n", cli->index);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(cli->socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Client %d disconnected.\n", cli->index);
            close(cli->socket);

            pthread_mutex_lock(&clients_mutex);
            clients[cli->index] = NULL;
            pthread_mutex_unlock(&clients_mutex);

            free(cli);
            pthread_exit(NULL);
        }

        printf("Client %d: %s", cli->index, buffer);
        broadcast_message(buffer, cli->socket);
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Create TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server address setup
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for clients
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket == -1) {
            perror("Accept failed");
            continue;
        }

        // Create new client structure
        client_t *new_client = (client_t *)malloc(sizeof(client_t));
        new_client->socket = client_socket;
        new_client->address = client_addr;

        // Add client to the list
        pthread_mutex_lock(&clients_mutex);
        int index = -1;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] == NULL) {
                clients[i] = new_client;
                new_client->index = i;
                index = i;
                break;
            }
        }
        pthread_mutex_unlock(&clients_mutex);

        if (index == -1) {
            printf("Server is full! Rejecting client.\n");
            close(client_socket);
            free(new_client);
            continue;
        }

        // Create a new thread for the client
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void *)new_client);
        pthread_detach(thread);
    }

    close(server_socket);
    return 0;
}

