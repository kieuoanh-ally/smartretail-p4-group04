# Architecture – SmartRetail P4 (Retail Staff Assistant)

P4 is a C++17 command-line program with a menu that helps store staff look up products, check stock, list promotions and total a shopping cart. Extension: feedback summary (key 5) and product recommendation (key 6). The whole program is in `src/main.cpp`. All function and struct names below are the names used in the code.

Task flowcharts: see [`docs/flowcharts/`](flowcharts/).

| Task | Function(s) | Flowchart |
|---|---|---|
| T02 | `feedbackSummary()` | [T02-feedbackSummary.md](flowcharts/T02-feedbackSummary.md) |
| T02 | `recommendProduct()` | [T02-recommendProduct.md](flowcharts/T02-recommendProduct.md) |
| T05 | `checkInventory()` | [T05-checkInventory.md](flowcharts/T05-checkInventory.md) |
| T06 | `bestPromotion()` | [T06-best-promotion.md](flowcharts/T06-best-promotion.md) |
| T06 | `finalPrice()` | [T06-final-price.md](flowcharts/T06-final-price.md) |
| T06 | `bestPromotion()`, `finalPrice()` (helper notes) | [T06-helperfunction.md](flowcharts/T06-helperfunction.md) |
| T08 | `checkoutCalculator()`, `confirm()` | [T08-checkout.md](flowcharts/T08-checkout.md) |
| T09 | `toInt()` | [T09-toInt().md](flowcharts/T09-toInt%28%29.md) |
| T16 | `main()` | [T16-main-menu.md](flowcharts/T16-main-menu.md) |

## 1. Overall program flow

`main` reads the data folder and the store id (default `S001`), loads the four CSV files into vectors of structs (read file → validate each line → store valid rows), then shows the menu in a loop until the user chooses `0` or the input ends (EOF). Required files (`products.csv`, `inventory.csv`, `promotions.csv`) that cannot be opened stop the program with an error on `cerr` and return `1`. A missing `feedback.csv` only disables the extension (key 5). Invalid lines inside a file never stop the program: they are skipped with a warning on `cerr` that gives the line number.

![Flowchart T16](flowcharts/T16-main-menu.drawio.png)

Pseudocode of `main`:

    START main with argc and argv

    IF there are fewer than 2 or more than 3 arguments THEN
        PRINT the usage message to the error stream
        RETURN 1

    SET folder to the first argument, without any trailing "/" or "\"
    IF folder is empty THEN
        PRINT "Error: data folder must not be empty." to the error stream
        RETURN 1

    SET storeId to "S001"
    IF there are exactly 3 arguments THEN
        SET storeId to the second argument, trimmed and converted to upper case
    IF storeId is empty THEN
        SET storeId to "S001"

    LOAD the products file from the folder into products
    LOAD the inventory file from the folder into inventory
    LOAD the promotions file from the folder into promotions
    SET ok to true only if all three files were loaded

    IF ok is false THEN
        PRINT "Cannot start: a required data file is missing" to the error stream
        RETURN 1

    LOAD the feedback file from the folder into feedbacks
    IF the feedback file could not be loaded THEN
        PRINT a warning to the error stream that key 5 will report no feedback

    REPEAT forever
        SHOW the menu for storeId

        READ one line from the keyboard
        IF the input has ended (EOF) THEN
            PRINT "End of input. Goodbye."
            RETURN 0

        CONVERT the line to a whole number called option
        IF the line is not a valid number THEN
            SET option to -1

        SET stillRunning to true

        IF option is 1 THEN
            SET stillRunning to the result of Search Product
        ELSE IF option is 2 THEN
            SET stillRunning to the result of Check Inventory
        ELSE IF option is 3 THEN
            SET stillRunning to the result of Check Promotion
        ELSE IF option is 4 THEN
            SET stillRunning to the result of Checkout Calculator
        ELSE IF option is 5 THEN
            SET stillRunning to the result of Feedback Summary
        ELSE IF option is 6 THEN
            SET stillRunning to the result of Recommend Product
        ELSE IF option is 0 THEN
            PRINT "Goodbye."
            RETURN 0
        ELSE
            PRINT "Invalid option:" followed by the typed line

        IF stillRunning is false THEN
            PRINT "End of input. Goodbye."
            RETURN 0

