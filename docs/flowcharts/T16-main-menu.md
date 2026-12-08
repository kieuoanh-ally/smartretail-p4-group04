# T16 - main()

Input: data_folder (string) and store_id (string, optional, default "S001") from the command line; menu option (read from the user).

Output: shows the menu until 0 is chosen or input ends (EOF); calls the function for the chosen option; prints an error for a missing file or an invalid option.

![Flowchart T16](T16-main-menu.drawio.png)

Pseudocode:

    START main with argc and argv

    IF there are fewer than 2 or more than 3 arguments THEN
        PRINT the usage message to the error stream
        RETURN 1

    SET folder to the first argument, without any trailing "/" or "\"
    IF folder is empty THEN
        PRINT "Error: data folder must not be empty." to the error stream
        RETURN 1

    SET storeId to "S001"
    IF there are exactly 3 arguments THEN
        SET storeId to the second argument, trimmed and converted to upper case
    IF storeId is empty THEN
        SET storeId to "S001"

    LOAD the products file from the folder into products
    LOAD the inventory file from the folder into inventory
    LOAD the promotions file from the folder into promotions
    SET ok to true only if all three files were loaded

    IF ok is false THEN
        PRINT "Cannot start: a required data file is missing" to the error stream
        RETURN 1

    LOAD the feedback file from the folder into feedbacks
    IF the feedback file could not be loaded THEN
        PRINT a warning to the error stream that key 5 will report no feedback

    REPEAT forever
        SHOW the menu for storeId

        READ one line from the keyboard
        IF the input has ended (EOF) THEN
            PRINT "End of input. Goodbye."
            RETURN 0

        CONVERT the line to a whole number called option
        IF the line is not a valid number THEN
            SET option to -1

        SET stillRunning to true

        IF option is 1 THEN
            SET stillRunning to the result of Search Product
        ELSE IF option is 2 THEN
            SET stillRunning to the result of Check Inventory
        ELSE IF option is 3 THEN
            SET stillRunning to the result of Check Promotion
        ELSE IF option is 4 THEN
            SET stillRunning to the result of Checkout Calculator
        ELSE IF option is 5 THEN
            SET stillRunning to the result of Feedback Summary
        ELSE IF option is 6 THEN
            SET stillRunning to the result of Recommend Product
        ELSE IF option is 0 THEN
            PRINT "Goodbye."
            RETURN 0
        ELSE
            PRINT "Invalid option:" followed by the typed line

        IF stillRunning is false THEN
            PRINT "End of input. Goodbye."
            RETURN 0
