#include <stdlib.h>
#include <string.h>
#include "equipment.h"
#include "validation.h"

#define DAYS_PER_YEAR 365
#define DAYS_PER_ERA 146097
#define YEARS_PER_ERA 400
#define DAYS_TO_EPOCH 719468

void initList(EquipmentList *list)
{
    if (list != NULL) {
        list->count = 0;
    }
}

StatusCode addEquipment(EquipmentList *list, const Equipment *item)
{
    if (list == NULL || item == NULL) {
        return ERR_NULL;
    }
    StatusCode check = validateEquipment(item);
    if (check != STATUS_OK) {
        return check;
    }
    if (findEquipmentById(list, item->id) != -1) {
        return ERR_DUPLICATE;
    }
    if (list->count >= MAX_EQUIPMENT) {
        return ERR_FULL;
    }
    list->items[list->count] = *item;
    list->count++;
    return STATUS_OK;
}

int findEquipmentById(const EquipmentList *list, int id)
{
    if (list == NULL) {
        return -1;
    }
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

StatusCode updateLastService(EquipmentList *list, int id, Date newDate)
{
    if (list == NULL) {
        return ERR_NULL;
    }
    if (!validateDate(newDate)) {
        return ERR_INVALID;
    }
    int index = findEquipmentById(list, id);
    if (index < 0) {
        return ERR_NOT_FOUND;
    }
    list->items[index].lastService = newDate;
    return STATUS_OK;
}

StatusCode deleteEquipment(EquipmentList *list, int id)
{
    if (list == NULL) {
        return ERR_NULL;
    }
    int index = findEquipmentById(list, id);
    if (index < 0) {
        return ERR_NOT_FOUND;
    }
    for (int i = index; i < list->count - 1; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    return STATUS_OK;
}

/* Days-from-civil algorithm: counts days since 1970-01-01. */
long dateToDays(Date date)
{
    long year = date.year;
    if (date.month <= 2) {
        year--;
    }
    long era = year / YEARS_PER_ERA;
    long yearOfEra = year - era * YEARS_PER_ERA;
    long monthShift = (date.month > 2) ? (date.month - 3) : (date.month + 9);
    long dayOfYear = (153 * monthShift + 2) / 5 + date.day - 1;
    long dayOfEra = yearOfEra * DAYS_PER_YEAR + yearOfEra / 4
                    - yearOfEra / 100 + dayOfYear;
    return era * DAYS_PER_ERA + dayOfEra - DAYS_TO_EPOCH;
}

long nextServiceDay(const Equipment *item)
{
    if (item == NULL) {
        return 0;
    }
    return dateToDays(item->lastService) + item->intervalDays;
}

MaintStatus calculateStatus(const Equipment *item, Date today)
{
    if (item == NULL) {
        return MAINT_OK;
    }
    long remaining = nextServiceDay(item) - dateToDays(today);
    if (remaining < 0) {
        return MAINT_OVERDUE;
    }
    if (remaining <= DUE_SOON_DAYS) {
        return MAINT_DUE_SOON;
    }
    return MAINT_OK;
}

static int compareByNextService(const void *a, const void *b)
{
    const Equipment *left = (const Equipment *)a;
    const Equipment *right = (const Equipment *)b;
    long leftDay = nextServiceDay(left);
    long rightDay = nextServiceDay(right);
    if (leftDay != rightDay) {
        return (leftDay < rightDay) ? -1 : 1;
    }
    return (left->id < right->id) ? -1 : (left->id > right->id);
}

StatusCode sortByNextService(EquipmentList *list)
{
    if (list == NULL) {
        return ERR_NULL;
    }
    qsort(list->items, (size_t)list->count, sizeof(Equipment),
          compareByNextService);
    return STATUS_OK;
}

const char *statusToText(MaintStatus status)
{
    switch (status) {
    case MAINT_OK:
        return "OK";
    case MAINT_DUE_SOON:
        return "DUE SOON";
    case MAINT_OVERDUE:
        return "OVERDUE";
    }
    return "UNKNOWN";
}
