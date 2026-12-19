#include <stdio.h>
#include <time.h>
#include "report.h"
#include "storage.h"
#include "ui.h"

#define DEFAULT_DATA_FILE "data/equipment.txt"
#define TM_YEAR_BASE 1900

static Date getToday(void)
{
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    Date today = {MIN_YEAR, 1, 1};
    if (local != NULL) {
        today.year = local->tm_year + TM_YEAR_BASE;
        today.month = local->tm_mon + 1;
        today.day = local->tm_mday;
    }
    return today;
}

int main(int argc, char *argv[])
{
    const char *path = (argc > 1) ? argv[1] : DEFAULT_DATA_FILE;
    EquipmentList list;
    initList(&list);

    StatusCode loaded = loadFromFile(path, &list);
    if (loaded == ERR_FILE) {
        printf("No data file at '%s'. Starting with an empty list.\n", path);
    } else if (loaded != STATUS_OK) {
        printf("Could not load '%s'.\n", path);
        printError(loaded);
        return 1;
    }

    Date today = getToday();
    int choice = -1;
    while (choice != MENU_EXIT) {
        printMenu();
        choice = readMenuChoice();
        switch (choice) {
        case MENU_ADD:
            handleAdd(&list);
            break;
        case MENU_FIND:
            handleFind(&list);
            break;
        case MENU_UPDATE:
            handleUpdate(&list);
            break;
        case MENU_DELETE:
            handleDelete(&list);
            break;
        case MENU_LIST:
            handleList(&list, today);
            break;
        case MENU_OVERDUE:
            handleOverdue(&list, today);
            break;
        case MENU_SUMMARY:
            handleSummary(&list, today);
            break;
        case MENU_EXIT:
            break;
        default:
            printf("Invalid menu choice.\n");
            if (feof(stdin)) {
                choice = MENU_EXIT;
            }
            break;
        }
    }

    StatusCode saved = saveToFile(path, &list);
    if (saved != STATUS_OK) {
        printError(saved);
        return 1;
    }
    printf("Data saved to '%s'. Goodbye.\n", path);
    return 0;
}
