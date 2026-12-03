# T05 - checkInventory(storeId, inventory, products)

Input: storeId (string), inventory (list, each has storeId, productId, quantity, minStock; may be empty), products (list sorted by id). 

Output: prints the stock status of each product in the store, or a message if the store has no inventory.

![Flowchart T05](T05_checkInventory.drawio.png)

Pseudocode:

    READ productId
	IF product not found THEN DISPLAY “Not found” and END
	GET stock of product at store
	IF stock >= 6 SET status = “AVAILABLE”
	ELSE IF stock >= 3 SET status = “LOW STOCK”
	ELSE IF stock >= 1 SET status = “CRITICAL”
	ELSE SET status = “OUT OF STOCK”
	END IF
	DISPLAY stock, status
