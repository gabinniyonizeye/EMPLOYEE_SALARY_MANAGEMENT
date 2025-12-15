/* q2_manager.c
   Employee Salary Management System (array-based)
   Menu:
    1. Enter Records (Minimum 10 Required)
    2. Display All Records
    3. Sort Records in Ascending Order  (Bubble Sort)
    4. Sort Records in Descending Order (Selection Sort)
    5. Search for a Record by ID
    6. Re-sort Records (Reapply Last Sorting Option)
    7. Exit
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 500
#define NAME_LEN 100

typedef struct {
    int id;
    char name[NAME_LEN];
    double salary;
} Employee;

Employee records[MAX_RECORDS];
int record_count = 0;
/* current_sort: 0 = none, 1 = ascending(bubble), 2 = descending(selection) */
int current_sort = 0;

/* Utility to flush remaining input until newline */
void flush_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Read a line into buffer (removes trailing newline) */
void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* Check if an ID already exists; returns index or -1 */
int find_by_id(int id) {
    for (int i = 0; i < record_count; ++i) {
        if (records[i].id == id) return i;
    }
    return -1;
}

/* Input records until at least min_required is reached.
   If record_count >= min_required, allow user to add more or return. */
void enter_records(int min_required) {
    printf("\n--- Enter Records ---\n");
    while (record_count < min_required) {
        if (record_count >= MAX_RECORDS) {
            printf("Reached maximum capacity (%d). Cannot add more.\n", MAX_RECORDS);
            return;
        }
        printf("Record #%d (required)\n", record_count + 1);
        int id;
        while (1) {
            printf(" Enter ID (integer): ");
            if (scanf("%d", &id) != 1) {
                printf(" Invalid input. Try again.\n");
                flush_stdin();
                continue;
            }
            flush_stdin();
            if (find_by_id(id) >= 0) {
                printf(" ID already exists. Please enter a unique ID.\n");
                continue;
            }
            break;
        }
        char name[NAME_LEN];
        printf(" Enter Name: ");
        read_line(name, NAME_LEN);
        double salary;
        while (1) {
            printf(" Enter Salary (numeric): ");
            if (scanf("%lf", &salary) != 1) {
                printf(" Invalid input. Try again.\n");
                flush_stdin();
                continue;
            }
            flush_stdin();
            if (salary < 0) {
                printf(" Salary cannot be negative. Try again.\n");
                continue;
            }
            break;
        }
        records[record_count].id = id;
        strncpy(records[record_count].name, name, NAME_LEN-1);
        records[record_count].name[NAME_LEN-1] = '\0';
        records[record_count].salary = salary;
        record_count++;
        printf(" Record added. Total records: %d\n", record_count);
    }

    /* If we already have the required number, allow user to add more optionally */
    while (1) {
        printf("\nYou currently have %d records. Do you want to add more? (y/n): ", record_count);
        char ans = getchar();
        flush_stdin();
        if (ans == 'y' || ans == 'Y') {
            if (record_count >= MAX_RECORDS) {
                printf("Cannot add more records (capacity reached).\n");
                break;
            }
            printf("Record #%d (optional)\n", record_count + 1);
            int id;
            while (1) {
                printf(" Enter ID (integer): ");
                if (scanf("%d", &id) != 1) {
                    printf(" Invalid input. Try again.\n");
                    flush_stdin();
                    continue;
                }
                flush_stdin();
                if (find_by_id(id) >= 0) {
                    printf(" ID already exists. Please enter a unique ID.\n");
                    continue;
                }
                break;
            }
            char name[NAME_LEN];
            printf(" Enter Name: ");
            read_line(name, NAME_LEN);
            double salary;
            while (1) {
                printf(" Enter Salary (numeric): ");
                if (scanf("%lf", &salary) != 1) {
                    printf(" Invalid input. Try again.\n");
                    flush_stdin();
                    continue;
                }
                flush_stdin();
                if (salary < 0) {
                    printf(" Salary cannot be negative. Try again.\n");
                    continue;
                }
                break;
            }
            records[record_count].id = id;
            strncpy(records[record_count].name, name, NAME_LEN-1);
            records[record_count].name[NAME_LEN-1] = '\0';
            records[record_count].salary = salary;
            record_count++;
            printf(" Record added. Total records: %d\n", record_count);
        } else if (ans == 'n' || ans == 'N') {
            break;
        } else {
            printf("Please answer y or n.\n");
        }
    }
}

