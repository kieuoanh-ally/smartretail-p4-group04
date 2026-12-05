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



# Test cases

Build: `g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p4`

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| TC01 | Sample session | `bin/p4 data/sample S001 < tests/inputs/TC01.txt` | P001 final price 3,231,000; quantity 12 rejected (8 left); P999 not found; lines 9,693,000 and 3,610,000; total 13,303,000; P001 then 5 - LOW STOCK; option 9 invalid | | |
| TC02 | Best promotion, boundary at 3 | `bin/p4 data/full S001 < tests/inputs/TC02.txt` | Quantity 1: 10% off; quantity 3: 25% off; stock deducted after each sale | | |
| TC03 | Quantity 0 and over stock | `bin/p4 data/full S001 < tests/inputs/TC03.txt` | Both quantities rejected; no stock deducted | | |
| TC04a | Bad promotions | `bin/p4 data/full S001 < tests/inputs/TC04.txt` | PR013, PR014, PR015 skipped with line-number warnings; program continues | | |
| TC04b | Dirty data | `bin/p4 data/edge/dirty S001 < tests/inputs/TC04.txt` | Invalid lines skipped with line-number warnings; no crash | | |
| TC05 | Empty data | `bin/p4 data/edge/empty S001 < tests/inputs/TC05.txt` | P001 not found 3 times; no crash | | |
| TC06 | Invalid input | `bin/p4 data/sample S001 < tests/inputs/TC06.txt` | abc and 9 invalid; P999 not found 3 times; returns to menu | | |
| TC07a | EOF during checkout | `bin/p4 data/sample S001 < tests/inputs/TC07_eof.txt` | Exits cleanly; no endless loop | | |
| TC07b | Answer n | `bin/p4 data/sample S001 < tests/inputs/TC07_no.txt` | Total 3,231,000; stock stays 8 - AVAILABLE | | |
```text
Result: _/9 runs passed
```


