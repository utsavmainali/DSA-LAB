/*
 * Q13: Nested Structures - Employee with Embedded Date
 * ---------------------------------------------------------
 * Defines struct Date (day, month, year) embedded inside struct
 * Employee (emp_id, name, salary, and a Date of birth). Inputs data
 * for 5 employees and displays details of employees born in a
 * specific year (e.g., 2000).
 */

#include <stdio.h>

#define NUM_EMPLOYEES 5

struct Date {
    int day;
    int month;
    int year;
};

struct Employee {
    int emp_id;
    char name[50];
    float salary;
    struct Date dob;   /* embedded structure: date of birth */
};

int main(void) {
    struct Employee employees[NUM_EMPLOYEES];
    int targetYear;

    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        printf("\n--- Employee %d ---\n", i + 1);

        printf("Employee ID: ");
        scanf("%d", &employees[i].emp_id);

        printf("Name: ");
        scanf("%s", employees[i].name);

        printf("Salary: ");
        scanf("%f", &employees[i].salary);

        printf("Date of Birth (day month year): ");
        scanf("%d %d %d", &employees[i].dob.day,
                           &employees[i].dob.month,
                           &employees[i].dob.year);
    }

    printf("\nEnter the birth year to filter by (e.g., 2000): ");
    scanf("%d", &targetYear);

    printf("\n=== Employees born in %d ===\n", targetYear);
    int foundAny = 0;

    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        if (employees[i].dob.year == targetYear) {
            printf("\nEmployee ID : %d\n", employees[i].emp_id);
            printf("Name        : %s\n", employees[i].name);
            printf("Salary      : %.2f\n", employees[i].salary);
            printf("Date of Birth: %02d-%02d-%04d\n",
                   employees[i].dob.day,
                   employees[i].dob.month,
                   employees[i].dob.year);
            foundAny = 1;
        }
    }

    if (!foundAny) {
        printf("No employees found born in %d.\n", targetYear);
    }

    return 0;
}