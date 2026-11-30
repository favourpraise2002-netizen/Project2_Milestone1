#!/usr/bin/env python3
"""Executable smoke tests for Final, using real input and observed output."""
from pathlib import Path
import subprocess
root = Path(__file__).resolve().parents[1]
exe = root / 'campus'

def run(folder, actions='0\n'):
    result = subprocess.run([str(exe), folder], input=actions, text=True,
                            capture_output=True, cwd=root, timeout=5)
    return result.returncode, result.stdout + result.stderr

tests = [
 ('T01', 'Sample load summaries', 'data', '0\n',
  ['buildings.txt: 7 accepted, 0 rejected', 'connections.txt: 6 accepted, 0 rejected',
   'facilities.txt: 10 accepted, 0 rejected', 'departments.txt: 7 accepted, 0 rejected']),
 ('T02', 'Facility searches: found, lowercase, invalid and missing', 'data',
  '2\nf004\n2\nF004\n2\n004\n2\nf999\n0\n',
  ['Found: F004 | Computer Lab A', 'Invalid ID format', 'Not found: no facility with ID F999']),
 ('T03', 'Graph display, degrees, isolated building, BFS from library', 'data',
  '5\n6\n7\n Library \n7\nObservatory\n7\nMissing Hall\n0\n',
  ['Observatory: (no connections)', 'Total buildings: 7', 'Total connections: 6',
   'Engineering Building - degree 1', 'Reachable: 6 of 7 buildings',
   'Reachable: 1 of 7 buildings', 'unknown building: Missing Hall']),
 ('T04', 'Tree root / child / missing and preorder / add', 'data',
  '10\nUniversity\n10\nComputer Science\n10\nMissing\n9\nNew Department\nUniversity\n11\n12\n0\n',
  ['Parent: None', 'Direct children: 2', 'Depth: 2', "Department 'Missing' not found.",
   'Added department: New Department', '    New Department', 'University ->']),
 ('T05', 'Collision and duplicate ID: 2 accepted, 1 rejected, 1 collision',
  'testdata/collision', '1\n2\nf001\n2\nF014\n0\n',
  ['facilities.txt: 2 accepted, 1 rejected', 'Hash capacity: 17, entries: 2, collisions: 1',
   'duplicate facility ID: F001', 'F001 | First Room', 'F014 | Second Room']),
 ('T06', 'Malformed lines, CRLF, reversed edges, unknown refs, duplicate case',
  'testdata/validation', '1\n5\n11\n0\n',
  ['buildings.txt: 3 accepted, 2 rejected',
   'connections.txt: 2 accepted, 5 rejected',
   'facilities.txt: 3 accepted, 5 rejected',
   'departments.txt: 3 accepted, 4 rejected',
   'duplicate or reversed connection', 'unknown building: Missing Building',
   'F004 | Lab 1 | Library', 'F005 | Room #5 | STUDENT UNION']),
 ('T07', 'Empty files, empty tree root addition without parent prompt',
  'testdata/empty', '5\n6\n7\nLibrary\n11\n12\n9\nNew Root Name\n10\nnew root name\n0\n',
  ['No buildings available.', 'Total buildings: 0',
   'No departments are loaded.', 'Added department: New Root Name', 'Parent: None', 'Depth: 0']),
 ('T08', 'Missing file continues without crash', 'testdata/missing', '0\n',
  ['ERROR cannot open testdata/missing/connections.txt',
   'connections.txt: 0 accepted, 0 rejected', 'facilities.txt: 1 accepted, 0 rejected']),
 ('T09', 'Bad menu input/blank names recovers and returns to menu', 'data',
  '\nabc\n-1\n999\n2\n \n7\n \n9\n \n0\n',
  ['Error: invalid menu choice.', 'Error: name cannot be blank.', 'Exiting.']),
 ('T10', 'Tree rejects repeated names and unknown parents in interactive additions', 'data',
  '9\nPhysics\nUniversity\n9\nNew Program\nUnknown Parent\n9\nNew Program\nCollege of Science\n10\nnew program\n0\n',
  ["duplicate department name 'Physics'", "unknown parent 'Unknown Parent'",
   'Added department: New Program', 'Parent: College of Science']),
 ('T11', 'Root-only tree reports child count and preorder', 'testdata/collision',
  '10\nUniversity\n11\n12\n0\n',
  ['Department: University', 'Parent: None', 'Direct children: 0', 'Depth: 0', 'Preorder: University']),
]