/* Display all records in table form */
void display_all() {
    if (record_count == 0) {
        printf("\nNo records to display.\n");
        return;
    }
    printf("\n--- Employee Records (Total: %d) ---\n", record_count);
    printf("%-6s %-10s %-30s %12s\n", "Index", "ID", "Name", "Salary");
    printf("----------------------------------------------------------------------------\n");
    for (int i = 0; i < record_count; ++i) {
        printf("%-6d %-10d %-30s %12.2f\n", i + 1, records[i].id, records[i].name, records[i].salary);
    }
}

/* Bubble sort ascending by salary */
void bubble_sort_ascending() {
    if (record_count < 2) return;
    for (int i = 0; i < record_count - 1; ++i) {
        int swapped = 0;
        for (int j = 0; j < record_count - 1 - i; ++j) {
            if (records[j].salary > records[j+1].salary) {
                Employee tmp = records[j];
                records[j] = records[j+1];
                records[j+1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    current_sort = 1;
}

/* Selection sort descending by salary */
void selection_sort_descending() {
    if (record_count < 2) return;
    for (int i = 0; i < record_count - 1; ++i) {
        int max_idx = i;
        for (int j = i + 1; j < record_count; ++j) {
            if (records[j].salary > records[max_idx].salary) {
                max_idx = j;
            }
        }
        if (max_idx != i) {
            Employee tmp = records[i];
            records[i] = records[max_idx];
            records[max_idx] = tmp;
        }
    }
    current_sort = 2;
}

/* Reapply last sort */
void reapply_sort() {
    if (current_sort == 1) {
        bubble_sort_ascending();
        printf("\nReapplied: Bubble Sort (Ascending by Salary).\n");
    } else if (current_sort == 2) {
        selection_sort_descending();
        printf("\nReapplied: Selection Sort (Descending by Salary).\n");
    } else {
        printf("\nNo previous sorting has been performed yet.\n");
    }
}

/* Search by ID and display if found */
void search_and_display() {
    if (record_count == 0) {
        printf("\nNo records available to search.\n");
        return;
    }
    int id;
    printf("\nEnter ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf(" Invalid input.\n");
        flush_stdin();
        return;
    }
    flush_stdin();
    int idx = find_by_id(id);
    if (idx == -1) {
        printf("Record with ID %d not found.\n", id);
    } else {
        printf("\nFound record:\n");
        printf(" ID: %d\n Name: %s\n Salary: %.2f\n", records[idx].id, records[idx].name, records[idx].salary);
    }
}

/* Display menu */
void show_menu() {
    printf("\n===== MANAGEMENT SYSTEM MENU =====\n");
    printf("1. Enter Records (Minimum 10 Required)\n");
    printf("2. Display All Records\n");
    printf("3. Sort Records in Ascending Order  (Bubble Sort)\n");
    printf("4. Sort Records in Descending Order (Selection Sort)\n");
    printf("5. Search for a Record by ID\n");
    printf("6. Re-sort Records (Reapply Last Sorting Option)\n");
    printf("7. Exit\n");
    printf("==================================\n");
    printf("Enter your choice: ");
}

int main(void) {
    printf("Employee Salary Management System\n");
    printf("You must enter at least 10 records before using other operations.\n");

    int choice;
    while (1) {
        show_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice input. Exiting.\n");
            break;
        }
        flush_stdin();

        switch (choice) {
            case 1:
                enter_records(10);
                break;
            case 2:
                display_all();
                break;
            case 3:
                if (record_count < 1) {
                    printf("No records to sort. Enter records first.\n");
                } else {
                    bubble_sort_ascending();
                    printf("Records sorted in ascending order (Bubble Sort).\n");
                }
                break;
            case 4:
                if (record_count < 1) {
                    printf("No records to sort. Enter records first.\n");
                } else {
                    selection_sort_descending();
                    printf("Records sorted in descending order (Selection Sort).\n");
                }
                break;
            case 5:
                search_and_display();
                break;
            case 6:
                reapply_sort();
                break;
            case 7:
                printf("Exiting program. Goodbye.\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a number from 1 to 7.\n");
        }
    }

    return 0;
}
