# SmartRetail - Project 4 (Retail Staff Assistant) - Group 04

## 1. Members
| Name | GitHub username |
|------|-----------------|
| Trần Kiều Oanh | kieuoanh-ally |
| Nguyễn Phước Vĩnh Huy | Jalter0602 |
| Võ An An | Tiso0229 |
| Huỳnh Gia Tuệ | giatue1604 |

Lecturer: vvvanthe

## 2. Problem (specification)
A C++17 command-line program that helps retail staff look up products, check stock, list promotions and total a shopping cart.

- **Input:** `products.csv`, `inventory.csv`, `promotions.csv` (`feedback.csv` for the extension) and commands typed on the keyboard.
- **Processing:** load CSV files into vectors of structs, skip invalid lines with a warning on cerr, search products by code or keyword, classify stock, pick the best promotion, compute the cart total with `long long`.
- **Output:** product details, stock status, promotions, cart lines and total. Stock is deducted in memory only after confirmation.

## 3. Build and run
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p4
./bin/p4 data/sample S001
```

Run all test cases (TC01–TC07) and compare with `tests/expected/`:
```bash
bash tests/run_tests.sh
```

## 4. Assumptions and limitations
- store_id defaults to S001 when not given. An empty data folder argument (for example `////`) is rejected with an error.
- Stock is deducted in memory only; CSV files are never modified.
- Fields contain no commas, no double quotes and no Vietnamese diacritics; `splitCSV()` does not handle quoted fields with `""`.
- Numbers are not checked for overflow: prices are assumed to be at most 10^18 VND, and `finalPrice()` and the cart total assume price × quantity × (100 − percent) fits in `long long` (about 9.2 × 10^18). The sample and full data are far below these limits.
- `validTimestamp()` checks only the `YYYY-MM-DD HH:MM` format, not the range of month, day, hour or minute.

## 5. What this project does NOT do
- Does not store card numbers, CVV or any payment data; it only prints accepted payment methods.
- Only reads and presents data; it does not write to the CSV files.
- Does not use classes, pointers, inheritance, map/set, exceptions or std::sort.

## 6. Task assignment table

| ID  | Task                             | Function / file                                                     | Assignee | Reviewer | Flowchart  | PR                     |
| --- | -------------------------------- | ------------------------------------------------------------------- | -------- | -------- | ---------- | ---------------------- |
| T01 | Repo skeleton                    | .gitignore, pull_request_template.md, README.md                     | Oanh     | Huy      | not needed | #2, #4 (fix), #5 (fix), #19 (fix) |
| T02 | Input (3-6), Output (3), Output (4), Press 5 (extension), Press 6 (extension)    | loadPromotions(), checkPromotion(), checkoutCalculator(), feedbackSummary(), recommendProduct()     | Huy      | Oanh     | yes        |  #16                      |
| T03 | Output (1)                       | searchProduct(), sortProducts(), findProduct()           | Huy      | Oanh     | yes        |     #17                   |
| T04 | Input Menu (1-2)                 | loadProducts(), loadInventory(), binarySearchProduct()  | An       | Tuệ      | yes        |    #11                    |
| T05 | Output (2)                       | checkInventory(), getStockStatus()                   | An       | Tuệ      | yes        |        #12                |
| T06 | Calculator with the Finest price (4)   | finalPrice(), bestPromotion()                                       | Tuệ      | Huy      | yes        |  #7, #28 (fix)   |
| T09 | Convert valid string to interger and ask y/n | toInt(), confirm()                                                             | Oanh     | An       | yes        | #8                       |
| T10 | Display Menu                     | showMenu()                                                          | Tuệ      | Oanh      | not needed        |      #9                  |
| T11 | Slides                           | docs/slides.pdf                                                     | Huy     | An       | not needed | #32                    |
| T12 | Architecture                     | docs/architecture.md                                                | An       | Oanh     | not needed |       #14                 |
| T13 | flowchart && pseudocode          | flowchart + pseudocode                                              | An     | Oanh     | not needed |                   #18     |
| T14 | Test cases                      | tests/test_cases.md, tests/expected/, tests/run_tests.sh             | Tuệ      | An       | not needed |  #20, #33                 |
| T15 | Demo                             | tests/test_cases.md (write actual test)           | An       | Tuệ      | not needed |  #21, #31 (fix)           |
| T16 | Build main()                     | main()                                                              | Oanh     | An       | yes        |                   #19, #23 (fix), #25 (fix), #27 (fix) |
| T17 | Struct                           | struct Product, Inventory, Promotion, Feedback, CartLine, topicRule | An       | Oanh     | not needed | #6                     |

## 7. AI declaration and references
| Task | AI tool | Used for |
|------|---------|----------|
| T01 | Claude | how to create Repo Skeleton, using git. |
| T17 | Claude | how to fill PR template. |
| T06 | Claude | how to PR code |
| T10 | Claude | how to fill PR template. |
| T04 | Claude | help with function- 'askProductIndex' and 'warnLine' |
| T05 | Claude | how to fill PR template. |
| T12 | Claude | fixing and helping with architecture.md |
| T14 | Claude | help checks the input files (.txt) and test_cases.md |
| T16 | Claude | how to open file and switch file with main(int argc, char* argv[]). Understanding main(int argc, char* argv[]) |
| T15 | Claude | summarizing screenshots of my own terminal output into short text for the Actual column in tests/test_cases.md. |
| T16 | Claude | finding the empty data folder case, the `folder.empty()` check in `main()`, redrawing the T16 flowchart |
| T06 | Claude | redrawing the `bestPromotion()` / `finalPrice()` flowcharts and rewriting their pseudocode to match the code |
| T11 | Claude | reviewing the slides against the code and the brief; patching the PDF (new T16 flowchart, function names, test note, limitations) |
| T14 | Claude | writing `tests/run_tests.sh` to compare each test case with `tests/expected/` |
| T15 | Claude | commands to re-run all test cases and check the output against `tests/test_cases.md` (#31) |