tests.extend([
 ('T12', 'Exact name, case, spaces and order',
  'testdata/final_search_report', '3\n  rOoM 101  \n0\n',
  ['F002 | Room 101 | Library | computer lab\nF003 | ROOM 101 | Library | Classroom\nTotal matches: 2']),

 ('T13', 'Partial name rejected', 'data',
  '3\nlab a\n0\n',
  ['No matching facilities found.\nTotal matches: 0']),

 ('T14', 'Category matches in file order', 'data',
  '4\n  cLaSsRoOm  \n0\n',
  ['F005 | Room 101 | Engineering Building | Classroom\nF007 | Room 101 | Business Building | Classroom\nF009 | Room 205 | Science Building | Classroom\nTotal matches: 3']),

 ('T15', 'Missing category', 'data',
  '4\nMoon Category\n0\n',
  ['No matching facilities found.\nTotal matches: 0']),

 ('T16', 'Sample shortest path tie', 'data',
  '8\nLibrary\nGym\n0\n',
  ['Library\nStudent Union\nGym\nNumber of connections: 2']),

 ('T17', 'Custom shortest path tie', 'testdata/ken_shortest_path_tie',
  '8\nStart Hall\nFinish Hall\n0\n',
  ['Start Hall\nZulu Hall\nFinish Hall\nNumber of connections: 2']),

 ('T18', 'Same building', 'data',
  '8\nLibrary\nLibrary\n0\n',
  ['Library\nNumber of connections: 0']),

 ('T19', 'Unknown endpoints', 'data',
  '8\nMissing Start\nGym\n8\nLibrary\nMissing Destination\n0\n',
  ['unknown building: Missing Start',
   'unknown building: Missing Destination']),

 ('T20', 'No route', 'data',
  '8\nLibrary\nObservatory\n0\n',
  ['No path from Library to Observatory.']),

 ('T21', 'Sample tree traversals and statistics', 'data',
  '13\n14\n15\n0\n',
  ['Postorder: Computer Science -> Electrical Engineering -> College of Engineering -> Mathematics -> Physics -> College of Science -> University',
   'Level-order: University -> College of Engineering -> College of Science -> Computer Science -> Electrical Engineering -> Mathematics -> Physics',
   'Total departments: 7\nLeaf departments: 4\nTree height: 2\nMax children of any department: 2']),

 ('T22', 'Empty tree', 'testdata/empty',
  '13\n14\n15\n0\n',
  ['No departments are loaded.\nTotal departments: 0\nLeaf departments: 0\nTree height: N/A']),

 ('T23', 'Root-only tree', 'testdata/collision',
  '13\n14\n15\n0\n',
  ['Postorder: University', 'Level-order: University',
   'Total departments: 1\nLeaf departments: 1\nTree height: 0']),

 ('T24', 'Mixed-case categories and rounding',
  'testdata/final_search_report', '16\n0\n',
  ['Computer Lab | 2 | 66.7%\nClassroom | 1 | 33.3%',
   'Total facilities: 3']),

 ('T25', 'Empty category report', 'testdata/empty',
  '16\n0\n',
  ['No facilities available.\nTotal facilities: 0']),

 ('T26', 'Sample connectivity', 'data',
  '17\n0\n',
  ['Total buildings: 7\nTotal connections: 6\nHighest degree (3): Student Union\nIsolated buildings: Observatory\nConnected components: 2']),

 ('T27', 'Tied highest degree', 'testdata/ken_shortest_path_tie',
  '17\n0\n',
  ['Total buildings: 4\nTotal connections: 4\nHighest degree (2): Start Hall, Alpha Hall, Zulu Hall, Finish Hall\nIsolated buildings: None\nConnected components: 1']),

 ('T28', 'Empty graph connectivity', 'testdata/empty',
  '17\n0\n',
  ['Total buildings: 0\nTotal connections: 0',
   'Connected components: 0']),

 ('T29', 'Missing complete name', 'data',
  '3\nMoon Room\n0\n',
  ['No matching facilities found.\nTotal matches: 0']),
])

results = []
for number, desc, folder, actions, expected in tests:
    code, output = run(folder, actions)
    missing = [x for x in expected if x not in output]
    ok = code == 0 and not missing
    results.append((number, desc, folder, actions, expected, output, ok, missing))
    print(number, 'PASS' if ok else 'FAIL', desc)
    if missing: print('  Missing expected:', missing)
report = ['PROJECT 2 FINAL - TEST RESULTS',
          'Execution environment: see accompanying terminal verification.',
          'Command: make && python3 tests/run_tests.py',
          'Historical testing evidence is preserved in test_results.txt.', '']
for number, desc, folder, actions, expected, output, ok, missing in results:
    extracted = [x for x in expected if x in output]
    report.extend([f'{number}: {desc}', f'Input directory: {folder}',
                   f'Input menu lines (\\n-separated): {actions.rstrip()!r}',
                   'Expected: ' + '; '.join(expected),
                   'Actual (confirmed excerpts): ' + ('; '.join(extracted) or '(none matched)'),
                   f'Result: {"PASS" if ok else "FAIL"} (exit code {0 if ok else "check output"})', ''])
(root/'test_results_latest.txt').write_text('\n'.join(report))
print(f'Passed {sum(row[-2] for row in results)}/{len(results)} smoke tests')
raise SystemExit(0 if all(row[-2] for row in results) else 1)
