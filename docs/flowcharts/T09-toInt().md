# T09 - toInt(text, value)

Input: text (string, may have leading/trailing spaces). Output: true and value = the integer, or false if text is empty, has any non-digit character (no sign, no decimal point), or is larger than 1,000,000,000.

![Flowchart T09](T09-toInt().drawio.png)

Pseudocode:

	READ text
	IF text is empty THEN RETURN false
	END IF
	SET value = 0
	FOR each character c in text
		IF c is not a digit ('0' to '9') THEN RETURN false 
		END IF
		CALCULATE value = value * 10 + (c - '0')
		IF value > 1,000,000,000 THEN RETURN false
		END IF
	END FOR
	RETURN true, value

