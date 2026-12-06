# T02 - feedback(products, feedbacks, storeId)

Input: productId (string, read from the user), storeId (string), products (list sorted by id), feedbacks (list, each has feedbackId, timestamp, storeId, productId, npsScore, comment; may be empty).

Output: prints the number of feedback entries, the average score (1 decimal digit), up to 3 most recent entries and topic warnings; "Not found" if the product does not exist, or "No feedback" if there is none.

![Flowchart T02](T02-feedbackSummary.drawio.png)

Pseudocode:

    index = askProductIndex(products)
    IF EOF THEN RETURN false
    IF index = -1 THEN RETURN true

    SET order = empty, sum = 0
    FOR each feedback IN feedbacks
        IF feedback matches storeId and productId (ignore case) THEN
            ADD feedback to order
            sum = sum + npsScore
        END IF
    END FOR

    DISPLAY "FEEDBACK SUMMARY - " + productId
    IF order is empty THEN
        DISPLAY "No feedback yet for this product at " + storeId
        RETURN true
    END IF

    count = size of order
    DISPLAY count, average score
    SORT order newest first by timestamp, then larger feedbackId (selection sort)
    FOR first 3 entries IN order (or fewer)
        DISPLAY feedbackId, npsScore, comment or "(no comment)"
    END FOR

    rules = buildTopicRules()
    SET all topics as not flagged
    FOR each feedback IN order
        IF npsScore <= 6 THEN
            FOR each topic IN rules
                IF comment (lower case) contains a topic keyword as a whole word THEN
                    flag topic
                END IF
            END FOR
        END IF
    END FOR

    FOR each topic IN rules
        IF topic is flagged THEN
            DISPLAY "Warning: customers have complained about " + topic
        END IF
    END FOR
    RETURN true
