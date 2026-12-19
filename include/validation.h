#ifndef VALIDATION_H
#define VALIDATION_H

#include "equipment.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Each validate function returns 1 when valid and 0 when invalid. */
int validateId(int id);
int validateName(const char *name);
int validateInterval(int days);
int validateDate(Date date);

/* Returns STATUS_OK or ERR_NULL / ERR_INVALID. */
StatusCode validateEquipment(const Equipment *item);

/* Converts text to an integer within [min, max]. Rejects empty text,
 * letters and overflow. Returns STATUS_OK, ERR_NULL or ERR_INVALID. */
StatusCode parseInteger(const char *text, long min, long max, int *out);

/* Converts "YYYY-MM-DD" to a valid Date.
 * Returns STATUS_OK, ERR_NULL or ERR_INVALID. */
StatusCode parseDate(const char *text, Date *out);

#ifdef __cplusplus
}
#endif

#endif
