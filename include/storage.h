#ifndef STORAGE_H
#define STORAGE_H

#include "equipment.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Writes all records to a text file, one per line: id|name|interval|date.
 * Returns STATUS_OK, ERR_NULL or ERR_FILE. */
StatusCode saveToFile(const char *path, const EquipmentList *list);

/* Replaces the list with the records in the file.
 * Returns STATUS_OK, ERR_NULL, ERR_FILE or ERR_FORMAT.
 * On failure the list is left empty. */
StatusCode loadFromFile(const char *path, EquipmentList *list);

#ifdef __cplusplus
}
#endif

#endif
