# T06 - bestPromotion(promotions, productId, quantity)

Input: promotions (list of loaded promotions), productId (string), quantity (integer, > 0).

Output: index of the promotion with the highest percent for that product (product id compared case-insensitively) with quantity >= minQuantity. On a tie the first one in the list is kept, because the comparison is strictly `>`. Returns -1 if no promotion applies.

![Flowchart T06](T06-best-promotion.drawio.png)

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
