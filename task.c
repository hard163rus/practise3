/*
 * Задание 3-1: Неименованные каналы pipe()
 * Вариант 1: Родительский процесс передаёт дочернему строку
 * "Hello from parent" через канал. Дочерний читает и выводит её.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int pipefd[2];   /* pipefd[0] - чтение, pipefd[1] - запись */
    pid_t pid;
    const char *msg = "Hello from parent";
    char buf[128];
    ssize_t bytes_read;

    /* Создаём канал */
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    /* Создаём дочерний процесс */
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* --- ДОЧЕРНИЙ ПРОЦЕСС --- */
        /* Закрываем конец записи — он нам не нужен */
        if (close(pipefd[1]) == -1) {
            perror("close write-end (child)");
            exit(EXIT_FAILURE);
        }

        /* Читаем из канала */
        bytes_read = read(pipefd[0], buf, sizeof(buf) - 1);
        if (bytes_read == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        buf[bytes_read] = '\0';  /* Завершаем строку нулём */

        /* Выводим полученное сообщение */
        write(STDOUT_FILENO, buf, (size_t)bytes_read);
        write(STDOUT_FILENO, "\n", 1);

        if (close(pipefd[0]) == -1) {
            perror("close read-end (child)");
            exit(EXIT_FAILURE);
        }

        exit(EXIT_SUCCESS);

    } else {
        /* --- РОДИТЕЛЬСКИЙ ПРОЦЕСС --- */
        /* Закрываем конец чтения — он нам не нужен */
        if (close(pipefd[0]) == -1) {
            perror("close read-end (parent)");
            exit(EXIT_FAILURE);
        }

        /* Пишем строку в канал */
        if (write(pipefd[1], msg, strlen(msg)) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        if (close(pipefd[1]) == -1) {
            perror("close write-end (parent)");
            exit(EXIT_FAILURE);
        }

        /* Ждём завершения дочернего процесса */
        if (wait(NULL) == -1) {
            perror("wait");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}
