# Detailed Software Design

## 6. Software Architecture
| Layer | Module |
|---|---|
| User interface | `main.c`, `ui.c` |
| Business logic / data management | `equipment.c` |
| Validation | `validation.c` |
| File storage | `storage.c` |
| Report generation | `report.c` |

No extra layers were added. See `architecture.png`.

## 7. Module Design
| Module | Source / Header | Purpose | Depends on | Returns |
|---|---|---|---|---|
| Main | `main.c` | Initialise, load, menu loop, save, exit | storage, ui, report | exit code 0 / 1 |
| UI | `ui.c` / `ui.h` | Menu, safe input with `fgets`, handlers | equipment, validation, report | `StatusCode` printed as messages |
| Equipment | `equipment.c` / `equipment.h` | Record operations and status | validation | `StatusCode`, `MaintStatus` |
| Validation | `validation.c` / `validation.h` | Field checks, parsing | equipment.h (types only) | 1/0 or `StatusCode` |
| Storage | `storage.c` / `storage.h` | Save/load file | equipment, validation | `StatusCode` |
| Report | `report.c` / `report.h` | Counts and reports | equipment | `StatusCode`, counts |

`main.c` only: initialises, loads data, shows the menu, calls other modules, saves, and ends.

## 8. Data Design

### Constants
| Name | Value | Meaning |
|---|---|---|
| `MAX_EQUIPMENT` | 100 | Maximum records |
| `NAME_LEN` | 50 | Name buffer size (49 characters + `\0`) |
| `MIN_ID` / `MAX_ID` | 1000 / 9999 | Valid ID range |
| `MIN_INTERVAL_DAYS` / `MAX_INTERVAL_DAYS` | 1 / 365 | Valid interval |
| `MIN_YEAR` / `MAX_YEAR` | 2000 / 2100 | Valid year range |
| `DUE_SOON_DAYS` | 7 | "Due soon" window |

### Enumerations
- `StatusCode`: `STATUS_OK, ERR_NULL, ERR_INVALID, ERR_DUPLICATE, ERR_NOT_FOUND, ERR_FULL, ERR_FILE, ERR_FORMAT`
- `MaintStatus`: `MAINT_OK, MAINT_DUE_SOON, MAINT_OVERDUE`

### Structures
- `Date { int year, month, day; }`
- `Equipment { int id; char name[NAME_LEN]; int intervalDays; Date lastService; }`
- `EquipmentList { Equipment items[MAX_EQUIPMENT]; int count; }`

Relationship: an `EquipmentList` contains up to 100 `Equipment` records; each has one `Date`. IDs are unique.

### Data Dictionary
| Item | C type | Valid range / size | Description | Validation rule |
|---|---|---|---|---|
| `id` | `int` | 1000-9999 | Unique equipment ID | `validateId`; no duplicates |
| `name` | `char[50]` | 1-49 chars | Equipment name | Not empty, not only spaces, no `|`, no newline |
| `intervalDays` | `int` | 1-365 | Days between services | `validateInterval` |
| `lastService.year` | `int` | 2000-2100 | Year | `validateDate` |
| `lastService.month` | `int` | 1-12 | Month | `validateDate` |
| `lastService.day` | `int` | 1-days in month | Day (leap years handled) | `validateDate` |
| `count` | `int` | 0-100 | Records in list | Never above `MAX_EQUIPMENT` |

## 9. Function Design

### validation.c
| Function | Purpose | Input | Returns | Errors |
|---|---|---|---|---|
| `int validateId(int id)` | ID in range | id | 1 valid, 0 invalid | out of range |
| `int validateName(const char *name)` | Name rules | name | 1 / 0 | NULL, empty, spaces only, too long, `|` |
| `int validateInterval(int days)` | Interval in range | days | 1 / 0 | out of range |
| `int validateDate(Date d)` | Real calendar date | d | 1 / 0 | bad year, month, day |
| `StatusCode validateEquipment(const Equipment *e)` | All fields | e | `STATUS_OK`, `ERR_NULL`, `ERR_INVALID` | any invalid field |
| `StatusCode parseInteger(const char *t, long min, long max, int *out)` | Safe text to int | text, range | `STATUS_OK`, `ERR_NULL`, `ERR_INVALID` | empty, letters, overflow, range |
| `StatusCode parseDate(const char *t, Date *out)` | "YYYY-MM-DD" to Date | text | same | wrong format, impossible date |

