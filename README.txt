CSCE 2110 Project 2 — Smart Campus Navigation and Facility Analytics System
Team: Favour, Ken, and Ademola

Purpose
This C++17 program loads campus data so users can look up facilities, explore
connections between buildings, and browse the department hierarchy.

Build and run on UNT CELL
From the project folder, run:
    make
    ./campus

The default input directory is data/. To use another directory, pass its path:
    ./campus testdata/validation

Input files
The program loads buildings.txt, connections.txt, facilities.txt, and
departments.txt in that order. It skips blank lines and comments. For a
rejected record, it prints the filename, line number, and reason. After each
file, it reports the number of accepted and rejected records.

Main modules
- FacilityDatabase stores accepted facilities in file order. Name search
  matches part of a name; category search matches a whole category. Both
  ignore capitalization and surrounding whitespace. The category report
  shows counts, percentages to one decimal place, and the total.
- HashTable supports facility ID lookup. IDs are converted to uppercase.
  The custom hash multiplies the running hash by 31, adds the next character,
  and takes the remainder using the bucket count. Separate chaining lets
  different IDs share a bucket without replacing earlier records.
- CampusGraph stores buildings and walkways in an undirected adjacency
  list. It keeps neighbors in input order so BFS visits them consistently.
- DepartmentTree stores the department hierarchy. Each department can have
  multiple children.
- src/main.cpp loads the files and connects menu choices to the modules.
  The Makefile compiles the implementations in src/ using headers in include/.

Testing and integration
test_results.txt records test inputs, expected results, actual results, and
pass/fail outcomes. The original 11 Milestone 1 smoke tests ran on CELL16.
The name search, category search, and category report also passed separate
CELL16 tests using a temporary menu. Final menu options 3, 4, and 16 still
need to be checked in the combined build.

Project documents
- design_document.txt explains the data structures and algorithms.
- CONTRIBUTIONS.txt records team members' work and reflections.
- testdata/ contains additional inputs for checking edge cases.
