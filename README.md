# Factory Equipment Maintenance Tracker

**Domain:** Manufacturing / equipment maintenance
**Language:** C (tests in C++ with Google Test)

## Problem Statement
Factories track machine service dates on paper. Records are lost and overdue maintenance is missed, which causes breakdowns and downtime.

## Proposed Solution
A console program that stores equipment records, validates all input, calculates each machine's maintenance status (OK, due soon, overdue), saves data to a file and prints reports.

## Features
- Add, find, update and delete equipment
- Status calculation (OK / due soon / overdue) using today's date
- List sorted by next service date
- Overdue report and summary report
- Input validation and error handling
- Save and load from a text file

## Functional Requirements Summary
FR-01 to FR-18 are in [docs/project_proposal.md](docs/project_proposal.md) (add, validate, reject duplicates, search, update, delete, status, sort, save, load, reports, safe handling of invalid input).

## Software Architecture
See [docs/architecture.png](docs/architecture.png) and [docs/detailed_design.md](docs/detailed_design.md).

## Modules
| Module | Responsibility |
|---|---|
| `main.c` | Start-up, load, menu loop, save, exit |
| `ui.c` | Menu and user input handling |
| `equipment.c` | Record operations, sorting, status |
| `validation.c` | Field validation and parsing |
| `storage.c` | Text file save/load |
| `report.c` | Overdue and summary reports |

## Folder Structure
```
src/        C source files
include/    header files
tests/      Google Test files (.cpp)
data/       sample_data.txt
docs/       proposal, design, architecture.png
Makefile  README.md  .gitignore
```

## C Concepts Used
Functions, structures, enumerations, arrays, strings, pointers, constants, file handling, status codes.

## Coding Standards Followed
4-space indentation, no tabs, meaningful names, uppercase constants, header guards, one task per function, `-Wall -Wextra -Wpedantic` with zero warnings, `fgets` for all input.

## Prerequisites
- `gcc`, `g++`, `make`
- Google Test (Ubuntu/Debian: `sudo apt install libgtest-dev`; on some versions you must build it, see below)

## Build
```
make all
```

## Run
First time, copy the sample data:
```
cp data/sample_data.txt data/equipment.txt
make run
```
To use another file: `./build/tracker path/to/file.txt`

## Test
```
make test
```
If the linker cannot find gtest on your system, build it once:
```
cd /usr/src/googletest && sudo cmake . && sudo make && sudo cp lib/*.a /usr/lib
```

## Clean
```
make clean
```

## Sample Input (`data/sample_data.txt`)
```
1001|Hydraulic Press|90|2026-08-01
1002|CNC Lathe|30|2026-12-01
```
Format: `id|name|intervalDays|YYYY-MM-DD`

## Sample Output
```
=== OVERDUE EQUIPMENT ===
ID 1001  Hydraulic Press       50 day(s) overdue
ID 1003  Conveyor Belt A       5 day(s) overdue

=== SUMMARY ===
Total equipment : 5
OK              : 2
Due soon        : 1
Overdue         : 2
```
(Results depend on today's date.)

## Unit-Testing Summary
Google Test files in `tests/` cover validation, equipment operations, status calculation, sorting, reports and file storage, with positive, negative and boundary cases. Tests use temporary files that are deleted afterwards.

## Error-Handling Summary
Every function returns a `StatusCode` (`ERR_NULL`, `ERR_INVALID`, `ERR_DUPLICATE`, `ERR_NOT_FOUND`, `ERR_FULL`, `ERR_FILE`, `ERR_FORMAT`). Invalid input never crashes the program. A corrupt data file stops start-up without overwriting the file.

## Student Information
- Name: Pranay Dhale
- Roll number: 42
- Division / batch: div1 S3

## Known Limitations
- Maximum 100 records
- Console only, one user
- Whole file is rewritten on exit (data is lost if the program is killed before exit)
- Equipment names cannot contain `|`

## Future Enhancements
- Dynamic storage
- Service history per machine
- Export reports to a file
- Configurable "due soon" window

## GitHub Repository
https://https://github.com/pranay131105/maintenance-tracker-cp
