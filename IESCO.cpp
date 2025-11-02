#include <stdio.h>

#define ROWS 3
#define COLS 3

#define POWER 0
#define OVERLOAD 1
#define MAINTENANCE 2

void updateSector(int grid[ROWS][COLS], int row, int col, int bit, int value);
void querySector(int grid[ROWS][COLS], int row, int col);
void runDiagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0};
    int choice, row, col, bit, value;

    do {
        printf("\n--- IESCO Power Grid Monitoring ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter row (0-%d) and column (0-%d): ", ROWS-1, COLS-1);
                scanf("%d %d", &row, &col);
                printf("Select Flag: 0=Power, 1=Overload, 2=Maintenance: ");
                scanf("%d", &bit);
                printf("Enter value (1=Set, 0=Clear): ");
                scanf("%d", &value);
                updateSector(grid, row, col, bit, value);
                break;

            case 2:
                printf("Enter row (0-%d) and column (0-%d): ", ROWS-1, COLS-1);
                scanf("%d %d", &row, &col);
                querySector(grid, row, col);
                break;

            case 3:
                runDiagnostic(grid);
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}


void updateSector(int grid[ROWS][COLS], int row, int col, int bit, int value) {
    if (value == 1)
        grid[row][col] |= (1 << bit);    
    else
        grid[row][col] &= ~(1 << bit);   
    printf("Sector [%d][%d] updated successfully.\n", row, col);
}

void querySector(int grid[ROWS][COLS], int row, int col) {
    int status = grid[row][col];
    printf("\nSector [%d][%d] Status Report:\n", row, col);
    printf("Power Status: %s\n", (status & (1 << POWER)) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & (1 << OVERLOAD)) ? "OVERLOADED" : "NORMAL");
    printf("Maintenance Required: %s\n", (status & (1 << MAINTENANCE)) ? "YES" : "NO");
}

void runDiagnostic(int grid[ROWS][COLS]) {
    int overloadCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int status = grid[i][j];
            if (status & (1 << OVERLOAD))
                overloadCount++;
            if (status & (1 << MAINTENANCE))
                maintenanceCount++;
        }
    }

    printf("\nSystem Diagnostic Report:\n");
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Maintenance Required: %d\n", maintenanceCount);
}

