#include <stdio.h>
#include <string.h>

#define MAX 50

// Global arrays
char states[MAX][10];
char from[MAX][10], input[MAX][10], to[MAX][10];  // Transitions
char result[MAX][10], copy[10];
int trans_count = 0;

// Function to add a state to result array
void add_state(char a[10], int i) {
    strcpy(result[i], a);
}

// Display epsilon closure
void display(int n) {
    int k = 0;
    printf("\nEpsilon closure of %s = { ", copy);
    while (k < n) {
        printf("%s ", result[k]);
        k++;
    }
    printf("}");
}

// Function to compute epsilon closure of a given state
int compute_epsilon_closure(char *state) {
    int i = 0;
    strcpy(copy, state);
    strcpy(result[i++], state);

    int changed = 1;
    while (changed) {
        changed = 0;
        for (int j = 0; j < trans_count; j++) {
            for (int k = 0; k < i; k++) {
                if (strcmp(from[j], result[k]) == 0 && strcmp(input[j], "e") == 0) {
                    int found = 0;
                    for (int m = 0; m < i; m++)
                        if (strcmp(result[m], to[j]) == 0)
                            found = 1;

                    if (!found && i < MAX) {
                        strcpy(result[i++], to[j]);
                        changed = 1;
                    }
                }
            }
        }
    }
    display(i);
    return i;
}

// Function to convert e-NFA to NFA
void convert_to_NFA(int n) {
    printf("\n\n=== NFA Transition Table (after ε-removal) ===\n");

    // Determine all unique input symbols (excluding 'e')
    char inputs[MAX][10];
    int input_count = 0;
    for (int t = 0; t < trans_count; t++) {
        if (strcmp(input[t], "e") != 0) {
            int found = 0;
            for (int i = 0; i < input_count; i++)
                if (strcmp(inputs[i], input[t]) == 0)
                    found = 1;
            if (!found)
                strcpy(inputs[input_count++], input[t]);
        }
    }

    // For each state and each input
    for (int s = 0; s < n; s++) {
        for (int a = 0; a < input_count; a++) {
            char start[10];
            strcpy(start, states[s]);

            // Step 1: ε-closure of start state
            char epsilon_closure[MAX][10];
            int ec_count = 0;

            strcpy(epsilon_closure[ec_count++], start);
            for (int i = 0; i < trans_count; i++) {
                if (strcmp(from[i], start) == 0 && strcmp(input[i], "e") == 0) {
                    strcpy(epsilon_closure[ec_count++], to[i]);
                }
            }

            // Step 2: find all moves on current input symbol
            char reachable[MAX][10];
            int reach_count = 0;

            for (int i = 0; i < ec_count; i++) {
                for (int t = 0; t < trans_count; t++) {
                    if (strcmp(from[t], epsilon_closure[i]) == 0 &&
                        strcmp(input[t], inputs[a]) == 0) {
                        int already = 0;
                        for (int k = 0; k < reach_count; k++)
                            if (strcmp(reachable[k], to[t]) == 0)
                                already = 1;
                        if (!already && reach_count < MAX)
                            strcpy(reachable[reach_count++], to[t]);
                    }
                }
            }

            // Step 3: For each reachable state, add its ε-closure
            char final_states[MAX][10];
            int final_count = 0;

            for (int i = 0; i < reach_count; i++) {
                // Add the state itself
                strcpy(final_states[final_count++], reachable[i]);

                for (int t = 0; t < trans_count; t++) {
                    if (strcmp(from[t], reachable[i]) == 0 &&
                        strcmp(input[t], "e") == 0) {
                        int found = 0;
                        for (int k = 0; k < final_count; k++)
                            if (strcmp(final_states[k], to[t]) == 0)
                                found = 1;
                        if (!found)
                            strcpy(final_states[final_count++], to[t]);
                    }
                }
            }

            // Step 4: Print transition result
            printf("\nδ(%s, %s) = { ", start, inputs[a]);
            for (int i = 0; i < final_count; i++)
                printf("%s ", final_states[i]);
            printf("}");
        }
    }
    printf("\n");
}

int main() {
    FILE *INPUT;
    INPUT = fopen("automata.txt", "r");

    if (INPUT == NULL) {
        printf("Error: cannot open automata.txt\n");
        return 1;
    }

    char state1[10], sym[10], state2[10];
    int n, k = 0;

    printf("\nEnter the number of states: ");
    scanf("%d", &n);

    printf("\nEnter the states (max 20):\n");
    for (k = 0; k < n; k++) {
        scanf("%s", states[k]);
    }

    // Read transitions
    while (fscanf(INPUT, "%s%s%s", state1, sym, state2) != EOF) {
        strcpy(from[trans_count], state1);
        strcpy(input[trans_count], sym);
        strcpy(to[trans_count], state2);
        trans_count++;
    }

    fclose(INPUT);

    // Compute epsilon closures
    printf("\n=== Epsilon Closures ===\n");
    for (k = 0; k < n; k++) {
        compute_epsilon_closure(states[k]);
    }

    // Convert to NFA
    convert_to_NFA(n);

    return 0;
}
