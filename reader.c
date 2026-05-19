/*
 * Задание 3-2: Именованные каналы FIFO — ЧИТАЮЩИЙ процесс
 * Вариант 1: Открывает myfifo, читает строку и выводит её.
 *
 * Компиляция: gcc -Wall -Wextra -o reader reader.c
 * Запуск:     ./reader   (запускать ПЕРВЫМ или параллельно с writer)
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_PATH "./myfifo"
#define BUF_SIZE  256

int main(void) {
    int fd;
    char buf[BUF_SIZE];
    ssize_t bytes_read;

    /* Создаём FIFO на случай, если reader стартует первым */
    if (mkfifo(FIFO_PATH, 0666) == -1) {
        perror("mkfifo");
        /* Продолжаем — возможно, FIFO уже создан writer'ом */
    }

    printf("[reader] Открываю FIFO '%s' для чтения (жду writer'а)...\n", FIFO_PATH);

    /* Открываем FIFO для чтения (блокируется до подключения писателя) */
    fd = open(FIFO_PATH, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    bytes_read = read(fd, buf, sizeof(buf) - 1);
    if (bytes_read == -1) {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }

    buf[bytes_read] = '\0';
    printf("[reader] Получено: \"%s\"\n", buf);

    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return 0;
}
