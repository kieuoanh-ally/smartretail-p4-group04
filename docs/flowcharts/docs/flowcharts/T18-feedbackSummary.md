# T18 - feedback(products, feedbacks, storeId)

Input: productId (string, read from the user), storeId (string), products (list sorted by id), feedbacks (list, each has feedbackId, timestamp, storeId, productId, npsScore, comment; may be empty).

Output: prints the number of feedback entries, the average score (1 decimal digit), up to 3 most recent entries and topic warnings; "Not found" if the product does not exist, or "No feedback" if there is none.

![Flowchart T18](T18-feedbackSummary.drawio.png)

Pseudocode:

    READ productId
    IF EOF THEN RETURN
    IF product not found THEN
        DISPLAY "Not found"
        RETURN
    END IF

    SET list = empty, sum = 0
    FOR each item IN feedbacks
        IF item.productId = productId AND item.storeId = storeId THEN
            ADD item to list
            sum = sum + item.npsScore
        END IF
    END FOR

    IF list is empty THEN
        DISPLAY "No feedback"
        RETURN
    END IF

    SORT list by timestamp, newest first (selection sort)
    DISPLAY size of list, sum / size of list (1 decimal digit)
    FOR first 3 items IN list (or fewer)
        DISPLAY feedbackId, npsScore, comment
    END FOR

    FOR each topic
        FOR each item IN list
            IF item.npsScore <= 6 AND item.comment contains a topic keyword (whole word) THEN
                DISPLAY "Warning: customers have complained about " + topic warning
                EXIT inner FOR
            END IF
        END FOR
    END FOR