Every menu function returns `false` only when the input ended (EOF), so the loop stops without looping forever. Invalid input (letters, option 9, unknown code) prints an error and returns to the menu.

## 2. Core function: `bestPromotion(promotions, productId, quantity)` (session 1)

The core function of the brief (section 5, session 1 row) picks the best promotion for one product and one quantity. It returns the **index** of the promotion with the highest `percent` among the promotions of the product whose `minQuantity <= quantity`, or `-1` if none applies. The boundary is `quantity >= minQuantity` (a promotion that needs 3 items applies at exactly 3). When two promotions have the same percent, the first one in the file is kept, because the comparison is strictly `>`.

![Flowchart T06](flowcharts/T06-best-promotion.drawio.png)

Pseudocode:

    FUNCTION bestPromotion(promotions, productId, quantity)
        SET bestIdx = -1
        SET prodLower = tolower(productId)
        FOR i = 0 TO promotions.size() - 1
            IF tolower(promotions[i].productId) = prodLower
                    AND quantity >= promotions[i].minQuantity THEN
                IF bestIdx = -1 OR promotions[i].percent > promotions[bestIdx].percent THEN
                    SET bestIdx = i
                END IF
            END IF
        END FOR
        RETURN bestIdx

The result is then used by `finalPrice(price, quantity, percent)`:

    final = price * quantity * (100 - percent) / 100

Boundary tests (P001 in `data/full`: 10% from 1 pair, 25% from 3 pairs; price 3,590,000):

| quantity | Promotion chosen | Final price |
|---|---|---|
| 1 | 10% (min 1) | 3,231,000 |
| 2 | 10% (25% needs 3) | 6,462,000 |
| 3 | 25% (3 >= 3, highest) | 8,077,500 |

## 3. Functions and data

### Call tree

Each function calls the functions indented under it. Keys 5 and 6 are the extension. In `main`, the order of calls is: `loadProducts`, `loadInventory`, `loadPromotions`, `loadFeedback`, then in the loop `showMenu`, `readLine`, `toInt` and the menu function chosen by the `switch`.

```text
main
├── toUpper, trim                          (store id)
├── loadProducts
│   ├── trim
│   ├── splitCSV → trim
│   ├── toLongLong → trim
│   ├── toDouble → trim
│   ├── warnLine
│   ├── tolower                            (duplicate id check)
│   └── sortProducts → tolower             (bubble sort)
├── loadInventory
│   ├── trim, splitCSV, toInt, warnLine
│   ├── findProduct
│   │   ├── trim, tolower
│   │   └── binarySearchProduct            (recursive)
│   │       ├── tolower
│   │       └── binarySearchProduct
│   └── findInventoryIndex → tolower
├── loadPromotions
│   ├── trim, splitCSV, toInt, warnLine
│   └── findProduct
├── loadFeedback
│   ├── trim, splitCSV, toInt, warnLine
│   ├── validTimestamp
│   └── findProduct
├── showMenu
├── readLine
├── toInt → trim
├── searchProduct                          (key 1)
│   ├── readPrompt → readLine
│   ├── trim, tolower, padRight, formatMoney
│   ├── findProduct
│   └── printProductDetails
│       ├── getStock → findInventoryIndex
│       ├── getStockStatus
│       ├── bestPromotion → tolower
│       ├── finalPrice
│       └── tolower, padRight, formatMoney, ratingText
├── checkInventory                         (key 2)
│   ├── askProductIndex → readPrompt, trim, findProduct
│   ├── getStock
│   └── getStockStatus
├── checkPromotion                         (key 3)
│   ├── askProductIndex
│   └── tolower
├── checkoutCalculator                     (key 4)
│   ├── readPrompt, trim, toInt
│   ├── findProduct
│   ├── getStock
│   ├── quantityInCart
│   ├── bestPromotion
│   ├── finalPrice
│   ├── printCart → padRight, padLeft, formatMoney
│   ├── confirm → readLine, trim
│   └── findInventoryIndex
├── feedbackSummary                        (key 5)
│   ├── askProductIndex
│   ├── tolower
│   ├── averageText
│   ├── sortNewestFirst → isNewer          (selection sort)
│   ├── buildTopicRules
│   └── matchesTopic → containsWholeWord → isWordChar
└── recommendProduct                       (key 6)
    ├── readPrompt, trim, toLongLong, tolower
    ├── scoreProduct → tolower
    ├── sortRecommendations                (selection sort)
    │   └── isBetterRecommendation → tolower
    ├── getStock
    └── formatMoney, ratingText, padRight, padLeft
```

