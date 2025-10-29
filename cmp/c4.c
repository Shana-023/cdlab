#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 100

char expr[SIZE];
int tempCount = 1;

// Stack for operators and operands
char opStack[SIZE];
int top = -1;

void push(char c) {
    opStack[++top] = c;
}

char pop() {
    if (top == -1) return '\0';
    return opStack[top--];
}

char peek() {
    if (top == -1) return '\0';
    return opStack[top];
}

// Determine operator precedence
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Generate three-address code
void generate(char op, char a, char b, char *res) {
    printf("t%d = %c %c %c\n", tempCount, a, op, b);
    *res = 't';
    tempCount++;
}

// Convert infix to postfix for evaluation
void infixToPostfix(char infix[], char postfix[]) {
    int i, k = 0;
    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isalnum(c)) {
            postfix[k++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && peek() != '(')
                postfix[k++] = pop();
            pop(); // remove '('
        } else {
            while (top != -1 && precedence(peek()) >= precedence(c))
                postfix[k++] = pop();
            push(c);
        }
    }
    while (top != -1)
        postfix[k++] = pop();
    postfix[k] = '\0';
}

void generateTAC(char postfix[], char lhs) {
    char stack[SIZE];
    int sp = -1;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isalnum(c)) {
            stack[++sp] = c;
        } else {
            char b = stack[sp--];
            char a = stack[sp--];
            printf("t%d = %c %c %c\n", tempCount, a, c, b);
            stack[++sp] = '0' + tempCount; // push temporary variable
            tempCount++;
        }
    }

    printf("%c = t%d\n", lhs, tempCount - 1);
}

int main() {
    char lhs, infix[SIZE], postfix[SIZE];

    printf("Enter expression (e.g., a = b + c * d): ");
    scanf("%s", expr);

    // Split into LHS and RHS
    char *equalPos = strchr(expr, '=');
    if (equalPos == NULL) {
        printf("Invalid expression! Must contain '='\n");
        return 1;
    }

    lhs = expr[0];
    strcpy(infix, equalPos + 1);

    // Convert infix to postfix
    infixToPostfix(infix, postfix);

    printf("\nIntermediate Code (Three Address Code):\n");
    generateTAC(postfix, lhs);

    return 0;
}