### equipment.c
| Function | Purpose | Pre / Post-conditions | Returns |
|---|---|---|---|
| `void initList(EquipmentList *l)` | Empty list | Post: `count == 0` | - |
| `StatusCode addEquipment(EquipmentList *l, const Equipment *e)` | Add record | Pre: valid pointers. Post: count + 1 on success | `STATUS_OK`, `ERR_NULL`, `ERR_INVALID`, `ERR_DUPLICATE`, `ERR_FULL` |
| `int findEquipmentById(const EquipmentList *l, int id)` | Search | - | index or -1 |
| `StatusCode updateLastService(EquipmentList *l, int id, Date d)` | Change date | Pre: ID exists | `STATUS_OK`, `ERR_NULL`, `ERR_INVALID`, `ERR_NOT_FOUND` |
| `StatusCode deleteEquipment(EquipmentList *l, int id)` | Remove and shift | Post: count - 1 | `STATUS_OK`, `ERR_NULL`, `ERR_NOT_FOUND` |
| `long dateToDays(Date d)` | Day number since 1970-01-01 | Pre: valid date | day number |
| `long nextServiceDay(const Equipment *e)` | Due day number | - | last + interval |
| `MaintStatus calculateStatus(const Equipment *e, Date today)` | Status | - | OVERDUE if today > due; DUE_SOON if 0-7 days left; else OK |
| `StatusCode sortByNextService(EquipmentList *l)` | Sort | Post: earliest due first | `STATUS_OK`, `ERR_NULL` |
| `const char *statusToText(MaintStatus s)` | Text for status | - | string |

### storage.c
| Function | Purpose | Returns |
|---|---|---|
| `StatusCode saveToFile(const char *path, const EquipmentList *l)` | Write all records | `STATUS_OK`, `ERR_NULL`, `ERR_FILE` |
| `StatusCode loadFromFile(const char *path, EquipmentList *l)` | Read and validate records; list empty on failure | `STATUS_OK`, `ERR_NULL`, `ERR_FILE`, `ERR_FORMAT` |

### report.c
| Function | Purpose | Returns |
|---|---|---|
| `int countByStatus(const EquipmentList *l, Date today, MaintStatus s)` | Count records with a status | count |
| `StatusCode printOverdueReport(FILE *out, const EquipmentList *l, Date today)` | Overdue list with days late | `STATUS_OK`, `ERR_NULL` |
| `StatusCode printSummaryReport(FILE *out, const EquipmentList *l, Date today)` | Totals by status | `STATUS_OK`, `ERR_NULL` |

### ui.c
`printMenu`, `readMenuChoice`, `handleAdd`, `handleFind`, `handleUpdate`, `handleDelete`, `handleList`, `handleOverdue`, `handleSummary`, `printError`. Each handler reads input with `fgets`, validates it, calls one module function, and prints the result.

## 10. Input-Validation Plan
| Input | Rule |
|---|---|
| Menu choice | Integer 0-7; anything else prints "Invalid menu choice" |
| Equipment ID | Integer 1000-9999; not a duplicate when adding |
| Name | 1-49 chars; not empty or spaces only; no `|` |
| Interval | Integer 1-365 |
| Date | `YYYY-MM-DD`; real date; year 2000-2100 |
| Empty input | Rejected |
| Too-long input | Rest of line discarded; rejected |
| Letters in numbers | Rejected (`strtol` with end-pointer check) |
| File data | Each line has 4 fields, each valid, IDs unique; otherwise `ERR_FORMAT` |

Input is read only with `fgets`. `scanf` and `gets` are not used.

## 11. File-Handling Plan
- **File:** `data/equipment.txt` (path can be given as the first command-line argument).
- **Format:** Text, one record per line: `id|name|intervalDays|YYYY-MM-DD`
- **Created:** On exit, if it does not exist.
- **Read:** Once at start-up.
- **Updated:** On exit, the whole file is rewritten.
- **Functions:** `fopen`, `fgets`, `fprintf`, `fclose`.
- **Errors:** Every `fopen`, `fprintf` and `fclose` is checked. Missing file at start means an empty list. Invalid content stops the program with a message and the file is not overwritten.
- **Sample file:** `data/sample_data.txt`

