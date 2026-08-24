/*
 * Q12: Student Structure - Highest Percentage
 * -----------------------------------------------
 * Defines struct Student with roll_no, name, and marks in 5
 * subjects. Accepts data for n students, calculates each student's
 * percentage, and displays the details of the student with the
 * highest percentage.
 */

#include <stdio.h>
#include <stdlib.h>

#define NUM_SUBJECTS 5

struct Student {
    int roll_no;
    char name[50];
    float marks[NUM_SUBJECTS];
    float percentage;
};

float calculatePercentage(float marks[NUM_SUBJECTS]) {
    float total = 0;
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        total += marks[i];
    }
    /* Assuming each subject is out of 100 marks */
    return (total / (NUM_SUBJECTS * 100)) * 100;
}

int main(void) {
    int n;

    printf("Enter number of students: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid number of students.\n");
        return 1;
    }

    struct Student *students = (struct Student *)malloc(n * sizeof(struct Student));
    if (students == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);

        printf("Roll number: ");
        scanf("%d", &students[i].roll_no);

        printf("Name: ");
        scanf("%s", students[i].name);

        printf("Enter marks for %d subjects:\n", NUM_SUBJECTS);
        for (int j = 0; j < NUM_SUBJECTS; j++) {
            printf("  Subject %d: ", j + 1);
            scanf("%f", &students[i].marks[j]);
        }

        students[i].percentage = calculatePercentage(students[i].marks);
    }

    /* Find student with highest percentage */
    int topIndex = 0;
    for (int i = 1; i < n; i++) {
        if (students[i].percentage > students[topIndex].percentage) {
            topIndex = i;
        }
    }

    printf("\n=== Student with Highest Percentage ===\n");
    printf("Roll No   : %d\n", students[topIndex].roll_no);
    printf("Name      : %s\n", students[topIndex].name);
    printf("Marks     : ");
    for (int j = 0; j < NUM_SUBJECTS; j++) {
        printf("%.2f ", students[topIndex].marks[j]);
    }
    printf("\nPercentage: %.2f%%\n", students[topIndex].percentage);

    free(students);
    return 0;
}