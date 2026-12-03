MARKDOWN
# T06 - bestPromotion(productId, quantity, promotions)

Input: productId (string), quantity (integer, >= 1), promotions (list, each has productId, minQuantity, percent; may be empty). Output: best = index of the applicable promotion with the highest percent, or -1 (no promotion applies).

![Flowchart T06](T06-best-promotion.drawio.png)

Pseudocode:
  
    best = -1
    bestPercent = -1
    FOR each promotion i IN promotions
        IF promotions[i].productId = productId
           AND quantity >= promotions[i].minQuantity
           AND promotions[i].percent > bestPercent THEN
            best = i
            bestPercent = promotions[i].percent
    RETURN best

# T06 - finalPrice(price, quantity, discountPercent)

Input: price (number, >= 0), quantity (integer, >= 1), discountPercent (number, 0 to 100; 0 = no discount). Output: result = price * quantity after discount (number, >= 0).

![Flowchart T06](T06-final-price.drawio.png)

Pseudocode:
    
    result = price * quantity * (100 - discountPercent) / 100
    RETURN result


   
