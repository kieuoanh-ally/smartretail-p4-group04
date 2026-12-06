# T06 - checkInventory(storeId, inventory, products)

Input: products (list of products sorted by ID), target (string, Product ID to search for), left and right (integer indices defining the search range).

Output: Returns the index of the product matching the target ID, or -1 if the product is not found.

![Flowchart T06](T06-best-promotion.drawio.png)

Pseudocode:

	READ productId, quantity
	SET best  = -1
	SET bestPercent = -1
	FOR each promotion i in promotions
		IF promotion[i].productId = productId
	AND quantity >= promotion[i].minQuantity
	AND promotion[i].percent > bestPercent THEN
			SET best = i
			SET bestPercent = promotion[i].percent
		END IF
	END FOR
	RETURN best

