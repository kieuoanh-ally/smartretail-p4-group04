# Test cases

## Program tests – P4 Retail Staff Assistant

- Tested on: _(fill in)_
- Environment: _(OS, compiler and version)_
- Tested commit: _(fill in)_
- Related PR: _(fill in)_
- Result: not run yet (_/9 runs passed)
- Compilation: _(fill in after building with `-std=c++17 -Wall -Wextra`)_

### How to run

Run from`src/main.cpp`.

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o p4
./p4 <data_folder> S001 < tests/<input_file> > actual.txt 2> errors.txt
```

In the Input column, each item separated by `;` is one line in the input file. `(Enter)` is an empty line.

### Results

| ID | Scenario | Input | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| TC01 | Sample session  |  | P001 final price 3,231,000; stock 8 AVAILABLE; (extension) 1 feedback, average 6.0, warnings waiting time and checkout; quantity 12 rejected; P999 not found; lines 9,693,000 and 3,610,000; total 13,303,000; stock deducted for 2 lines; P001 stock 5 LOW STOCK; option 9 invalid | | |
| TC02 | Best promotion for P001  | | Quantity 1: 10% applied, total = price × 90 / 100. Quantity 3: 25% applied, total = price × 3 × 75 / 100 (needs stock of at least 3) | | |
| TC03 | Over stock and zero quantity  |  | Both quantities rejected; stock of P001 is the same before and after | | |
| TC04a | Bad promotions  | | Warnings with line numbers on `cerr` for PR013, PR014, PR015; bad lines skipped; menu still works | | |
| TC04b | Dirty data  |  | Warning with line number for each invalid line; no crash | | |
| TC05 | Empty data  | | Menu runs; P001 reported as not found each time; no crash | | |
| TC06 | Invalid input  |  | An error for `abc`, `9`, `XYZ999` (twice) and quantity `two`; program returns to the menu and exits on 0 | | |
| TC07a | EOF during checkout  |  | Program exits cleanly; no endless loop | | |
| TC07b | Answer `n` at confirmation | | Sale not confirmed; stock of P001 is the same before and after | | |

```text
Result: _/9 runs passed
```


