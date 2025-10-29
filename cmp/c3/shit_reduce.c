#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 100

// Grammar:
// E → E + E | E - E | E * E | E / E | E ^ E | i

void print_step(char stack[], char input[], int i, const char *action) {
    printf("%-20s %-20s %-10s\n", stack, input + i, action);
}

// Try to reduce by grammar rules
int reduce(char stack[], int *top) {
    // Try to match handles from right to left
    if (*top >= 0 && stack[*top] == 'i') {
        stack[*top] = 'E';
        return 1;
    }
    else if (*top >= 2 && stack[*top] == 'E' &&
            (stack[*top - 1] == '+' || stack[*top - 1] == '-' ||
             stack[*top - 1] == '*' || stack[*top - 1] == '/' ||
             stack[*top - 1] == '^') &&
             stack[*top - 2] == 'E') {
        *top -= 2;
        stack[*top] = 'E';
        return 1;
    }
    return 0;
}

int main() {
    char stack[SIZE], input[SIZE];
    int top = -1, i = 0;

    printf("Enter the expression (use i for operand, end with $): ");
    scanf("%s", input);

    printf("\n%-20s %-20s %-10s\n", "STACK", "INPUT", "ACTION");

    do {
        // Shift the next symbol
        stack[++top] = input[i];
        stack[top + 1] = '\0';
        print_step(stack, input, i + 1, "Shift");
        i++;

        // Try to reduce as much as possible
        int reduced = 1;
        while (reduced) {
            reduced = reduce(stack, &top);
            if (reduced) {
                stack[top + 1] = '\0';
                print_step(stack, input, i, "Reduce");
            }
        }
    } while (input[i - 1] != '$' && input[i] != '\0');

    // Final check
    if (strcmp(stack, "E$") == 0 || strcmp(stack, "E") == 0)
        printf("\nExpression Accepted ✅\n");
    else
        printf("\nExpression Rejected ❌\n");

    return 0;
}
