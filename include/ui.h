#ifndef UI_H
#define UI_H

#include "equipment.h"

#define MENU_EXIT 0
#define MENU_ADD 1
#define MENU_FIND 2
#define MENU_UPDATE 3
#define MENU_DELETE 4
#define MENU_LIST 5
#define MENU_OVERDUE 6
#define MENU_SUMMARY 7

void printMenu(void);

/* Reads a menu choice. Returns the choice, or -1 if the input is invalid. */
int readMenuChoice(void);

/* Each handler runs one menu action and prints success or an error. */
void handleAdd(EquipmentList *list);
void handleFind(const EquipmentList *list);
void handleUpdate(EquipmentList *list);
void handleDelete(EquipmentList *list);
void handleList(EquipmentList *list, Date today);
void handleOverdue(const EquipmentList *list, Date today);
void handleSummary(const EquipmentList *list, Date today);

/* Prints a message for a status code. */
void printError(StatusCode code);

#endif
