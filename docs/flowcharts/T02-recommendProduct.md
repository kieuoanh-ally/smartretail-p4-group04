# T02 - recommendProduct(products, inventory, storeId)

Input: products, inventory (vectors), storeId (string).

Output: false if input ends (EOF), true otherwise (menu continues).

Prints the Top 3 recommended products, or an error message.

![Flowchart T02](T02-recommendProduct.drawio.png)


Pseudocode:

    READ categoryText with prompt "Category: "
    IF EOF THEN RETURN false
    categoryText = trim(categoryText)
    IF categoryText is empty THEN
        PRINT "Category must not be empty."
        RETURN true

    READ brandText with prompt "Brand (Enter to skip): "
    IF EOF THEN RETURN false
    brandText = trim(brandText)

    READ budgetText with prompt "Budget (VND): "
    IF EOF THEN RETURN false

    digits = budgetText with every ',' removed
    IF NOT toLongLong(digits, budget)
       OR budget <= 0
       OR budget > 1000000000000 THEN
        PRINT "Budget must be a whole number of VND, greater than 0 (up to 1,000,000,000,000)."
        RETURN true

    category = tolower(categoryText)
    brand = tolower(brandText)
    candidates = empty list
    categoryExists = false

    FOR i = 0 TO products.size() - 1
        IF tolower(products[i].category) = category THEN
            categoryExists = true
        IF products[i].price > budget THEN
            CONTINUE                      
        r.productIndex = i
        r.score = scoreProduct(products[i], category, brand, budget)
        ADD r TO candidates

    IF candidates is empty THEN
        PRINT "No product within the budget of <budget> VND."
        RETURN true

    sortRecommendations(candidates, products)

    PRINT header (category, brand or "any brand", budget)
    IF categoryExists = false THEN
        PRINT note: no product has this category,
              scores use brand, rating and price only

    IF candidates.size() < 3 THEN shown = candidates.size()
    ELSE shown = 3

    FOR i = 0 TO shown - 1
        p = products[candidates[i].productIndex]
        PRINT rank (i + 1), p.id, p.name, formatMoney(p.price), rating, score
        stock = getStock(inventory, storeId, p.id)
        IF stock = 0 THEN PRINT "[OUT OF STOCK]"
        IF stock < 0 THEN PRINT "[NO STOCK RECORD]"
        PRINT newline

    RETURN true
