// Меню и ввод сообщений

#include <stdio.h>
#include "event.h"
#include "buffer.h"
#include "archive.h"

void removeNewline(char line[]);
int readLine(char line[]);
void inputFromKeyboard(Monitor *monitor);
void inputFromFile(Monitor *monitor);
void searchNode();
void printStatistics(Monitor monitor);

// показывает меню и выполняет выбранные пункты
int main() {
    Monitor monitor;
    char line[LINE_LENGTH];
    int choice;
    int running;

    printf("Сервис мониторинга API: приём, проверка и архивация сообщений.\n");
    if (!clearArchive()) {
        printf("Не удалось создать файл %s\n", ARCHIVE_FILE);
        return 1;
    }

    initMonitor(&monitor);
    running = 1;
    while (running) {
        printf("\n1 - ввести сообщения с клавиатуры\n");
        printf("2 - загрузить сообщения из файла\n");
        printf("3 - найти первую запись узла\n");
        printf("4 - показать статистику\n");
        printf("0 - выход\n");
        printf("Выберите пункт: ");

        if (!readLine(line)) {
            choice = 0;
        } else if (sscanf(line, "%d", &choice) != 1) {
            choice = -1;
        }

        switch (choice) {
            case 1:
                inputFromKeyboard(&monitor);
                break;
            case 2:
                inputFromFile(&monitor);
                break;
            case 3:
                searchNode();
                break;
            case 4:
                printStatistics(monitor);
                break;
            case 0:
                running = 0;
                break;
            default:
                printf("Нет такого пункта меню, введите 0–4\n");
                break;
        }
    }

    printStatistics(monitor);
    printf("Работа завершена. Архив сохранён в %s\n", ARCHIVE_FILE);
    return 0;
}

// убирает перевод строки в конце строки
void removeNewline(char line[]) {
    int i;

    i = 0;
    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r') {
        i++;
    }
    line[i] = '\0';
}

// читает строку с клавиатуры
int readLine(char line[]) {
    if (fgets(line, LINE_LENGTH, stdin) == NULL) {
        return 0;
    }
    removeNewline(line);
    return 1;
}

// читает сообщения с клавиатуры до q
void inputFromKeyboard(Monitor *monitor) {
    char line[LINE_LENGTH];

    printf("Формат сообщения: ЧЧ:ММ node checks response.\n");
    printf("Пример: 10:05 3 12 250 (узел 3, 12 проверок, ответ 250 мс).\n");
    printf("Для окончания введите q.\n");
    while (readLine(line) && line[0] != 'q') {
        if (line[0] != '\0') {
            processMessage(monitor, line);
        }
    }

    if (monitor->count > 0) {
        archiveBuffer(monitor);
    }
}

// читает сообщения из файла
void inputFromFile(Monitor *monitor) {
    FILE *file;
    char line[LINE_LENGTH];
    char fileName[LINE_LENGTH];

    printf("Введите имя файла: ");
    if (!readLine(line)) {
        return;
    }
    if (sscanf(line, "%s", fileName) != 1) {
        printf("Имя файла не указано.\n");
        return;
    }

    file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Не удалось открыть файл %s\n", fileName);
        return;
    }

    while (fgets(line, LINE_LENGTH, file) != NULL) {
        removeNewline(line);
        if (line[0] != '\0') {
            processMessage(monitor, line);
        }
    }
    fclose(file);

    if (monitor->count > 0) {
        archiveBuffer(monitor);
    }
}

// спрашивает номер узла и выводит его первую запись
void searchNode() {
    char line[LINE_LENGTH];
    int node;
    Event found;

    printf("Введите номер узла для поиска: ");
    if (!readLine(line)) {
        return;
    }
    if (sscanf(line, "%d", &node) != 1) {
        printf("Введите номер узла целым числом.\n");
        return;
    }

    if (findFirstByNode(node, &found)) {
        printf("Первая запись узла %d: ", node);
        printEvent(stdout, found);
    } else {
        printf("Записей узла %d в архиве нет\n", node);
    }
}

// выводит статистику
void printStatistics(Monitor monitor) {
    printf("Получено: %d, принято: %d, отклонено: %d, "
           "отброшено как дубликаты: %d, записано в архив: %d\n",
           monitor.received, monitor.accepted, monitor.rejected,
           monitor.duplicates, monitor.archived);
}
