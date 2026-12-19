#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "validation.h"

#define FEB 2
#define MONTHS_PER_YEAR 12
#define FEB_LEAP_DAYS 29
#define DATE_TEXT_LEN 10

static int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int daysInMonth(int year, int month)
{
    static const int DAYS[MONTHS_PER_YEAR] = {31, 28, 31, 30, 31, 30,
                                              31, 31, 30, 31, 30, 31};
    if (month == FEB && isLeapYear(year)) {
        return FEB_LEAP_DAYS;
    }
    return DAYS[month - 1];
}

int validateId(int id)
{
    return id >= MIN_ID && id <= MAX_ID;
}

int validateName(const char *name)
{
    if (name == NULL) {
        return 0;
    }
    size_t length = strlen(name);
    if (length == 0 || length >= NAME_LEN) {
        return 0;
    }
    int hasVisible = 0;
    for (size_t i = 0; i < length; i++) {
        if (name[i] == '|' || name[i] == '\n' || name[i] == '\r') {
            return 0;
        }
        if (name[i] != ' ') {
            hasVisible = 1;
        }
    }
    return hasVisible;
}

int validateInterval(int days)
{
    return days >= MIN_INTERVAL_DAYS && days <= MAX_INTERVAL_DAYS;
}

int validateDate(Date date)
{
    if (date.year < MIN_YEAR || date.year > MAX_YEAR) {
        return 0;
    }
    if (date.month < 1 || date.month > MONTHS_PER_YEAR) {
        return 0;
    }
    return date.day >= 1 && date.day <= daysInMonth(date.year, date.month);
}

StatusCode validateEquipment(const Equipment *item)
{
    if (item == NULL) {
        return ERR_NULL;
    }
    if (!validateId(item->id) || !validateName(item->name)
        || !validateInterval(item->intervalDays)
        || !validateDate(item->lastService)) {
        return ERR_INVALID;
    }
    return STATUS_OK;
}

StatusCode parseInteger(const char *text, long min, long max, int *out)
{
    if (text == NULL || out == NULL) {
        return ERR_NULL;
    }
    if (text[0] == '\0') {
        return ERR_INVALID;
    }
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') {
        return ERR_INVALID;
    }
    if (value < min || value > max) {
        return ERR_INVALID;
    }
    *out = (int)value;
    return STATUS_OK;
}

StatusCode parseDate(const char *text, Date *out)
{
    if (text == NULL || out == NULL) {
        return ERR_NULL;
    }
    if (strlen(text) != DATE_TEXT_LEN || text[4] != '-' || text[7] != '-') {
        return ERR_INVALID;
    }
    char yearText[5] = {text[0], text[1], text[2], text[3], '\0'};
    char monthText[3] = {text[5], text[6], '\0'};
    char dayText[3] = {text[8], text[9], '\0'};
    Date parsed;
    if (parseInteger(yearText, MIN_YEAR, MAX_YEAR, &parsed.year) != STATUS_OK
        || parseInteger(monthText, 1, MONTHS_PER_YEAR, &parsed.month) != STATUS_OK
        || parseInteger(dayText, 1, 31, &parsed.day) != STATUS_OK) {
        return ERR_INVALID;
    }
    if (!validateDate(parsed)) {
        return ERR_INVALID;
    }
    *out = parsed;
    return STATUS_OK;
}
