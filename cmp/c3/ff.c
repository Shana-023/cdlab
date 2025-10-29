#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

char productions[MAX][MAX];
char first[MAX][MAX];
char follow[MAX][MAX];
int numProductions;

void findFirst(char, int);
void findFollow(char);
void addToSet(char*, char);
int isTerminal(char);
int productionIndex(char);
int visitedFollow[MAX] = {0};

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &numProductions);

    printf("Enter productions (use # for epsilon, e.g., S->AB):\n");
    for (int i = 0; i < numProductions; i++) {
        scanf("%s", productions[i]);
    }

    // Compute FIRST sets
    for (int i = 0; i < numProductions; i++) {
        char nt = productions[i][0];
        findFirst(nt, i);
    }

    // Print FIRST sets
    printf("\nFIRST Sets:\n");
    for (int i = 0; i < numProductions; i++) {
        printf("FIRST(%c) = { ", productions[i][0]);
        for (int j = 0; first[i][j] != '\0'; j++)
            printf("%c ", first[i][j]);
        printf("}\n");
    }

    // Initialize FOLLOW of start symbol
    follow[0][0] = '$';
    follow[0][1] = '\0';

    // Compute FOLLOW sets
    for (int i = 0; i < numProductions; i++) {
        findFollow(productions[i][0]);
    }

    // Print FOLLOW sets
    printf("\nFOLLOW Sets:\n");
    for (int i = 0; i < numProductions; i++) {
        printf("FOLLOW(%c) = { ", productions[i][0]);
        for (int j = 0; follow[i][j] != '\0'; j++)
            printf("%c ", follow[i][j]);
        printf("}\n");
    }

    return 0;
}

// Add character to a set if not already present
void addToSet(char *set, char val) {
    for (int i = 0; set[i] != '\0'; i++)
        if (set[i] == val) return;
    int len = strlen(set);
    set[len] = val;
    set[len + 1] = '\0';
}

int isTerminal(char c) {
    return !(c >= 'A' && c <= 'Z');
}

int productionIndex(char c) {
    for (int i = 0; i < numProductions; i++)
        if (productions[i][0] == c) return i;
    return -1;
}

// Compute FIRST(X)
void findFirst(char symbol, int prodIndex) {
    int i, j;
    for (i = 0; i < numProductions; i++) {
        if (productions[i][0] == symbol) {
            for (j = 3; productions[i][j] != '\0'; j++) {
                char sym = productions[i][j];

                if (sym == '#') {
                    addToSet(first[i], '#');
                    break;
                }

                if (isTerminal(sym)) {
                    addToSet(first[i], sym);
                    break;
                } else {
                    int idx = productionIndex(sym);
                    if (idx != -1)
                        findFirst(sym, idx);

                    // Add FIRST(sym) (except epsilon) to FIRST(symbol)
                    for (int k = 0; first[idx][k] != '\0'; k++) {
                        if (first[idx][k] != '#')
                            addToSet(first[i], first[idx][k]);
                    }

                    // If epsilon in FIRST(sym), continue next symbol
                    if (strchr(first[idx], '#') == NULL)
                        break;
                }
            }
        }
    }
}

// Compute FOLLOW(X)
void findFollow(char c) {
    if (visitedFollow[productionIndex(c)]) return;
    visitedFollow[productionIndex(c)] = 1;

    for (int i = 0; i < numProductions; i++) {
        for (int j = 3; productions[i][j] != '\0'; j++) {
            if (productions[i][j] == c) {
                char next = productions[i][j + 1];
                if (next != '\0') {
                    if (isTerminal(next)) {
                        addToSet(follow[productionIndex(c)], next);
                    } else {
                        int ni = productionIndex(next);
                        // Add FIRST(next) except epsilon
                        for (int k = 0; first[ni][k] != '\0'; k++) {
                            if (first[ni][k] != '#')
                                addToSet(follow[productionIndex(c)], first[ni][k]);
                        }
                        // If FIRST(next) has epsilon, also add FOLLOW(lhs)
                        if (strchr(first[ni], '#') != NULL) {
                            findFollow(productions[i][0]);
                            int pi = productionIndex(productions[i][0]);
                            for (int k = 0; follow[pi][k] != '\0'; k++)
                                addToSet(follow[productionIndex(c)], follow[pi][k]);
                        }
                    }
                } else if (productions[i][0] != c) {
                    // At end of production, add FOLLOW(lhs)
                    findFollow(productions[i][0]);
                    int pi = productionIndex(productions[i][0]);
                    for (int k = 0; follow[pi][k] != '\0'; k++)
                        addToSet(follow[productionIndex(c)], follow[pi][k]);
                }
            }
        }
    }
}