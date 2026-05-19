/*
 * Задание 3-3: Сокеты TCP — КЛИЕНТ
 * Вариант 1: Подключается к серверу и получает строку.
 *
 * Компиляция: gcc -Wall -Wextra -o client client.c
 * Запуск:     ./client   (после запуска server)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define PORT      8888
#define BUF_SIZE  256

int main(void) {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buf[BUF_SIZE];
    ssize_t bytes_recv;

    /* 1. Создаём TCP-сокет */
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* 2. Задаём адрес сервера */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family      = AF_INET;
    server_addr.sin_port        = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    /* 3. Подключаемся к серверу */
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("[client] Подключился к %s:%d\n", SERVER_IP, PORT);

    /* 4. Получаем данные */
    bytes_recv = recv(sock_fd, buf, sizeof(buf) - 1, 0);
    if (bytes_recv == -1) {
        perror("recv");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    buf[bytes_recv] = '\0';
    printf("[client] Получено: \"%s\"\n", buf);

    /* 5. Закрываем сокет */
    if (close(sock_fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return 0;
}
