#include "report.h"

int countByStatus(const EquipmentList *list, Date today, MaintStatus status)
{
    if (list == NULL) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < list->count; i++) {
        if (calculateStatus(&list->items[i], today) == status) {
            total++;
        }
    }
    return total;
}

StatusCode printOverdueReport(FILE *out, const EquipmentList *list, Date today)
{
    if (out == NULL || list == NULL) {
        return ERR_NULL;
    }
    fprintf(out, "=== OVERDUE EQUIPMENT ===\n");
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        const Equipment *e = &list->items[i];
        if (calculateStatus(e, today) == MAINT_OVERDUE) {
            long daysLate = dateToDays(today) - nextServiceDay(e);
            fprintf(out, "ID %d  %-20s  %ld day(s) overdue\n",
                    e->id, e->name, daysLate);
            found++;
        }
    }
    if (found == 0) {
        fprintf(out, "No equipment is overdue.\n");
    }
    return STATUS_OK;
}

StatusCode printSummaryReport(FILE *out, const EquipmentList *list, Date today)
{
    if (out == NULL || list == NULL) {
        return ERR_NULL;
    }
    fprintf(out, "=== SUMMARY ===\n");
    fprintf(out, "Total equipment : %d\n", list->count);
    fprintf(out, "OK              : %d\n",
            countByStatus(list, today, MAINT_OK));
    fprintf(out, "Due soon        : %d\n",
            countByStatus(list, today, MAINT_DUE_SOON));
    fprintf(out, "Overdue         : %d\n",
            countByStatus(list, today, MAINT_OVERDUE));
    return STATUS_OK;
}