## 12. Error-Handling Strategy
| Situation | Handling |
|---|---|
| NULL pointer | `ERR_NULL` |
| Invalid argument or input | `ERR_INVALID` |
| Duplicate ID | `ERR_DUPLICATE` |
| Missing record | `ERR_NOT_FOUND` |
| Empty list | Message "No equipment recorded" |
| Storage full | `ERR_FULL` |
| File cannot be opened/written | `ERR_FILE` |
| Invalid file content | `ERR_FORMAT` |
| Memory allocation | Not applicable (no dynamic memory) |

Functions return a `StatusCode`; `printError()` turns it into a user message. Return values are not ignored.

## 13. Application Flow
```mermaid
flowchart TD
    A([Start]) --> B[Initialise empty list]
    B --> C[Load file]
    C -->|invalid content| X([Show error, exit])
    C -->|ok or missing| D[Show menu]
    D --> E[Read choice with fgets]
    E --> F{Valid 0-7?}
    F -->|No| G[Show error] --> D
    F -->|Yes| H{Choice}
    H -->|1-4| I[Read and validate fields] --> J[Call equipment module] --> K[Show success or error] --> D
    H -->|5-7| L[Sort / count / print report] --> D
    H -->|0| M[Save file] --> N([Exit])
```

**Add equipment**
```mermaid
flowchart TD
    A[Read ID] --> B{Valid?}
    B -->|No| Z[Error]
    B -->|Yes| C[Read name] --> D{Valid?}
    D -->|No| Z
    D -->|Yes| E[Read interval] --> F{Valid?}
    F -->|No| Z
    F -->|Yes| G[Read date] --> H{Valid?}
    H -->|No| Z
    H -->|Yes| I{Duplicate or full?}
    I -->|Yes| Z
    I -->|No| J[Add record, show success]
```

## 14. Unit-Test Plan
Tests are in `tests/` (C++ with gTest). Reference date for status tests: 2026-12-20 or as stated.

| Function | Type | Input | Expected |
|---|---|---|---|
| `validateId` | Boundary | 1000, 9999 | valid |
| `validateId` | Negative | 999, 10000 | invalid |
| `validateName` | Positive / Boundary | "CNC Lathe"; 49 chars | valid |
| `validateName` | Negative | NULL, "", "   ", "A\|B", 50 chars | invalid |
| `validateInterval` | Boundary / Negative | 1, 365 / 0, 366 | valid / invalid |
| `validateDate` | Positive / Negative | 2028-02-29 / 2027-02-29, month 13, 31 April, year 1999 | valid / invalid |
| `parseInteger` | Positive / Negative | "1500" / "12ab", "", NULL | value / error |
| `parseDate` | Positive / Negative | "2026-12-20" / "20/12/2026", "2027-02-29" | date / error |
| `addEquipment` | Positive / Negative / Boundary | valid; duplicate; interval 0; NULL; 101st record | OK; `ERR_DUPLICATE`; `ERR_INVALID`; `ERR_NULL`; `ERR_FULL` |
| `findEquipmentById` | Positive / Negative | existing / missing ID | index / -1 |
| `updateLastService` | Positive / Negative | valid; missing ID; 30 Feb | OK; `ERR_NOT_FOUND`; `ERR_INVALID` |
| `deleteEquipment` | Positive / Negative | existing / missing | OK, shifted / `ERR_NOT_FOUND` |
| `dateToDays` | Positive / Boundary | 1970-01-01; leap year Feb | 0; correct day gap |
| `calculateStatus` | Positive / Boundary | far from due; 7 days left; 8 days left; due day; 1 day late | OK; DUE_SOON; OK; DUE_SOON; OVERDUE |
| `sortByNextService` | Positive / Negative | two records; NULL | earliest first; `ERR_NULL` |
| `countByStatus` | Positive / Negative | mixed list; NULL list | correct counts; 0 |
| `printOverdueReport` | Positive / Negative | mixed list; NULL output; empty list | lists only overdue; `ERR_NULL`; "No equipment is overdue" |
| `saveToFile` / `loadFromFile` | Positive / Negative | round trip; missing file; bad number; missing field; duplicate IDs; NULL | same data; `ERR_FILE`; `ERR_FORMAT`; `ERR_NULL` |

Temporary files used by tests are deleted in `TearDown()`.
