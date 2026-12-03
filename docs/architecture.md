# Architecture – SmartRetail P4 (Retail Staff Assistant)

P4 is a C++17 command-line program with a menu that helps store staff look up products, check stock, list promotions and total a shopping cart. Extension: feedback summary (key 5) and product recommendation (key 6). The whole program is in `src/main.cpp`. All function and struct names below are the names used in the code.

Task flowcharts: see [`docs/flowcharts/`](flowcharts/).

## 1. Overall program flow

`main` reads the data folder and the store id (default `S001`), loads the four CSV files into vectors of structs, then shows the menu in a loop until the user chooses `0` or the input ends (EOF). Required files (`products.csv`, `inventory.csv`, `promotions.csv`) that cannot be opened stop the program with an error on `cerr` and return `1`. A missing `feedback.csv` only disables the extension (key 5).

![Main flowchart](images/main-flow.drawio.png)

Pseudocode of `main`:

    folder = argv[1]                      // data folder
    storeId = argv[2], or "S001" if not given
    ok = loadProducts(folder + "/products.csv", products)          // also sorts products by id
    ok = loadInventory(folder + "/inventory.csv", products, inventory) AND ok
    ok = loadPromotions(folder + "/promotions.csv", products, promotions) AND ok
    IF NOT ok THEN
        PRINT "Cannot start: a required data file is missing" TO cerr
        RETURN 1
    IF NOT loadFeedback(folder + "/feedback.csv", products, feedbacks) THEN
        PRINT warning TO cerr          // program continues, key 5 reports no feedback
    LOOP
        showMenu(storeId)
        IF NOT readLine(line) THEN BREAK          // EOF: exit cleanly
        IF NOT toInt(line, option) THEN option = -1
        SWITCH option
            1: stillRunning = searchProduct(...)
            2: stillRunning = checkInventory(...)
            3: stillRunning = checkPromotion(...)
            4: stillRunning = checkoutCalculator(...)
            5: stillRunning = feedbackSummary(...)
            6: stillRunning = recommendProduct(...)
            0: PRINT "Goodbye." ; RETURN 0
            default: PRINT "Invalid option: '" + line + "'"
        IF NOT stillRunning THEN BREAK            // EOF inside a function
    PRINT "End of input. Goodbye."
    RETURN 0

Every menu function returns `false` only when the input ended (EOF), so the loop stops without looping forever. Invalid input (letters, option 9, unknown code) prints an error and returns to the menu.

## 2. Core function: `findBestPromotion(promotions, productId, quantity)` (session 1)

The core function of the brief (section 5, session 1 row) picks the best promotion for one product and one quantity. It returns the **index** of the promotion with the highest `percent` among the promotions of the product whose `minQuantity <= quantity`, or `-1` if none applies. The boundary is `quantity >= minQuantity` (a promotion that needs 3 items applies at exactly 3). When two promotions have the same percent, the first one in the file is kept, because the comparison is strictly `>`.

![Flowchart findBestPromotion](flowcharts/T-best-promotion.drawio.png)

Pseudocode:

    FUNCTION findBestPromotion(promotions, productId, quantity)
        bestIdx = -1
        FOR i = 0 TO promotions.size() - 1
            IF promotions[i].productId = productId (case-insensitive) AND quantity >= promotions[i].minQuantity THEN
                IF bestIdx = -1 OR promotions[i].percent > promotions[bestIdx].percent THEN
                    bestIdx = i
        RETURN bestIdx

The result is then used by `calculateFinalPrice(price, quantity, percent)`:

    final = price * quantity * (100 - percent) / 100        // long long; percent = 0 if bestIdx = -1

Boundary tests (P001 in `data/full`: 10% from 1 pair, 25% from 3 pairs; price 3,590,000):

| quantity | Promotion chosen | Final price |
|---|---|---|
| 1 | 10% (min 1) | 3,231,000 |
| 2 | 10% (25% needs 3) | 6,462,000 |
| 3 | 25% (3 >= 3, highest) | 8,077,500 |

Full details: [`flowcharts/T-best-promotion.md`](flowcharts/T-best-promotion.md).

## 3. Functions and data

### Call tree

Each function calls the functions indented under it. Keys 5 and 6 are the extension.

