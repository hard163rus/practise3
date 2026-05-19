### Задание 3-1: Неименованный канал

```bash
cd task3_1
gcc -Wall -Wextra -o task task.c
./task
# Ожидаемый вывод:
# Hello from parent
```

---

### Задание 3-2: Именованный канал FIFO

Нужно **два терминала WSL** (или два таба).

**Терминал 1 — reader (запустить первым):**
```bash
cd task3_2
gcc -Wall -Wextra -o reader reader.c
gcc -Wall -Wextra -o writer writer.c
./reader
# Зависнет в ожидании writer'а — это нормально
```

**Терминал 2 — writer:**
```bash
cd task3_2
./writer
```

**Ожидаемый вывод в терминале 1 (reader):**
```
[reader] Открываю FIFO './myfifo' для чтения (жду writer'а)...
[reader] Получено: "Hello through FIFO"
```

**Ожидаемый вывод в терминале 2 (writer):**
```
[writer] FIFO './myfifo' создан. Открываю для записи...
[writer] Пишу: "Hello through FIFO"
[writer] Готово. FIFO удалён.
```

---

### Задание 3-3: TCP-сокеты

Нужно **два терминала WSL**.

**Терминал 1 — server (запустить первым):**
```bash
cd task3_3
gcc -Wall -Wextra -o server server.c
gcc -Wall -Wextra -o client client.c
./server
# [server] Слушаю порт 8888...
```

**Терминал 2 — client:**
```bash
cd task3_3
./client
```

**Ожидаемый вывод server:**
```
[server] Слушаю порт 8888...
[server] Подключился клиент: 127.0.0.1:XXXXX
[server] Отправлено: "Hello from server"
```

**Ожидаемый вывод client:**
```
[client] Подключился к 127.0.0.1:8888
[client] Получено: "Hello from server"
```

---

### Задание 3-4: Диагностика сети

```bash
cd task3_4

# Запустить HTTP-сервер (оставить работать)
python3 -m http.server 8080
```

Во втором терминале:
```bash
# Проверить порт
ss -tuln | grep 8080

# Дополнительно:
curl -v http://localhost:8080
nc -zv localhost 8080
```

Вернуться в первый терминал и нажать **Ctrl+C** для остановки сервера.

```bash
# Убедиться, что порт закрыт:
ss -tuln | grep 8080
# (пустой вывод)
```