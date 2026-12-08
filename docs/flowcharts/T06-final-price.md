# T06 - finalPrice(price, quantity, percent)

Input: price (long long, product price in VND), quantity (int), percent (int, discount of the best promotion; 0 = no promotion).

Output: the line price after discount (long long; integer division rounds down). Returns 0 if quantity or price is not greater than 0. A percent below 0 is treated as 0 and above 100 as 100. The multiplication is not checked for overflow, so price * quantity * (100 - percent) must fit in long long.

![Flowchart T06](T06-final-price.drawio.png)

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
