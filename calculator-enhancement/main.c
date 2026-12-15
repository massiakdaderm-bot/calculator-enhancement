#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_HISTORY 50

char history[MAX_HISTORY][100];
int historyCount = 0;

void addToHistory(const char *record) {
    int i;
    if (historyCount < MAX_HISTORY) {
        strcpy(history[historyCount], record);
        historyCount++;
    } else {
        for (i = 1; i < MAX_HISTORY; i++) {
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[MAX_HISTORY - 1], record);
    }
}

void showHistory() {
    int i;
    printf("\n===== HISTORIQUE DES OPERATIONS =====\n");
    if (historyCount == 0) {
        printf("Aucune operation enregistree pour le moment.\n");
    } else {
        for (i = 0; i < historyCount; i++) {
            printf("%d) %s\n", i + 1, history[i]);
        }
    }
    printf("=====================================\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(const char *prompt, int *value) {
    printf("%s", prompt);
    if (scanf("%d", value) != 1) {
        clearInputBuffer();
        return 0;
    }
    clearInputBuffer();
    return 1;
}

int readDouble(const char *prompt, double *value) {
    printf("%s", prompt);
    if (scanf("%lf", value) != 1) {
        clearInputBuffer();
        return 0;
    }
    clearInputBuffer();
    return 1;
}

int main() {
    int choice;
    double num1, num2, result;
    int int1, int2, modRes, i;
    unsigned long long fact;
    char record[100];

    while (1) {
        printf("\n===== SIMPLE CALCULATOR v2 =====\n");
        printf("1. Add\n");
        printf("2. Subtract\n");
        printf("3. Multiply\n");
        printf("4. Divide\n");
        printf("5. Modulus\n");
        printf("6. Power\n");
        printf("7. Square Root\n");
        printf("8. Factorial\n");
        printf("9. Even / Odd Check\n");
        printf("10. Show History (Historique)\n");
        printf("11. Exit\n");

        if (!readInt("Enter your choice: ", &choice) || choice < 1 || choice > 11) {
            printf("Invalid choice! Please select 1-11.\n");
            continue;
        }

        if (choice == 11) {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }

        if (choice == 10) {
            showHistory();
            continue;
        }

        switch (choice) {
            case 1:
                if (!readDouble("Enter first number: ", &num1) || !readDouble("Enter second number: ", &num2)) {
                    printf("Error: Invalid number input!\n");
                    break;
                }
                result = num1 + num2;
                printf("Result = %.2lf\n", result);
                sprintf(record, "%.2lf + %.2lf = %.2lf", num1, num2, result);
                addToHistory(record);
                break;

            case 2:
                if (!readDouble("Enter first number: ", &num1) || !readDouble("Enter second number: ", &num2)) {
                    printf("Error: Invalid number input!\n");
                    break;
                }
                result = num1 - num2;
                printf("Result = %.2lf\n", result);
                sprintf(record, "%.2lf - %.2lf = %.2lf", num1, num2, result);
                addToHistory(record);
                break;

            case 3:
                if (!readDouble("Enter first number: ", &num1) || !readDouble("Enter second number: ", &num2)) {
                    printf("Error: Invalid number input!\n");
                    break;
                }
                result = num1 * num2;
                printf("Result = %.2lf\n", result);
                sprintf(record, "%.2lf * %.2lf = %.2lf", num1, num2, result);
                addToHistory(record);
                break;

            case 4:
                if (!readDouble("Enter first number: ", &num1) || !readDouble("Enter second number: ", &num2)) {
                    printf("Error: Invalid number input!\n");
                    break;
                }
                if (num2 == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                } else {
                    result = num1 / num2;
                    printf("Result = %.2lf\n", result);
                    sprintf(record, "%.2lf / %.2lf = %.2lf", num1, num2, result);
                    addToHistory(record);
                }
                break;

            case 5:
                if (!readInt("Enter first integer: ", &int1) || !readInt("Enter second integer: ", &int2)) {
                    printf("Error: Invalid integer input!\n");
                    break;
                }
                if (int2 == 0) {
                    printf("Error: Modulus by zero is not allowed.\n");
                } else {
                    modRes = int1 % int2;
                    printf("Result = %d\n", modRes);
                    sprintf(record, "%d %% %d = %d", int1, int2, modRes);
                    addToHistory(record);
                }
                break;

            case 6:
                if (!readDouble("Enter base: ", &num1) || !readDouble("Enter exponent: ", &num2)) {
                    printf("Error: Invalid number input!\n");
                    break;
                }
                result = pow(num1, num2);
                printf("Result = %.2lf\n", result);
                sprintf(record, "%.2lf ^ %.2lf = %.2lf", num1, num2, result);
                addToHistory(record);
                break;

            case 7:
                if (!readDouble("Enter a number: ", &num1)) {
                    printf("Error: Invalid number input!\n");
                    break;
                }
                if (num1 < 0) {
                    printf("Error: Square root of negative number is not real.\n");
                } else {
                    result = sqrt(num1);
                    printf("Result = %.2lf\n", result);
                    sprintf(record, "sqrt(%.2lf) = %.2lf", num1, result);
                    addToHistory(record);
                }
                break;

            case 8:
                if (!readInt("Enter a positive integer: ", &int1)) {
                    printf("Error: Invalid integer input!\n");
                    break;
                }
                if (int1 < 0) {
                    printf("Error: Factorial of a negative number doesn't exist.\n");
                } else if (int1 > 20) {
                    printf("Error: Number too large (max 20).\n");
                } else {
                    fact = 1;
                    for (i = 1; i <= int1; ++i) {
                        fact *= i;
                    }
                    printf("Result = %llu\n", fact);
                    sprintf(record, "%d! = %llu", int1, fact);
                    addToHistory(record);
                }
                break;

            case 9:
                if (!readInt("Enter an integer: ", &int1)) {
                    printf("Error: Invalid integer input!\n");
                    break;
                }
                if (int1 % 2 == 0) {
                    printf("%d is Even.\n", int1);
                    sprintf(record, "%d -> Even", int1);
                } else {
                    printf("%d is Odd.\n", int1);
                    sprintf(record, "%d -> Odd", int1);
                }
                addToHistory(record);
                break;
        }
    }

    return 0;
}
