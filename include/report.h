#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>
#include "equipment.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Counts records with the given status on the given day. */
int countByStatus(const EquipmentList *list, Date today, MaintStatus status);

/* Prints overdue equipment. Returns STATUS_OK or ERR_NULL. */
StatusCode printOverdueReport(FILE *out, const EquipmentList *list, Date today);

/* Prints totals for each status. Returns STATUS_OK or ERR_NULL. */
StatusCode printSummaryReport(FILE *out, const EquipmentList *list, Date today);

#ifdef __cplusplus
}
#endif

#endif
