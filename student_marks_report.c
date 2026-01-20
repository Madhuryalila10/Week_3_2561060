#include <stdio.h>
#include <string.h>

#define STUDENTS 10
#define SUBJECTS 5

struct Student {
    int rollNo;
    char name[50];
    int marks[SUBJECTS];
    int total;
    float average;
};

void calculateResults(struct Student s[]) {
    for (int i = 0; i < STUDENTS; i++) {
        s[i].total = 0;
        for (int j = 0; j < SUBJECTS; j++) {
            s[i].total += s[i].marks[j];
        }
        s[i].average = s[i].total / (float)SUBJECTS;
    }
}

void displayTable(struct Student s[]) {
    printf("\n--------------------------------------------------------------------------------------------\n");
    printf("Roll No\tName\t\tSub1\tSub2\tSub3\tSub4\tSub5\tTotal\tAverage\n");
    printf("--------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < STUDENTS; i++) {
        printf("%d\t%-10s\t", s[i].rollNo, s[i].name);
        for (int j = 0; j < SUBJECTS; j++) {
            printf("%d\t", s[i].marks[j]);
        }
        printf("%d\t%.2f\n", s[i].total, s[i].average);
    }
}

void displayTop3(struct Student s[]) {
    struct Student temp;

    // Sort by average (descending)
    for (int i = 0; i < STUDENTS - 1; i++) {
        for (int j = i + 1; j < STUDENTS; j++) {
            if (s[i].average < s[j].average) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\n🏆 Top 3 Rank Holders 🏆\n");
    for (int i = 0; i < 3; i++) {
        printf("Rank %d : %s (Average: %.2f)\n", i + 1, s[i].name, s[i].average);
    }
}

void highestSubjectMarks(struct Student s[]) {
    printf("\n📌 Highest Marks in Each Subject\n");

    for (int j = 0; j < SUBJECTS; j++) {
        int max = s[0].marks[j];
        char topper[50];
        strcpy(topper, s[0].name);

        for (int i = 1; i < STUDENTS; i++) {
            if (s[i].marks[j] > max) {
                max = s[i].marks[j];
                strcpy(topper, s[i].name);
            }
        }
        printf("Subject %d : %s (%d marks)\n", j + 1, topper, max);
    }
}

int main() {
    struct Student students[STUDENTS];

    printf("Enter Student Details\n");

    for (int i = 0; i < STUDENTS; i++) {
        printf("\nStudent %d\n", i + 1);

        printf("Roll Number: ");
        scanf("%d", &students[i].rollNo);

        printf("Name: ");
        scanf("%s", students[i].name);

        for (int j = 0; j < SUBJECTS; j++) {
            printf("Marks of Subject %d: ", j + 1);
            scanf("%d", &students[i].marks[j]);
        }
    }

    calculateResults(students);
    displayTable(students);
    displayTop3(students);
    highestSubjectMarks(students);

    return 0;
}