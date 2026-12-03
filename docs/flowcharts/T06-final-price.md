# T06 - checkInventory(storeId, inventory, products)

Input: products (list of products sorted by ID), target (string, Product ID to search for), left and right (integer indices defining the search range).

Output: Returns the index of the product matching the target ID, or -1 if the product is not found.

![Flowchart T06](T06-final-price.drawio.png)

Pseudocode:

	READ price, quantity, discountpercent
	CALCULATE result = price * quantity * (100 - discount percent) / 100
	RETURN result

