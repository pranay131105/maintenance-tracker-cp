#include <stdio.h>
#include <string.h>
#include "storage.h"
#include "validation.h"

#define LINE_LEN 128

StatusCode saveToFile(const char *path, const EquipmentList *list)
{
    if (path == NULL || list == NULL) {
        return ERR_NULL;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return ERR_FILE;
    }
    StatusCode result = STATUS_OK;
    for (int i = 0; i < list->count; i++) {
        const Equipment *e = &list->items[i];
        if (fprintf(file, "%d|%s|%d|%04d-%02d-%02d\n", e->id, e->name,
                    e->intervalDays, e->lastService.year,
                    e->lastService.month, e->lastService.day) < 0) {
            result = ERR_FILE;
            break;
        }
    }
    if (fclose(file) != 0) {
        result = ERR_FILE;
    }
    return result;
}

static StatusCode parseLine(char *line, Equipment *out)
{
    char *fields[4];
    int found = 0;
    char *cursor = line;
    while (found < 4) {
        fields[found++] = cursor;
        char *bar = strchr(cursor, '|');
        if (bar == NULL) {
            break;
        }
        *bar = '\0';
        cursor = bar + 1;
    }
    if (found != 4) {
        return ERR_FORMAT;
    }
    fields[3][strcspn(fields[3], "\r\n")] = '\0';
    if (strlen(fields[1]) >= NAME_LEN) {
        return ERR_FORMAT;
    }
    if (parseInteger(fields[0], MIN_ID, MAX_ID, &out->id) != STATUS_OK
        || parseInteger(fields[2], MIN_INTERVAL_DAYS, MAX_INTERVAL_DAYS,
                        &out->intervalDays) != STATUS_OK
        || parseDate(fields[3], &out->lastService) != STATUS_OK) {
        return ERR_FORMAT;
    }
    strcpy(out->name, fields[1]);
    return STATUS_OK;
}

StatusCode loadFromFile(const char *path, EquipmentList *list)
{
    if (path == NULL || list == NULL) {
        return ERR_NULL;
    }
    initList(list);
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return ERR_FILE;
    }
    char line[LINE_LEN];
    StatusCode result = STATUS_OK;
    while (fgets(line, sizeof line, file) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(file)) {
            result = ERR_FORMAT;
            break;
        }
        Equipment item;
        if (parseLine(line, &item) != STATUS_OK
            || addEquipment(list, &item) != STATUS_OK) {
            result = ERR_FORMAT;
            break;
        }
    }
    if (ferror(file)) {
        result = ERR_FILE;
    }
    fclose(file);
    if (result != STATUS_OK) {
        initList(list);
    }
    return result;
}
