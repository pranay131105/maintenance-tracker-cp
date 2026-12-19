# Project Proposal: Factory Equipment Maintenance Tracker

## 5.1 Project Title
Factory Equipment Maintenance Tracker (C Console Application)

## 5.2 Student Information
| Item | Value |
|---|---|
| Student name | Pranay Dhale |
| Roll number | 42 |
| Division / batch | div1 S3 |
| Project title | Factory Equipment Maintenance Tracker |
| GitHub repository | https://github.com/pranay131105/equipment-maintenance-tracker |

## 5.3 Engineering Scenario
- **Domain:** Manufacturing / equipment maintenance.
- **Real-world situation:** A factory runs many machines (presses, lathes, conveyors, compressors). Each machine must be serviced at a fixed interval.
- **Where the problem occurs:** On the shop floor and in the maintenance office.
- **Who faces it:** Maintenance technicians and supervisors.
- **Why software helps:** Service dates are tracked on paper or memory. Software can store them reliably and calculate which machines need service.

## 5.4 Problem Statement
- **Existing problem:** Overdue maintenance is missed, which causes breakdowns and downtime.
- **Limitations of the current approach:** Paper records are lost, hard to search, and nobody calculates due dates automatically.
- **Information to manage:** Equipment ID, name, service interval (days) and last service date.
- **Expected result:** A tool that stores records, validates input, calculates status (OK / due soon / overdue) and prints reports.

## 5.5 Proposed Solution
A modular C console program.
- **Does:** Stores equipment records in a text file and loads them at start-up.
- **Helps the user:** Shows at once which machines are overdue or due soon.
- **Operations:** Add, find, update service date, delete, list sorted by next service date.
- **Reports:** Overdue report and summary report (total, OK, due soon, overdue).

## 5.6 Target Users
| User | How they use it |
|---|---|
| Maintenance technician | Adds machines, records each completed service. |
| Maintenance supervisor | Reads the overdue and summary reports to plan work. |

## 5.7 Project Scope
**In scope**
- Add, find, update, delete equipment records
- Input validation for every field
- Status calculation using today's date
- Sort by next service date
- Save/load to a text file
- Overdue and summary reports
- Unit tests (gTest), Makefile, Git/GitHub

**Out of scope**
- Graphical or web interface
- Multiple users / login
- Database
- Email or SMS alerts
- Maintenance cost tracking

## 5.8 Functional Requirements
- FR-01: The system shall add a new equipment record.
- FR-02: The system shall validate the equipment ID (1000-9999).
- FR-03: The system shall validate the equipment name (1-49 characters, no `|`).
- FR-04: The system shall validate the service interval (1-365 days).
- FR-05: The system shall validate dates (real calendar dates, years 2000-2100).
- FR-06: The system shall reject duplicate equipment IDs.
- FR-07: The system shall reject new records when storage is full (100 records).
- FR-08: The system shall search for equipment by ID.
- FR-09: The system shall update the last service date of a record.
- FR-10: The system shall delete a record by ID.
- FR-11: The system shall calculate the maintenance status (OK, due soon, overdue).
- FR-12: The system shall list equipment sorted by next service date.
- FR-13: The system shall save all records to a file on exit.
- FR-14: The system shall load records from a file at start-up.
- FR-15: The system shall report invalid file content without crashing.
- FR-16: The system shall generate an overdue report.
- FR-17: The system shall generate a summary report.
- FR-18: The system shall reject invalid menu choices and invalid input without crashing.

## 5.9 Non-Functional Requirements
| Quality | Requirement |
|---|---|
| Readability | Meaningful names, 4-space indentation, comments for purpose and parameters |
| Modular design | Separate modules; `main.c` only controls the workflow |
| Input validation | All user and file input is validated |
| Error handling | Every function returns a `StatusCode`; return values are checked |
| Warning-free build | `-Wall -Wextra -Wpedantic` with zero warnings |
| Automated testing | gTest, run with `make test` |
| Build automation | Makefile: `all`, `run`, `test`, `clean` |
| Documentation | Proposal, design, README |
| Version control | Git with meaningful commits, hosted on GitHub |

## 5.10 Initial Modules
| Module | Responsibility |
|---|---|
| `main.c` | Start-up, load data, menu loop, save data, exit |
| `ui.c` | Menu display, reading user input, calling modules, showing messages |
| `equipment.c` | Add, find, update, delete, sort, status calculation |
| `validation.c` | Validate fields and parse numbers and dates |
| `storage.c` | Save and load the text file |
| `report.c` | Count by status, overdue report, summary report |

## 5.11 Initial Architecture Diagram
See `docs/architecture.png`.

```
User -> Application interface (main.c, ui.c)
          |-> equipment.c  (data processing)
          |-> validation.c (checks)
          |-> report.c     (reports/output)
          '-> storage.c <-> data/equipment.txt (file storage)
```

## 5.12 High-Level Workflow
1. Start program.
2. Load records from the file (empty list if the file does not exist).
3. Show the menu.
4. User chooses an operation.
5. Input is validated.
6. The matching module processes it.
7. A success or error message is shown.
8. Repeat from step 3 until the user chooses Exit.
9. Save records to the file and exit.

## 5.13 Planned C Concepts
| Concept | Why needed |
|---|---|
| Functions | One clear job per function; easy to test |
| Structures (`Date`, `Equipment`, `EquipmentList`) | Group related data |
| Enumerations (`StatusCode`, `MaintStatus`) | Readable status values |
| Arrays | Store up to 100 records |
| Strings | Equipment name, text input |
| Pointers | Pass records and lists to functions without copying |
| Constants (`#define`) | No magic numbers |
| File handling (`fopen`, `fgets`, `fprintf`, `fclose`) | Persist data |
| Error/status codes | Consistent error reporting |
| Dynamic memory | Not used: a fixed array is enough, so it is not justified |