### Structs

| Struct | Fields | Used in |
|---|---|---|
| `Product` | `std::string id`, `name`, `category`, `brand`; `long long price` (VND); `double rating` | One line of `products.csv`; all lookup, search and recommendation functions |
| `Inventory` | `std::string storeId`, `productId`; `int stock` | One line of `inventory.csv`; `getStock`, `checkoutCalculator` (stock is deducted in memory) |
| `Promotion` | `std::string promoId`, `productId`; `int percent`; `int minQuantity` | One line of `promotions.csv`; `bestPromotion`, `checkPromotion` |
| `Feedback` | `std::string feedbackId`, `timestamp`, `storeId`, `productId`; `int npsScore`; `std::string comment` | One line of `feedback.csv` (extension); `feedbackSummary` |
| `CartLine` | `int productIndex`; `std::string productId`, `name`; `int quantity`; `int promoIndex` (-1 if none); `long long linePrice` | One line of the cart in `checkoutCalculator`, `printCart` |
| `topicRule` | `std::string topic`; `std::vector<std::string> keywords` | Topic table of the feedback warnings (key 5) |
| `Recommendation` | `int productIndex`; `int score` | Candidates of key 6: `scoreProduct`, `sortRecommendations` |

Data in `main`: `std::vector<Product> products` (sorted by `id`), `std::vector<Inventory> inventory` (all stores, in file order), `std::vector<Promotion> promotions`, `std::vector<Feedback> feedbacks`.

## 4. Input and output

| | File | Notes |
|---|---|---|
| Read | `<data_folder>/products.csv` | Columns `product_id,name,category,brand,price,rating`. Bad lines (wrong column count, empty id or name, price not a whole number > 0, rating invalid or > 5, duplicate id) are skipped with a warning on `cerr` that gives the line number; the first valid line of a duplicate id is kept. |
| Read | `<data_folder>/inventory.csv` | Columns `store_id,product_id,stock`. Bad lines (wrong column count, empty store id, product not in the catalogue, stock not a whole number >= 0, duplicate store + product) are skipped with a warning. |
| Read | `<data_folder>/promotions.csv` | Columns `promo_id,product_id,discount_percent,min_quantity`. Bad lines (wrong column count, empty promo id, product not found, discount not a number or outside 0–100, `min_quantity` not a whole number or < 1) are skipped with a warning. |
| Read | `<data_folder>/feedback.csv` | Extension only (key 5). Columns `feedback_id,timestamp,store_id,product_id,nps_score,comment`. Bad lines (wrong column count, empty feedback id or store id, invalid timestamp, NPS not a number or outside 0–10, unknown product; `-` means feedback about the store) are skipped with a warning. |
| Read | keyboard (`getline(cin, line)`) | Menu option, product id or keyword, quantity, `y/n`, category, brand, budget. EOF at any prompt ends the program cleanly. |
| Write | none | The program writes no file. Stock is deducted **in memory only** after the user confirms with `y`. |
| Console | standard output | Menu, product details, stock status, promotions, cart with total, feedback summary, recommendations, error messages for invalid input. |
| Console | `cerr` | Warnings for skipped lines (with line number), errors for missing files. |

