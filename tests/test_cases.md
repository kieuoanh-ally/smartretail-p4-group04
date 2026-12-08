# Test cases

## Program tests – P4 Retail Staff Assistant

- Tested on: 8/12/2026 (re-run after the fixes in #25, #27, #28; first run on 5/12/2026, macOS, commit abf1762, PR #21)
- Environment: Windows 11, Git Bash, g++ 16.2.0 (MSYS2 Rev4)
- Tested commit: 2727fd9
- Related PR: #21
- Result: 9/9 runs passed
- Compilation: `g++ -std=c++17 -Wall -Wextra`, no warnings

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
| TC01 | Sample session | `bin/p4 data/sample S001 < tests/inputs/TC01.txt` | P001 final price 3,231,000; quantity 12 rejected (8 left); P999 not found; lines 9,693,000 and 3,610,000; total 13,303,000; P001 then 5 - LOW STOCK; option 9 invalid | P001 final price 3,231,000; quantity 12 rejected (only 8 left); P999 not found; lines 9,693,000 and 3,610,000; total 13,303,000; stock deducted for 2 lines; P001 then 5 - LOW STOCK; option 9 invalid | pass |
| TC02 | Best promotion, boundary at 3 | `bin/p4 data/full S001 < tests/inputs/TC02.txt` | Quantity 1: 10% off; quantity 3: 25% off; stock deducted after each sale | Quantity 1: PR001 -10%, 3,231,000; quantity 3: PR005 -25%, 8,077,500; "Stock deducted for 1 line" after each sale; exits with Goodbye | pass |
| TC03 | Quantity 0 and over stock | `bin/p4 data/full S001 < tests/inputs/TC03.txt` | Both quantities rejected; no stock deducted | Quantity 0 rejected (must be a whole number greater than 0); over-stock quantity rejected (only 8 left in stock); cart empty, nothing sold; no stock deducted | pass |
| TC04a | Bad promotions | `bin/p4 data/full S001 < tests/inputs/TC04.txt` | PR013, PR014, PR015 skipped with line-number warnings; program continues | PR013 (line 14, product 'P999' not found), PR014 (line 15, discount 120 outside 0-100), PR015 (line 16, discount 'abc' not a number) skipped with line-number warnings; program continues, menu works; P001 promotions list shows only PR001 and PR005 | pass |
| TC04b | Dirty data | `bin/p4 data/edge/dirty S001 < tests/inputs/TC04.txt` | Invalid lines skipped with line-number warnings; no crash | 7 invalid lines skipped with line-number warnings (products lines 3-4, inventory lines 2-3, promotions lines 2-3, feedback line 2); no crash; menu works; P001 shows stock 4 - LOW STOCK, no promotion; exits with Goodbye | pass |
| TC05 | Empty data | `bin/p4 data/edge/empty S001 < tests/inputs/TC05.txt` | P001 not found 3 times; no crash | P001 not found 3 times (search: "No product found for 'P001'"; inventory and promotion: "Product 'P001' not found"); no crash; menu keeps running; exits with Goodbye | pass |
| TC06 | Invalid input | `bin/p4 data/sample S001 < tests/inputs/TC06.txt` | abc and 9 invalid; P999 not found 3 times; returns to menu | abc and 9 invalid ("Invalid option: 'abc'", "Invalid option: '9'"); P999 not found 3 times (search: "No product found for 'P999'"; inventory and promotion: "Product 'P999' not found"); returns to menu after each; exits with Goodbye | pass |
| TC07a | EOF during checkout | `bin/p4 data/sample S001 < tests/inputs/TC07_eof.txt` | Exits cleanly; no endless loop | EOF during checkout (at "Product ID (Enter to finish)" prompt): prints "End of input. Goodbye." and exits cleanly back to the shell; menu printed once, no endless loop | pass |
| TC07b | Answer n | `bin/p4 data/sample S001 < tests/inputs/TC07_no.txt` | Total 3,231,000; stock stays 8 - AVAILABLE | Total 3,231,000 (P001 x1, PR001 -10%); answered n: "Sale cancelled. Stock unchanged."; stock checked before and after: 8 - AVAILABLE | pass |
```text
Result: 9/9 runs passed
```


