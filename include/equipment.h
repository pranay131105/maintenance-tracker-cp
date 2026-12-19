#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_EQUIPMENT 100
#define NAME_LEN 50
#define MIN_ID 1000
#define MAX_ID 9999
#define MIN_INTERVAL_DAYS 1
#define MAX_INTERVAL_DAYS 365
#define MIN_YEAR 2000
#define MAX_YEAR 2100
#define DUE_SOON_DAYS 7

typedef enum {
    STATUS_OK = 0,
    ERR_NULL,
    ERR_INVALID,
    ERR_DUPLICATE,
    ERR_NOT_FOUND,
    ERR_FULL,
    ERR_FILE,
    ERR_FORMAT
} StatusCode;

typedef enum {
    MAINT_OK = 0,
    MAINT_DUE_SOON,
    MAINT_OVERDUE
} MaintStatus;

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    int id;
    char name[NAME_LEN];
    int intervalDays;
    Date lastService;
} Equipment;

typedef struct {
    Equipment items[MAX_EQUIPMENT];
    int count;
} EquipmentList;

/* Empties the list. */
void initList(EquipmentList *list);

/* Adds a validated record. Returns STATUS_OK, ERR_NULL, ERR_INVALID,
 * ERR_DUPLICATE or ERR_FULL. */
StatusCode addEquipment(EquipmentList *list, const Equipment *item);

/* Returns the index of the record with this ID, or -1 if not found. */
int findEquipmentById(const EquipmentList *list, int id);

/* Sets a new last-service date. Returns STATUS_OK, ERR_NULL,
 * ERR_INVALID or ERR_NOT_FOUND. */
StatusCode updateLastService(EquipmentList *list, int id, Date newDate);

/* Removes a record. Returns STATUS_OK, ERR_NULL or ERR_NOT_FOUND. */
StatusCode deleteEquipment(EquipmentList *list, int id);

/* Converts a date to a day number (days since 1970-01-01). */
long dateToDays(Date date);

/* Day number on which the next service is due. */
long nextServiceDay(const Equipment *item);

/* Returns MAINT_OVERDUE if today is after the due day,
 * MAINT_DUE_SOON if due within DUE_SOON_DAYS (including the due day),
 * otherwise MAINT_OK. */
MaintStatus calculateStatus(const Equipment *item, Date today);

/* Sorts by next service day, earliest first (ties by ID). */
StatusCode sortByNextService(EquipmentList *list);

/* Text for a status value. */
const char *statusToText(MaintStatus status);

#ifdef __cplusplus
}
#endif

#endif
