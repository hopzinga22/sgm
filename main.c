#include <stdio.h>
#include <stdlib.h>
#include <windows.h>


// Struct for Student
struct Student {
    char name[64];
    int marks;
    char grade;
    char subject[128];
};

//Function Declarations
void view_dashboard();
void add_student();
void view_position();
char grade_determiner(int marks);
void average_calculator();


char grade_determiner(int marks){
    if(marks < 40){
        return 'E';
    }
    if(marks <= 49){
        return 'D';
    }
    if(marks <= 59){
        return 'C';
    }
    if(marks <= 69){
        return 'B';
    }
    return 'A';
}

int main(){
    int choice = 0;
    while (1)
    {
        printf("---Welcome to STUDENT GRADE MANAGER---\n");
        printf("1.View dashboard\n");
        printf("2.Add Student\n");
        printf("3.View Positions\n");
        printf("4.Calculate Average\n");
        printf("5.Exit\n");
        printf("------------------------------------------------------\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            view_dashboard();
            Sleep(1 * 1000);
            break;
        case 2:
            add_student();
            break;
        case 3:
            view_position();
            Sleep(1 * 1000);
            break;    
        case 4:
            average_calculator();
            Sleep(1 * 1000);
            break;
        case 5:
            return 0;
            break;
        default:
            printf("Invalid choice\n");
            break;
        }  
    };
    return 0;
};

void view_dashboard(){
    FILE *fp = fopen("student_data.txt", "r");

    //checks if file opened
    if(fp == NULL){
        printf("No student data found.\n");
        return;
    }
    char name[64];
    int marks;
    char grade;
    char subject[128];
    while(fscanf(fp, "%63[^,],%d,%c,%127[^\n]\n", name, &marks, &grade, subject) == 4){
        printf("Name: %s\n", name);
        printf("Marks: %d\n", marks);
        printf("Grade: %c\n", grade);
        printf("Subject: %s\n", subject);
        printf("-----------------------------------------------\n");
    }
    fclose(fp);
};

void add_student(){
    char name[64];
    char grade;
    char subject[128];
    int marks;

    printf("Enter student name: ");
    scanf("%63s", name);
    printf("Enter marks: ");
    scanf("%d", &marks);
    printf("Enter subject: ");
    scanf("%127s", subject);

    grade = grade_determiner(marks);
    
    FILE *fp = fopen("student_data.txt", "a");

    //Checks if File opened
    if(fp == NULL){
        printf("Error opening file.\n");
        return;
    }
    fprintf(fp, "%s,%d,%c,%s\n", name, marks, grade, subject);
    fclose(fp);
    printf("Student added successfully.\n");
};

void view_position(){
    FILE *fp = fopen("student_data.txt", "r");
    FILE *fp_data = fopen("student_leaderboard.txt", "w");

    // check if file opened
    if(fp == NULL || fp_data == NULL){
        printf("Error opening file.\n");
        return;
    }

    struct Student students[100];
    int count = 0;

    while (count < 100 && fscanf(fp, "%63[^,],%d,%c,%127[^\n]\n", students[count].name, &students[count].marks, &students[count].grade, students[count].subject) == 4) {
        count++;
    }

    // Sort by marks descending
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].marks < students[j + 1].marks) {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    // Display in CSV format
    printf("Name,Marks,Grade,Subject\n");
    for (int i = 0; i < count; i++) {
        printf("%s,%d,%c,%s\n", students[i].name, students[i].marks, students[i].grade, students[i].subject);
        fprintf(fp_data, "%s,%d,%c,%s\n", students[i].name, students[i].marks, students[i].grade, students[i].subject);
    }

    printf("Leaderboard updated successfully.\n");

    // Clean up
    fclose(fp);
    fclose(fp_data);

    return;
};


void average_calculator() {
    FILE *fp = fopen("student_data.txt", "r");
    
    if (fp == NULL) {
        printf("No student data found.\n");
        return;
    }
    
    char name[64];
    int marks;
    char grade;
    char subject[128];
    int total_marks = 0;
    int student_count = 0;
    
    while (fscanf(fp, "%63[^,],%d,%c,%127[^\n]\n", name, &marks, &grade, subject) == 4) {
        total_marks += marks;
        student_count++;
    }
    
    fclose(fp);
    
    if (student_count == 0) {
        printf("No students found to calculate average.\n");
    } else {
        double average = (double)total_marks / student_count;
        printf("Average marks of %d students: %.2f\n", student_count, average);
    }
}