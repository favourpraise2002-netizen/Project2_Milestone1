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
  matches the complete facility name; category search matches the complete
  category. Both ignore capitalization and surrounding whitespace.
  Matching facilities are displayed in their original file order.
  The category report shows counts, percentages to one decimal place,
  and the total.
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
Final menu options 1 through 17 provide campus operations. Both 18 and 0 exit.
On UNT CELL16, Favour verified facility searches and the category report,
the sample shortest path and connectivity report, and department traversals
and statistics on sample, empty, and root-only trees. The combined build
also completed a scripted run with AddressSanitizer and leak detection.
See test_results.txt for inputs, expected results, actual results, and scope.
Automated testing
Run the complete regression and final feature test suite using:
    make
    python3 tests/run_tests.py

The updated runner contains 29 automated tests using the Final menu.
All 29 tests passed on UNT CELL16.
The runner writes its results to test_results_latest.txt without
overwriting the historical evidence in test_results.txt.

Project documents
- design_document.txt explains the data structures and algorithms.
- CONTRIBUTIONS.txt records team members' work and reflections.
- testdata/ contains additional inputs for checking edge cases.
