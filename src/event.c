// Разбор, проверка и вывод записей

#include "event.h"

// разбирает строку в запись
int parseEvent(char line[], Event *event) {
    int fieldsRead;

    fieldsRead = sscanf(line, "%d:%d %d %d %d",
                        &event->hour, &event->minute, &event->node,
                        &event->checks, &event->response);
    return fieldsRead == EVENT_FIELD_COUNT;
}

// проверяет поля записи и возвращает код ошибки
int checkEvent(Event event) {
    if (event.hour < HOUR_MIN || event.hour > HOUR_MAX) {
        return ERROR_HOUR;
    }
    if (event.minute < MINUTE_MIN || event.minute > MINUTE_MAX) {
        return ERROR_MINUTE;
    }
    if (event.node < NODE_MIN || event.node > NODE_MAX) {
        return ERROR_NODE;
    }
    if (event.checks < CHECKS_MIN || event.checks > CHECKS_MAX) {
        return ERROR_CHECKS;
    }
    if (event.response < RESPONSE_MIN || event.response > RESPONSE_MAX) {
        return ERROR_RESPONSE;
    }
    return ERROR_NONE;
}

// печатает причину отклонения по коду ошибки
void printReason(int code) {
    switch (code) {
        case ERROR_HOUR:
            printf("час вне диапазона %d..%d", HOUR_MIN, HOUR_MAX);
            break;
        case ERROR_MINUTE:
            printf("минута вне диапазона %d..%d", MINUTE_MIN, MINUTE_MAX);
            break;
        case ERROR_NODE:
            printf("узел вне диапазона %d..%d", NODE_MIN, NODE_MAX);
            break;
        case ERROR_CHECKS:
            printf("число проверок вне диапазона %d..%d", CHECKS_MIN, CHECKS_MAX);
            break;
        case ERROR_RESPONSE:
            printf("ответ вне диапазона %d..%d", RESPONSE_MIN, RESPONSE_MAX);
            break;
        case ERROR_FORMAT:
            printf("неверный формат строки");
            break;
        default:
            printf("неизвестная ошибка");
            break;
    }
}

// выводит запись на экран или в файл
void printEvent(FILE *stream, Event event) {
    fprintf(stream, "%02d:%02d %d %d %d\n",
            event.hour, event.minute, event.node, event.checks, event.response);
}
