#include <stdio.h>
#include "event.h"
#include "buffer.h"

int main() {
    Event event;
    Event buffer[MAX_EVENTS];
    Event archive[MAX_EVENTS];
    FILE *archiveFile;
    int messageCount;
    int acceptedCount;
    int rejectedCount;
    int count;
    int archiveCount;
    int duplicateCount;
    int archivedCount;
    int choice;
    int searchNode;
    Event found;

    messageCount = 0;
    acceptedCount = 0;
    rejectedCount = 0;
    count = 0;
    duplicateCount = 0;
    archivedCount = 0;

    printf("Сервис мониторинга API: приём и проверка сообщений.\n");

    archiveFile = fopen(ARCHIVE_FILE, "w");
    if (archiveFile == NULL) {
        printf("Не удалось открыть файл %s\n", ARCHIVE_FILE);
        return 1;
    }
    fclose(archiveFile);

    choice = -1;
    while (choice != 0) {
        printf("\n1 - ввод сообщений\n");
        printf("2 - поиск первой записи узла\n");
        printf("3 - статистика\n");
        printf("0 - выход\n");
        printf("Выберите пункт: ");
        if (scanf("%d", &choice) != 1) {
            choice = 0;
        }
        switch (choice) {
            case 1:
                printf("Вводите сообщения в формате ЧЧ:ММ node checks response.\n");
                printf("Пример: 10:05 3 12 250 (узел 3, 12 проверок, ответ 250 мс).\n");
                printf("Для завершения введите q.\n");
                while (readEvent(&event)) {
                    messageCount++;
                    if (isValidEvent(event)) {
                        acceptedCount++;
                        printf("Сообщение %d: принято -> ", messageCount);
                        printEvent(event);
                        count = addEvent(buffer, count, event);
                        if (shouldArchive(buffer, count)) {
                            archiveCount = removeDuplicates(buffer, count, archive);
                            duplicateCount += count - archiveCount;
                            sortEvents(archive, archiveCount);
                            archiveBuffer(archive, archiveCount);
                            archivedCount += archiveCount;
                            count = 0;
                        }
                    } else {
                        rejectedCount++;
                        printf("Сообщение %d: отклонено -> ", messageCount);
                        printEvent(event);
                    }
                }
                skipLine();
                if (count > 0) {
                    archiveCount = removeDuplicates(buffer, count, archive);
                    duplicateCount += count - archiveCount;
                    sortEvents(archive, archiveCount);
                    archiveBuffer(archive, archiveCount);
                    archivedCount += archiveCount;
                    count = 0;
                }
                break;
            case 2:
                printf("Введите номер узла для поиска: ");
                if (scanf("%d", &searchNode) == 1) {
                    if (findFirstByNode(ARCHIVE_FILE, searchNode, &found)) {
                        printf("Первая запись узла %d: ", searchNode);
                        printEvent(found);
                    } else {
                        printf("Записей узла %d в архиве нет\n", searchNode);
                    }
                }
                break;
            case 3:
                printf("Всего сообщений: %d, принято: %d, отклонено: %d, дубликатов: %d, в архив: %d\n",
                       messageCount, acceptedCount, rejectedCount, duplicateCount, archivedCount);
                break;
            case 0:
                printf("Работа завершена. Архив сохранён в файл %s\n", ARCHIVE_FILE);
                break;
            default:
                printf("Нет такого пункта меню\n");
                break;
        }
    }

    return 0;
}
