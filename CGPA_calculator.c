#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Student {
    int sap_id;
    int roll_no;
    char name[30];
    char phone[15];
    char email[40];
    int year;
    int semester;
    float sgpa[8];
    float cgpa;
};

struct Student students[MAX];
int count = 0;

void addStudent();
void displayAll();
void searchStudent();
void deleteStudent();
void sortBySAP();
void sortByName();
void calculateCGPA(struct Student *s);
void averageCGPAbyYear();

int main() {
    int choice;

    while(1) {
        printf("\n---- Student Record System ----\n");
        printf("1. Add Student\n");
        printf("2. Search Student\n");
        printf("3. Display All\n");
        printf("4. Calculate CGPA for All\n");
        printf("5. Average CGPA by Year\n");
        printf("6. Delete Student\n");
        printf("7. Sort by SAP ID\n");
        printf("8. Sort by Name\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: searchStudent(); break;
            case 3: displayAll(); break;
            case 4:
                for(int i=0;i<count;i++) {
                    calculateCGPA(&students[i]);
                }
                printf("CGPA calculated.\n");
                break;
            case 5: averageCGPAbyYear(); break;
            case 6: deleteStudent(); break;
            case 7: sortBySAP(); displayAll(); break;
            case 8: sortByName(); displayAll(); break;
            case 9: exit(0);
            default: printf("Invalid choice.\n");
        }
    }

    return 0;
}

void addStudent() {
    if(count >= MAX) {
        printf("No more space.\n");
        return;
    }

    struct Student s;

    printf("Enter SAP ID: ");
    scanf("%d", &s.sap_id);

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll_no);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Phone Number: ");
    scanf("%s", s.phone);

    printf("Enter Email: ");
    scanf("%s", s.email);

    printf("Enter Year (1-4): ");
    scanf("%d", &s.year);

    printf("Enter Semester (1-8): ");
    scanf("%d", &s.semester);

    printf("Enter SGPA for all 8 semesters:\n");
    for(int i=0;i<8;i++) {
        printf("SGPA %d: ", i+1);
        scanf("%f", &s.sgpa[i]);
    }

    calculateCGPA(&s);

    students[count++] = s;

    printf("Student added.\n");
}

void searchStudent() {
    int sap;
    printf("SAP ID to search: ");
    scanf("%d", &sap);

    for(int i=0;i<count;i++) {
        if(students[i].sap_id == sap) {
            printf("\nStudent Found:\n");
            printf("SAP ID: %d\n", students[i].sap_id);
            printf("Roll No: %d\n", students[i].roll_no);
            printf("Name: %s\n", students[i].name);
            printf("Phone: %s\n", students[i].phone);
            printf("Email: %s\n", students[i].email);
            printf("Year: %d\n", students[i].year);
            printf("Semester: %d\n", students[i].semester);
            printf("CGPA: %.2f\n", students[i].cgpa);
            return;
        }
    }

    printf("Not found.\n");
}

void displayAll() {
    if(count == 0) {
        printf("No records.\n");
        return;
    }

    for(int i=0;i<count;i++) {
        printf("\nStudent %d:\n", i+1);
        printf("SAP ID: %d\n", students[i].sap_id);
        printf("Roll No: %d\n", students[i].roll_no);
        printf("Name: %s\n", students[i].name);
        printf("Phone: %s\n", students[i].phone);
        printf("Email: %s\n", students[i].email);
        printf("Year: %d\n", students[i].year);
        printf("Semester: %d\n", students[i].semester);
        printf("CGPA: %.2f\n", students[i].cgpa);
    }
}

void calculateCGPA(struct Student *s) {
    float sum = 0;
    for(int i=0;i<8;i++) {
        sum += s->sgpa[i];
    }
    s->cgpa = sum / 8.0;
}

void averageCGPAbyYear() {
    float total[5] = {0};
    int num[5] = {0};

    for(int i=0;i<count;i++) {
        int y = students[i].year;
        total[y] += students[i].cgpa;
        num[y]++;
    }

    for(int y=1;y<=4;y++) {
        if(num[y] > 0) {
            printf("Year %d Avg CGPA: %.2f\n", y, total[y]/num[y]);
        } else {
            printf("Year %d: No data.\n", y);
        }
    }
}

void deleteStudent() {
    int sap;
    printf("Enter SAP ID to delete: ");
    scanf("%d", &sap);

    for(int i=0;i<count;i++) {
        if(students[i].sap_id == sap) {
            for(int j=i; j<count-1; j++) {
                students[j] = students[j+1];
            }
            count--;
            printf("Deleted.\n");
            return;
        }
    }

    printf("Not found.\n");
}

void sortBySAP() {
    for(int i=0;i<count-1;i++) {
        for(int j=i+1;j<count;j++) {
            if(students[i].sap_id > students[j].sap_id) {
                struct Student t = students[i];
                students[i] = students[j];
                students[j] = t;
            }
        }
    }
    printf("Sorted by SAP ID.\n");
}

void sortByName() {
    for(int i=0;i<count-1;i++) {
        for(int j=i+1;j<count;j++) {
            if(strcmp(students[i].name, students[j].name) > 0) {
                struct Student t = students[i];
                students[i] = students[j];
                students[j] = t;
            }
        }
    }
    printf("Sorted by Name.\n");
}