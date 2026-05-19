/*
 * Задание 3-2: Именованные каналы FIFO — ЗАПИСЫВАЮЩИЙ процесс
 * Вариант 1: Создаёт myfifo и пишет в него строку.
 *
 * Компиляция: gcc -Wall -Wextra -o writer writer.c
 * Запуск:     ./writer
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_PATH "./myfifo"

int main(void) {
    int fd;
    const char *msg = "Hello through FIFO";

    /* Создаём именованный канал (если уже существует — игнорируем EEXIST) */
    if (mkfifo(FIFO_PATH, 0666) == -1) {
        perror("mkfifo");
        /* Продолжаем — возможно, FIFO уже существует */
    }

    printf("[writer] FIFO '%s' создан. Открываю для записи...\n", FIFO_PATH);

    /* Открываем FIFO для записи (блокируется до подключения читателя) */
    fd = open(FIFO_PATH, O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    printf("[writer] Пишу: \"%s\"\n", msg);

    if (write(fd, msg, strlen(msg)) == -1) {
        perror("write");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    /* Удаляем FIFO после использования */
    if (unlink(FIFO_PATH) == -1) {
        perror("unlink");
        exit(EXIT_FAILURE);
    }

    printf("[writer] Готово. FIFO удалён.\n");
    return 0;
}