### What this project does NOT do

Checked against the "Boundary" part of the brief (section 2):

- P4 only reads and presents data. It never changes the input CSV files and never corrects bad data: invalid lines are skipped and reported.
- It reads only the four files of P4 (`products.csv`, `inventory.csv`, `promotions.csv`, `feedback.csv`). It does not read files or use features of other projects.
- It does not store or read card numbers, CVV codes or any payment data. The cart only prints the accepted payment methods (`Cash | Card (at the POS terminal) | QR`).
- Stock changes exist only in memory and are lost when the program exits; nothing is saved to disk.
- It does not order, transfer or forecast stock; it only reports the status of a product in one store.
- `feedback.csv` is used only by the extension (key 5). The recommendation rules and the topic table are the ones given in the brief.
- It does not use classes, inheritance, `new/delete`, `map/set`, exceptions (no `stoi`), templates, lambdas or `std::sort`. Its own code uses no pointers (the only one is the standard `char* argv[]` parameter of `main`).

## 5. Algorithms

| Algorithm | Function | Why                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
| ------------------------------------------ | ------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Bubble sort (hand-written, no `std::sort`) | `sortProducts` | Sorts the catalogue by `id` (lower-case) once after `loadProducts`, so binary search can be used. Simple to write and to trace; with a small catalogue the O(n²) cost is negligible.                                                                                                                                                                                                                                                                                                                                                                                                     |
| Recursive binary search | `binarySearchProduct`, called by `findProduct` | The recursive function required by the brief (session 5). Each call looks at `mid` of the range `[left, right]` and halves it. Base cases: `left > right` returns `-1`; `products[mid].id == target` returns `mid`. Recursive step: if `target < products[mid].id` the function calls itself on `[left, mid - 1]`, otherwise on `[mid + 1, right]`. It is used by loadInventory, loadPromotions and loadFeedback to check that a product exists, and by keys 1–5 to find a product by id. It needs `products` sorted, which is why `loadProducts` calls `sortProducts` before returning. |
| Linear search | `findInventoryIndex`, `bestPromotion`, duplicate check in `loadProducts` | `inventory` and `promotions` are in file order (not sorted) and a product can have several promotions, so a simple scan over all rows is the correct choice.                                                                                                                                                                                                                                                                                                                                                                                                                             |
| Keyword search in the name (lower-case) | `searchProduct` (key 1) | The catalogue is sorted by `id`, not by name, so a keyword is searched with a scan over all products. Both the keyword and the name are lower-cased with `tolower`, so the search is case-insensitive.                                                                                                                                                                                                                                                                                                                                                                                   |
| Selection sort | `sortNewestFirst` (key 5) | Sorts the feedback of one product by `timestamp`, newest first, then larger `feedbackId`. It compares timestamps, not file order.                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
| Selection sort | `sortRecommendations` (key 6) | Sorts candidates by score, then higher rating, then lower price, then smaller `product_id`.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
| Whole-word keyword search | `containsWholeWord` (key 5) | A keyword such as `chat` must not match `chatty`; the characters before and after the match must not be letters or digits. Only feedback with score <= 6 can produce a topic warning, once per topic.                                                                                                                                                                                                                                                                                                                                                                                    |
| Integer-only arithmetic | `finalPrice`, `averageText`, budget test in `scoreProduct` | Money is `long long` (no floating point errors); the average is rounded half up with integers; "price <= 80% of budget" is tested as `price * 5 <= budget * 4`.                                                                                                                                                                                                                                                                                                                                                                                                                          |

Ids are compared in lower-case (`tolower`), so the search by code is case-insensitive.
