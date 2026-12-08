# T06 - helper functions: bestPromotion() and finalPrice()

The two functions used together to price one cart line: `bestPromotion` picks the promotion, then `finalPrice` applies its percent. Each one also has its own file: [T06-best-promotion.md](T06-best-promotion.md) and [T06-final-price.md](T06-final-price.md).

## bestPromotion(promotions, productId, quantity)

Input: promotions (list of loaded promotions), productId (string), quantity (integer, > 0).

Output: index of the promotion with the highest percent for that product (product id compared case-insensitively) with quantity >= minQuantity. On a tie the first one in the list is kept, because the comparison is strictly `>`. Returns -1 if no promotion applies.

![Flowchart T06 - bestPromotion](T06-best-promotion.drawio.png)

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

## finalPrice(price, quantity, percent)

Input: price (long long, product price in VND), quantity (int), percent (int, discount of the best promotion; 0 = no promotion).

Output: the line price after discount (long long; integer division rounds down). Returns 0 if quantity or price is not greater than 0. A percent below 0 is treated as 0 and above 100 as 100. The multiplication is not checked for overflow, so price * quantity * (100 - percent) must fit in long long.

![Flowchart T06 - finalPrice](T06-final-price.drawio.png)

Pseudocode:

    FUNCTION finalPrice(price, quantity, percent)
        IF quantity <= 0 OR price <= 0 THEN
            RETURN 0
        END IF
        IF percent < 0 THEN
            SET percent = 0
        END IF
        IF percent > 100 THEN
            SET percent = 100
        END IF
        RETURN price * quantity * (100 - percent) / 100
