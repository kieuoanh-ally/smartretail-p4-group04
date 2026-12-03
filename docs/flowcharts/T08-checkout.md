MARKDOWN
# T08 - checkout(products, inventory, promotions, storeId), confirm(question)

Input: storeId (string), products (list sorted by id), inventory (list, each has storeId, productId, stock), promotions (list), productId, quantity and answer (read from the user).

Output: prints each cart line, the total and the accepted payment methods; deducts stock in memory only if the user confirms.

![Flowchart T08](T08-checkout.drawio.png)

Pseudocode:

    SET total = 0, cart = empty
	WHILE TRUE
		READ productId
IF eof THEN END
	IF product not found THEN DISPLAY “Not found” and CONTINUE
END IF
READ quantity
IF quantity not number OR quantity <= 0 THEN DISPLAY “Invalid” and CONTINUE
END IF
IF quantity already in cart + quantity > stock THEN
DISPLAY “Rejected: only X left in stock”
CONTINUE
END IF
CALL bestPromotion, finalPrice
ADD line to cart
	END WHILE

FOR each line in cart
	PRINT line
	total += finalPrice
END FOR	

DISPLAY total, accepted payment methods
READ answer (y/n)
IF answer = y
	FOR line in cart
		CALCULATE stock = stock - quantity
	END FOR
DISPLAY “Stock deducted”
	ELSE
		DISPLAY “Order canceled, stock unchanged”
	END IF

Input: question (string), answer (read from the
