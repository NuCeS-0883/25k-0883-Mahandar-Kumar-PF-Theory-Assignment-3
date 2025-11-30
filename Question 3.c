#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct employee {
    int ID;
    char name[50];
    char designation[50];
    float salary;
};

void displaydetails(struct employee Employee[], int n) {
    printf("\n%-10s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-10d %-20s %-20s %-10.2f\n",
               Employee[i].ID,
               Employee[i].name,
               Employee[i].designation,
               Employee[i].salary);
    }
}

void highestsalary(struct employee Employee[], int n) {
    int max = 0;
    for (int i = 1; i < n; i++) {
        if (Employee[i].salary > Employee[max].salary) {
            max = i;
        }
    }
    printf("\nThe employee with highest salary is:\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
           Employee[max].ID,
           Employee[max].name,
           Employee[max].designation,
           Employee[max].salary);
}

void searchEmployee(struct employee Employee[], int n, char *query) {
    int found = 0;
    int isNumber = 1;
    for (int i = 0; query[i] != '\0'; i++) {
        if (query[i] < '0' || query[i] > '9') {
            isNumber = 0;
            break;
        }
    }
    if (isNumber) { 
        int id = atoi(query);
        for (int i = 0; i < n; i++) {
            if (Employee[i].ID == id) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       Employee[i].ID,
                       Employee[i].name,
                       Employee[i].designation,
                       Employee[i].salary);
                found = 1;
                break;
            }
        }
    } else { 
        for (int i = 0; i < n; i++) {
            if (strcmp(Employee[i].name, query) == 0) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       Employee[i].ID,
                       Employee[i].name,
                       Employee[i].designation,
                       Employee[i].salary);
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        printf("\nEmployee not found.\n");
    }
}

int main() {
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);
    getchar(); 

    struct employee Employee[n];
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &Employee[i].ID);
        getchar(); 

        printf("Name: ");
        fgets(Employee[i].name, sizeof(Employee[i].name), stdin);
        Employee[i].name[strcspn(Employee[i].name, "\n")] = '\0'; 

        printf("Designation: ");
        fgets(Employee[i].designation, sizeof(Employee[i].designation), stdin);
        Employee[i].designation[strcspn(Employee[i].designation, "\n")] = '\0'; 

        printf("Salary: ");
        scanf("%f", &Employee[i].salary);
        getchar(); 
    }

    displaydetails(Employee, n);
    highestsalary(Employee, n);

    char query[50];
    printf("\nEnter employee ID or Name to search: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0'; 

    searchEmployee(Employee, n, query);

    return 0;
}