```text
main
├── readPrompt
│   └── readLine
├── loadProducts
│   ├── splitCSV
│   │   └── trim
│   ├── toLongLong
│   ├── toDouble
│   ├── warnLine
│   └── sortProducts                       (bubble sort)
├── loadInventory
│   ├── splitCSV
│   ├── findProduct
│   │   └── binarySearchProduct            (recursive)
│   ├── toInt
│   ├── findInventoryIndex                 (linear search)
│   └── warnLine
├── loadPromotions
│   ├── splitCSV, toInt, warnLine
│   └── findProduct
│       └── binarySearchProduct
├── loadFeedback
│   ├── splitCSV, toInt, warnLine
│   ├── validTimestamp
│   └── findProduct
├── showMenu
├── toInt
├── searchProduct                          (key 1)
│   ├── findProduct
│   │   └── binarySearchProduct
│   ├── printProductDetails
│   │   ├── getStock → findInventoryIndex
│   │   ├── getStockStatus
│   │   ├── findBestPromotion
│   │   ├── calculateFinalPrice
│   │   ├── formatMoney
│   │   └── ratingText
│   └── tolower, padRight, formatMoney
├── checkInventory                         (key 2)
│   ├── askProductIndex → findProduct
│   ├── getStock
│   └── getStockStatus
├── checkPromotion                         (key 3)
│   └── askProductIndex
├── checkoutCalculator                     (key 4)
│   ├── findProduct
│   ├── getStock
│   ├── quantityInCart
│   ├── findBestPromotion
│   ├── calculateFinalPrice
│   ├── printCart → padRight, padLeft, formatMoney
│   ├── confirmAction → readLine
│   └── findInventoryIndex
├── feedbackSummary                        (key 5)
│   ├── askProductIndex
│   ├── sortNewestFirst → isNewer          (selection sort)
│   ├── averageText
│   ├── buildTopicRules
│   └── matchesTopic → containsWholeWord → isWordChar
└── recommendProduct                       (key 6)
    ├── scoreProduct
    ├── sortRecommendations                (selection sort)
    │   └── isBetterRecommendation
    ├── getStock
    └── formatMoney, ratingText, padRight, padLeft
```

### Structs

| Struct | Fields | Used in |
|---|---|---|
| `Product` | `std::string id`, `name`, `category`, `brand`; `long long price` (VND); `double rating` | One line of `products.csv`; all lookup, search and recommendation functions |
| `Inventory` | `std::string storeId`, `productId`; `int stock` | One line of `inventory.csv`; `getStock`, `checkoutCalculator` (stock is deducted in memory) |
| `Promotion` | `std::string promoId`, `productId`; `int percent`; `int minQuantity` | One line of `promotions.csv`; `findBestPromotion`, `checkPromotion` |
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
| Read | `<data_folder>/promotions.csv` | Columns `promo_id,product_id,discount_percent,min_quantity`. Bad lines (wrong column count, empty promo id, product not found, discount not a number or outside 0–100, `min_quantity` < 1) are skipped with a warning. |
| Read | `<data_folder>/feedback.csv` | Extension only (key 5). Columns `feedback_id,timestamp,store_id,product_id,nps_score,comment`. Bad lines (wrong column count, invalid timestamp, NPS not a number or outside 0–10, unknown product; `-` means feedback about the store) are skipped with a warning. |
| Read | keyboard (`getline(cin, line)`) | Menu option, product id or keyword, quantity, `y/n`, category, brand, budget. EOF at any prompt ends the program cleanly. |
| Write | none | The program writes no file. Stock is deducted **in memory only** after the user confirms with `y`. |
| Console | standard output | Menu, product details, stock status, promotions, cart with total, feedback summary, recommendations, error messages for invalid input. |
| Console | `cerr` | Warnings for skipped lines (with line number), errors for missing files. |

### What this project does NOT do

Checked against the "Boundary" part of the brief (section 2):

- P4 only reads and presents data. It never changes the input CSV files and never corrects bad data: invalid lines are skipped and reported.
- It does not store or read card numbers, CVV codes or any payment data. The cart only prints the accepted payment methods (`Cash | Card (at the POS terminal) | QR`).
- Stock changes exist only in memory and are lost when the program exits; nothing is saved to disk.
- It does not order, transfer or forecast stock; it only reports the status of a product in one store.
- `feedback.csv` is used only by the extension (key 5). The recommendation rules and the topic table are the ones given in the brief.
- It does not use classes, pointers, `new/delete`, `map/set`, exceptions (no `stoi`), templates, lambdas or `std::sort`.

## 5. Algorithms

| Algorithm | Function | Why |
|---|---|---|
| Bubble sort (hand-written, no `std::sort`) | `sortProducts` | Sorts the catalogue by `id` (lower-case) once after `loadProducts`, so binary search can be used. Simple to write and to trace; with a small catalogue the O(n²) cost is negligible. |
| Recursive binary search | `binarySearchProduct`, called by `findProduct` | The recursive function required by the brief (session 5). Each call halves the range `[left, right]`; base cases: `left > right` returns `-1`, `products[mid].id == target` returns `mid`. It is used by every loader to check that a product exists and by keys 1–5 to find a product by id. It needs `products` sorted, which is why `loadProducts` calls `sortProducts` before returning. |
| Linear search | `findInventoryIndex`, `findBestPromotion`, duplicate check in `loadProducts` | `inventory` and `promotions` are in file order (not sorted) and a product can have several promotions, so a simple scan over all rows is the correct choice. |
| Selection sort | `sortNewestFirst` (key 5) | Sorts the feedback of one product by `timestamp`, newest first, then larger `feedbackId`. It compares timestamps, not file order. |
| Selection sort | `sortRecommendations` (key 6) | Sorts candidates by score, then higher rating, then lower price, then smaller `product_id`. |
| Whole-word keyword search | `containsWholeWord` (key 5) | A keyword such as `chat` must not match `chatty`; the characters before and after the match must not be letters or digits. Only feedback with score <= 6 can produce a topic warning, once per topic. |
| Integer-only arithmetic | `calculateFinalPrice`, `averageText`, `scoreProduct` | Money is `long long` (no floating point errors); the average is rounded half up with integers; "price <= 80% of budget" is tested as `price * 5 <= budget * 4`. |

Ids are compared in lower-case (`tolower`), so the search is case-insensitive.
