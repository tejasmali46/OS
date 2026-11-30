
#include <stdio.h>

int main() {
    int n, m;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resource types: ");
    scanf("%d", &m);

    int allocation[n][m], request[n][m];
    int available[m], work[m], finish[n];

    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("\nEnter Request Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &request[i][j]);
        }
    }

    printf("\nEnter Available Resources:\n");
    for (int j = 0; j < m; j++) {
        scanf("%d", &available[j]);
        work[j] = available[j];
    }

    // Initialize Finish array
    for (int i = 0; i < n; i++) {
        finish[i] = 0;
    }

    // Detect deadlock
    int found;
    do {
        found = 0;

        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int possible = 1;

                for (int j = 0; j < m; j++) {
                    if (request[i][j] > work[j]) {
                        possible = 0;
                        break;
                    }
                }

                if (possible) {
                    for (int j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                    }

                    finish[i] = 1;
                    found = 1;
                }
            }
        }
    } while (found);

    // Display result
    int deadlock = 0;

    printf("\nDeadlocked Processes: ");

    for (int i = 0; i < n; i++) {
        if (finish[i] == 0) {
            printf("P%d ", i);
            deadlock = 1;
        }
    }

    if (deadlock == 0) {
        printf("None");
        printf("\nNo Deadlock Detected.\n");
    } else {
        printf("\nDeadlock Detected!\n");
    }

    return 0;
}
