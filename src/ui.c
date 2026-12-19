#include <stdio.h>
#include <string.h>
#include "ui.h"
#include "report.h"
#include "validation.h"

#define INPUT_LEN 64
#define MENU_MAX 7

/* Reads one line with fgets and removes the newline.
 * Returns 1 on success, 0 if the input is empty, too long or at EOF. */
static int readLine(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t length = strcspn(buffer, "\n");
    if (buffer[length] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }
    buffer[length] = '\0';
    return length > 0;
}

static StatusCode readInteger(const char *prompt, long min, long max, int *out)
{
    char buffer[INPUT_LEN];
    if (!readLine(prompt, buffer, sizeof buffer)) {
        return ERR_INVALID;
    }
    return parseInteger(buffer, min, max, out);
}

static StatusCode readDate(const char *prompt, Date *out)
{
    char buffer[INPUT_LEN];
    if (!readLine(prompt, buffer, sizeof buffer)) {
        return ERR_INVALID;
    }
    return parseDate(buffer, out);
}

static void printEquipment(const Equipment *e, Date today)
{
    printf("ID %d | %-20s | every %3d days | last %04d-%02d-%02d | %s\n",
           e->id, e->name, e->intervalDays, e->lastService.year,
           e->lastService.month, e->lastService.day,
           statusToText(calculateStatus(e, today)));
}

void printError(StatusCode code)
{
    switch (code) {
    case STATUS_OK:
        printf("Done.\n");
        break;
    case ERR_NULL:
        printf("Error: internal null value.\n");
        break;
    case ERR_INVALID:
        printf("Error: invalid input.\n");
        break;
    case ERR_DUPLICATE:
        printf("Error: that ID already exists.\n");
        break;
    case ERR_NOT_FOUND:
        printf("Error: equipment not found.\n");
        break;
    case ERR_FULL:
        printf("Error: storage is full (%d records).\n", MAX_EQUIPMENT);
        break;
    case ERR_FILE:
        printf("Error: file problem.\n");
        break;
    case ERR_FORMAT:
        printf("Error: file content is invalid.\n");
        break;
    }
}

void printMenu(void)
{
    printf("\n--- Equipment Maintenance Tracker ---\n");
    printf("1. Add equipment\n");
    printf("2. Find equipment by ID\n");
    printf("3. Update last service date\n");
    printf("4. Delete equipment\n");
    printf("5. List all (by next service)\n");
    printf("6. Overdue report\n");
    printf("7. Summary report\n");
    printf("0. Save and exit\n");
}

int readMenuChoice(void)
{
    int choice = 0;
    if (readInteger("Choice: ", 0, MENU_MAX, &choice) != STATUS_OK) {
        return -1;
    }
    return choice;
}

void handleAdd(EquipmentList *list)
{
    Equipment item;
    memset(&item, 0, sizeof item);
    if (readInteger("ID (1000-9999): ", MIN_ID, MAX_ID, &item.id) != STATUS_OK
        || !readLine("Name: ", item.name, sizeof item.name)
        || readInteger("Service interval in days (1-365): ", MIN_INTERVAL_DAYS,
                       MAX_INTERVAL_DAYS, &item.intervalDays) != STATUS_OK
        || readDate("Last service date (YYYY-MM-DD): ",
                    &item.lastService) != STATUS_OK) {
        printError(ERR_INVALID);
        return;
    }
    printError(addEquipment(list, &item));
}

void handleFind(const EquipmentList *list)
{
    int id = 0;
    if (readInteger("ID to find: ", MIN_ID, MAX_ID, &id) != STATUS_OK) {
        printError(ERR_INVALID);
        return;
    }
    int index = findEquipmentById(list, id);
    if (index < 0) {
        printError(ERR_NOT_FOUND);
        return;
    }
    const Equipment *e = &list->items[index];
    printf("Name: %s\nInterval: %d days\nLast service: %04d-%02d-%02d\n",
           e->name, e->intervalDays, e->lastService.year,
           e->lastService.month, e->lastService.day);
}

void handleUpdate(EquipmentList *list)
{
    int id = 0;
    Date date;
    if (readInteger("ID: ", MIN_ID, MAX_ID, &id) != STATUS_OK
        || readDate("New service date (YYYY-MM-DD): ", &date) != STATUS_OK) {
        printError(ERR_INVALID);
        return;
    }
    printError(updateLastService(list, id, date));
}

void handleDelete(EquipmentList *list)
{
    int id = 0;
    if (readInteger("ID to delete: ", MIN_ID, MAX_ID, &id) != STATUS_OK) {
        printError(ERR_INVALID);
        return;
    }
    printError(deleteEquipment(list, id));
}

void handleList(EquipmentList *list, Date today)
{
    if (list->count == 0) {
        printf("No equipment recorded.\n");
        return;
    }
    if (sortByNextService(list) != STATUS_OK) {
        printError(ERR_NULL);
        return;
    }
    for (int i = 0; i < list->count; i++) {
        printEquipment(&list->items[i], today);
    }
}

void handleOverdue(const EquipmentList *list, Date today)
{
    printOverdueReport(stdout, list, today);
}

void handleSummary(const EquipmentList *list, Date today)
{
    printSummaryReport(stdout, list, today);
}
