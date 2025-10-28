#include <stdio.h>

#define MAX 20

int n, symbols;
int nfa_trans[MAX][MAX][MAX]; // NFA transitions
int dfa_states[MAX][MAX];     // DFA states as sets of NFA states
int dfa_trans[MAX][MAX];      // DFA transition table
int dfa_state_count = 0;

// Function to check if two DFA states (sets) are equal
int equal(int a[], int b[]) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

// Function to check if a DFA state (set) already exists
int find_state(int state[]) {
    for (int i = 0; i < dfa_state_count; i++) {
        int same = 1;
        for (int j = 0; j < n; j++)
            if (dfa_states[i][j] != state[j])
                same = 0;
        if (same) return i;
    }
    return -1;
}

// Add a new DFA state if not existing already
int add_state(int state[]) {
    if (find_state(state) == -1) {
        for (int i = 0; i < n; i++)
            dfa_states[dfa_state_count][i] = state[i];
        dfa_state_count++;
    }
    return find_state(state);
}

// Compute move: from current DFA state on symbol
void move(int current[], int symbol, int result[]) {
    for (int i = 0; i < n; i++) result[i] = 0;

    for (int i = 0; i < n; i++) {
        if (current[i]) {
            for (int j = 0; j < n; j++) {
                if (nfa_trans[i][symbol][j])
                    result[j] = 1;
            }
        }
    }
}

int main() {
    printf("Enter number of NFA states: ");
    scanf("%d", &n);

    printf("Enter number of input symbols: ");
    scanf("%d", &symbols);

    // Initialize transitions
    for (int i = 0; i < n; i++)
        for (int s = 0; s < symbols; s++)
            for (int j = 0; j < n; j++)
                nfa_trans[i][s][j] = 0;

    int t;
    printf("Enter number of transitions: ");
    scanf("%d", &t);
    printf("Enter transitions as: from symbol to\n");
    for (int i = 0; i < t; i++) {
        int from, sym, to;
        scanf("%d %d %d", &from, &sym, &to);
        nfa_trans[from][sym][to] = 1;
    }

    // Start with DFA state {0}
    for (int i = 0; i < n; i++)
        dfa_states[0][i] = 0;
    dfa_states[0][0] = 1; // start state includes 0
    dfa_state_count = 1;

    // Subset construction
    for (int i = 0; i < dfa_state_count; i++) {
        for (int sym = 0; sym < symbols; sym++) {
            int new_state[MAX] = {0};
            move(dfa_states[i], sym, new_state);

            if (find_state(new_state) == -1) {
                add_state(new_state);
            }

            dfa_trans[i][sym] = find_state(new_state);
        }
    }

    // Print DFA transition table
    printf("\nDFA Transition Table:\n");
    for (int i = 0; i < dfa_state_count; i++) {
        printf("DFA State %d = { ", i);
        for (int j = 0; j < n; j++)
            if (dfa_states[i][j]) printf("%d ", j);
        printf("}\n");
    }

    printf("\nTransitions:\n");
    for (int i = 0; i < dfa_state_count; i++) {
        for (int sym = 0; sym < symbols; sym++) {
            printf("From state %d on input %d → %d\n", i, sym, dfa_trans[i][sym]);
        }
    }

    return 0;
}
