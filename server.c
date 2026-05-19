/*
 * Задание 3-3: Сокеты TCP — СЕРВЕР
 * Вариант 1: Принимает подключение от клиента и отправляет "Hello from server".
 *
 * Компиляция: gcc -Wall -Wextra -o server server.c
 * Запуск:     ./server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT      8888
#define BACKLOG   1

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    const char *msg = "Hello from server";

    /* 1. Создаём TCP-сокет */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Разрешаем повторное использование адреса */
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    /* 2. Привязываем сокет к адресу */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family      = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;   /* Слушаем на всех интерфейсах */
    server_addr.sin_port        = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    /* 3. Начинаем слушать входящие соединения */
    if (listen(server_fd, BACKLOG) == -1) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("[server] Слушаю порт %d...\n", PORT);

    /* 4. Принимаем входящее соединение */
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1) {
        perror("accept");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("[server] Подключился клиент: %s:%d\n",
           inet_ntoa(client_addr.sin_addr),
           ntohs(client_addr.sin_port));

    /* 5. Отправляем строку клиенту */
    if (send(client_fd, msg, strlen(msg), 0) == -1) {
        perror("send");
        close(client_fd);
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("[server] Отправлено: \"%s\"\n", msg);

    /* 6. Закрываем соединения */
    if (close(client_fd) == -1) { perror("close client_fd"); }
    if (close(server_fd) == -1) { perror("close server_fd"); }

    return 0;
}
