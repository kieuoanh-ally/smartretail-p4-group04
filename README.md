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

## 4. Assumptions and limitations
- store_id defaults to S001 when not given.
- Stock is deducted in memory only; CSV files are never modified.
- Fields contain no commas and no Vietnamese diacritics.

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
| T05 | Output (2)                       | checkInventory(), stockStatus()                     | An       | Tuệ      | yes        |        #12                |
| T06 | Calculator with the Finest price (4)   | finalPrice(), bestPromotion(), cartTotal()                          | Tuệ      | Huy      | yes        |  #7                      |
| T07 | Test case TC01->TC03                    |       tests/test_cases.md              | Tuệ      | Huy      | yes        |                        |
| T08 | Test case TC04->TC07                       |          tests/test_cases.md           | Oanh     | An       | yes        |                        |
| T09 | Convert valid string to interger and ask y/n | toInt(), confirm()                                                             | Oanh     | An       | yes        | #8                       |
| T10 | Display Menu                     | showMenu()                                                          | Tuệ      | Oanh      | not needed        |      #9                  |
| T11 | Slides                           | docs/slides.pdf                                                     | Oanh     | An       | not needed |                        |
| T12 | Architecture                     | docs/architecture.md                                                | An       | Oanh     | not needed |       #14                 |
| T13 | flowchart && pseudocode          | flowchart + pseudocode                                              | An     | Oanh     | not needed |                   #18     |
| T14 | Test cases                      | tests/test_cases.md                                                 | Tuệ      | An       | not needed |  #20                      |
| T15 | Demo                             | tests/test_cases.md (write actual test), docs/sildes.pdf            | An       | Tuệ      | not needed |                        |
| T16 | Build main()                     | main()                                                              | Oanh     | An       | yes        |                   #19     |
| T17 | Struct                           | struct Product, Inventory, Promotion, Feedback, CartLine, TopicRule | An       | Oanh     | not needed | #6                     |

## 7. AI declaration and references
- **T01** - Claude
how to create Repo Skeleton, using git.
- **T17** - Claude
how to fill PR template.
- **T06** - Claude
how to PR code
- **T10** - Claude
how to fill PR template.
- **T04** - Claude
help with function- 'askProductIndex' and 'warnLine'
- **T05** - Claude
how to fill PR template.
- **T12** - Claude
fixing and helping with architecture.md
- **T14** - Claude
help checks the input files (.txt) and test_cases.md
- **T16** - Claude
how to open file and switch file with main(int argc, char* argv[]). Understanding main(int argc, char* argv[])
