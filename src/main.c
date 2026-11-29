#include <stdio.h>
#include "event.h"

int main() {
    Event event;
    int messageCount;
    int acceptedCount;
    int rejectedCount;

    messageCount = 0;
    acceptedCount = 0;
    rejectedCount = 0;

    printf("Сервис мониторинга API: приём и проверка сообщений.\n");
    printf("Вводите сообщения в формате ЧЧ:ММ node checks response.\n");
    printf("Пример: 10:05 3 12 250 (узел 3, 12 проверок, ответ 250 мс).\n");
    printf("Для завершения введите q.\n");

    while (readEvent(&event)) {
        messageCount++;
        if (isValidEvent(event)) {
            acceptedCount++;
            printf("Сообщение %d: принято -> ", messageCount);
        } else {
            rejectedCount++;
            printf("Сообщение %d: отклонено -> ", messageCount);
        }
        printEvent(event);
    }

    printf("\nВсего сообщений: %d, принято: %d, отклонено: %d\n",
           messageCount, acceptedCount, rejectedCount);

    return 0;
}
