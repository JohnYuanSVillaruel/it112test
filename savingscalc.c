#include <stdio.h>
#include <string.h>

// Function declarations
void displayHeader();
void saveRecord(float goalAmount, float startingSavings, float weeklyDeposit,
                int weekCount, float finalSavings, float monthsEquivalent);
void showHistory();

int main() {
    char runAgain;
    char viewHistoryChoice;

    // Outer loop to run the entire program again if the user chooses 'y'
    do {
        float goalAmount = 0.0;
        float currentSavings = -1.0;
        float startingSavings = 0.0;
        float weeklyDeposit = 0.0;
        int weekCount = 0;

        // Array to store weekly totals sequentially during simulation
        float weeklyTotals[1000];

        displayHeader();
        // Asks the user for the history
        printf("Do you want to view saved history? (y/n): ");
        scanf(" %c", &viewHistoryChoice);
        if (viewHistoryChoice == 'y' || viewHistoryChoice == 'Y') {
            showHistory();
        }
        // 1. Get and validate Target Goal
        while (goalAmount <= 0) {
            printf("Enter your target savings goal ($): ");
            if (scanf("%f", &goalAmount) != 1) {
                printf("[Error] Invalid input. Please enter a valid number.\n");
                while (getchar() != '\n'); // Clear buffer
            } else if (goalAmount <= 0) {
                printf("[Error] Goal amount must be greater than zero.\n");
            }
        }

        // 2. Get and validate Current Savings
        while (currentSavings < 0) {
            printf("Enter your current starting savings ($): ");
            if (scanf("%f", &currentSavings) != 1) {
                printf("[Error] Invalid input. Please enter a valid number.\n");
                while (getchar() != '\n');
            } else if (currentSavings < 0) {
                printf("[Error] Current savings cannot be negative.\n");
            }
        }

        startingSavings = currentSavings;

        // Check if goal is already met
        if (currentSavings >= goalAmount) {
            printf("\nCongratulations! You have already reached or exceeded your goal!\n");
            saveRecord(goalAmount, startingSavings, 0.0, 0, currentSavings, 0.0);
        } else {
            // 3. Get and validate Weekly Deposit
            while (weeklyDeposit <= 0) {
                printf("Enter how much you plan to save each week ($): ");
                if (scanf("%f", &weeklyDeposit) != 1) {
                    printf("[Error] Invalid input. Please enter a valid number.\n");
                    while (getchar() != '\n');
                } else if (weeklyDeposit <= 0) {
                    printf("[Error] Weekly deposit must be greater than zero.\n");
                }
            }

            printf("\n-----------------------------------\n");
            printf("        SIMULATING YOUR SAVINGS     \n");
            printf("-----------------------------------\n");

            // Inner loop: Runs week-by-week until goal is met
            while (currentSavings < goalAmount && weekCount < 1000) {
                weekCount++;

                // Arithmetic operations: Adding weekly deposit and updating total
                currentSavings += weeklyDeposit;

                // Record weekly total in array
                weeklyTotals[weekCount - 1] = currentSavings;

                printf("Week %d: Saved $%.2f | Total: $%.2f\n",
                       weekCount, weeklyDeposit, weeklyTotals[weekCount - 1]);

                // Milestone check
                if (currentSavings >= goalAmount / 2 && currentSavings - weeklyDeposit < goalAmount / 2) {
                    printf(" >> Milestone Reached: You are halfway to your goal!\n");
                }
            }

            // Final Summary Report
            float monthsEquivalent = weekCount / 4.0;

            printf("-----------------------------------\n");
            printf("          SAVINGS COMPLETE         \n");
            printf("-----------------------------------\n");
            printf("Target Goal:      $%.2f\n", goalAmount);
            printf("Starting Savings: $%.2f\n", startingSavings);
            printf("Weekly Deposit:   $%.2f\n", weeklyDeposit);
            printf("Total Weeks:      %d weeks\n", weekCount);
            printf("Final Savings:    $%.2f\n", currentSavings);
            printf("Approx. Time:     ~%.1f months (assuming 4 wks/mo)\n", monthsEquivalent);

            // Append this run's summary sequentially to the text file
            saveRecord(goalAmount, startingSavings, weeklyDeposit,
                       weekCount, currentSavings, monthsEquivalent);
        }

        // Ask user if they want to calculate another goal
        printf("===================================\n");
        printf("Do you want to calculate another goal? (y/n): ");
        scanf(" %c", &runAgain); // Note the space before %c to catch trailing newlines
        printf("\n\n");

    } while (runAgain == 'y' || runAgain == 'Y');

    printf("Thank you for using the Personal Savings Goal Calculator. Goodbye!\n");
    return 0;
}

// Function definition
void displayHeader() {
    printf("===================================\n");
    printf("  PERSONAL SAVINGS GOAL CALCULATOR \n");
    printf("===================================\n");
}

// Appends one record per line sequentially in the order created
void saveRecord(float goalAmount, float startingSavings, float weeklyDeposit,
                int weekCount, float finalSavings, float monthsEquivalent) {
    FILE *fp = fopen("savings_history.txt", "a");
    if (fp == NULL) {
        printf("[Error] Unable to open savings_history.txt for writing.\n");
        return;
    }

    fprintf(fp, "%.2f %.2f %.2f %d %.2f %.1f\n",
            goalAmount, startingSavings, weeklyDeposit,
            weekCount, finalSavings, monthsEquivalent);

    fclose(fp);
    printf("[Saved] Record added to savings_history.txt\n");
}

// Reads and prints saved records sequentially from first to last
void showHistory() {
    FILE *fp = fopen("savings_history.txt", "r");
    if (fp == NULL) {
        printf("\n[Info] No saved history found yet.\n\n");
        return;
    }

    char line[200];
    float goal, start, deposit, finalAmt, months;
    int weeks;
    int recordNum = 0;

    printf("\n===================================\n");
    printf("           SAVED HISTORY           \n");
    printf("===================================\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) {
            continue;
        }

        if (sscanf(line, "%f %f %f %d %f %f",
                   &goal, &start, &deposit, &weeks, &finalAmt, &months) == 6) {
            recordNum++;
            printf("Record #%d | Goal: $%.2f | Start: $%.2f | Weekly: $%.2f | Weeks: %d | Final: $%.2f (~%.1f mos)\n",
                   recordNum, goal, start, deposit, weeks, finalAmt, months);
        }
    }

    if (recordNum == 0) {
        printf("History file is empty.\n");
    }

    fclose(fp);
    printf("\n");
}