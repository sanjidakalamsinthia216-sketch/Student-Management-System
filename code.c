#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define MAX_COURSES 15
#define FILE_NAME "students_v2.data"

typedef struct {
    float grade;
    int credits;
} Course;

typedef struct {
    int id;
    char name[50];
    int courseCount;
    Course courses[MAX_COURSES];
} Student;

Student info[MAX];
int count = 0;

void readLine(char *line, int size) {
    if (!fgets(line, size, stdin)) {
        exit(0);
    }

    if (strchr(line, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    line[strcspn(line, "\r\n")] = '\0';
}

int readInt(const char *prompt, int min, int max) {
    char line[100], extra;
    int value;

    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));

        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }

        printf("Enter a number between %d and %d.\n", min, max);
    }
}

float readGrade(void) {
    char line[100], extra;
    float grade;

    while (1) {
        printf("Enter grade points (0-4): ");
        readLine(line, sizeof(line));

        if (sscanf(line, "%f %c", &grade, &extra) == 1 &&
            grade >= 0 && grade <= 4) {
            return grade;
        }

        printf("Invalid grade points.\n");
    }
}

float calculateGPA(Student s) {
    float totalPoints = 0;
    int totalCredits = 0;

    for (int i = 0; i < s.courseCount; i++) {
        totalPoints += s.courses[i].grade * s.courses[i].credits;
        totalCredits += s.courses[i].credits;
    }

    if (totalCredits == 0) {
        return 0;
    }

    return totalPoints / totalCredits;
}

int findStudent(int id) {
    for (int i = 0; i < count; i++) {
        if (info[i].id == id) {
            return i;
        }
    }

    return -1;
}

void saveData(void) {
    FILE *file = fopen(FILE_NAME, "wb");

    if (file == NULL) {
        printf("Error saving data.\n");
        return;
    }

    int success = fwrite(info, sizeof(Student), count, file) == (size_t)count;

    if (fclose(file) != 0) {
        success = 0;
    }

    if (!success) {
        printf("Error writing data to file.\n");
    }
}

void loadData(void) {
    FILE *file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        return;
    }

    count = (int)fread(info, sizeof(Student), MAX, file);

    if (ferror(file)) {
        printf("Error reading data.\n");
        count = 0;
    }

    fclose(file);
}

void readDetails(Student *s) {
    while (1) {
        printf("Enter name: ");
        readLine(s->name, sizeof(s->name));

        if (strlen(s->name) > 0) {
            break;
        }

        printf("Name cannot be empty.\n");
    }

    s->courseCount = readInt("Number of courses: ", 1, MAX_COURSES);

    for (int i = 0; i < s->courseCount; i++) {
        printf("\nCourse %d\n", i + 1);

        s->courses[i].grade = readGrade();

        s->courses[i].credits =
            readInt("Enter credit hours: ", 1, 30);
    }
}

void addStudent(void) {
    if (count >= MAX) {
        printf("Student list is full.\n");
        return;
    }

    int id = readInt("Enter student ID: ", 1, 999999999);

    if (findStudent(id) != -1) {
        printf("ID already exists.\n");
        return;
    }

    Student s = {0};

    s.id = id;
    readDetails(&s);

    info[count++] = s;

    saveData();

    printf("\nStudent added successfully.\n");
}

void viewStudent(Student s) {
    printf("ID   : %d\n", s.id);
    printf("Name : %s\n", s.name);
    printf("GPA  : %.2f\n", calculateGPA(s));
}

void displayStudents(void) {
    if (count == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n===== STUDENT RECORDS =====\n");

    for (int i = 0; i < count; i++) {
        viewStudent(info[i]);
        printf("---------------------------\n");
    }
}


void searchStudent(void) {
    int id = readInt("Enter ID to search: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nStudent found!\n");
    viewStudent(info[index]);
}

void updateStudent(void) {
    int id = readInt("Enter ID to edit: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nEnter new student details:\n");

    readDetails(&info[index]);

    saveData();

    printf("\nStudent updated successfully.\n");
}

void deleteStudent(void) {
    int id = readInt("Enter ID to delete: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        info[i] = info[i + 1];
    }

    count--;

    saveData();

    printf("Student deleted successfully.\n");
}

void sortStudents(void) {
    if (count < 2) {
        printf("Not enough students to sort.\n");
        return;
    }

    Student temp;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            if (calculateGPA(info[j]) < calculateGPA(info[j + 1])) {

                temp = info[j];
                info[j] = info[j + 1];
                info[j + 1] = temp;
            }
        }
    }

    saveData();

    printf("\nStudents sorted by GPA successfully.\n");

    displayStudents();
}

int main(void) {
    int choice;

    loadData();

    do {
        printf("\n\t\tSTUDENT MANAGEMENT SYSTEM\t\t\n");
        printf("  1. Add Student\n");
        printf("  2. Display Students\n");
        printf("  3. Search Student\n");
        printf("  4. Edit Student\n");
        printf("  5. Delete Student\n");
        printf("  6. Sort Students by GPA\n");
        printf("  7. Exit\n");

        choice = readInt("Enter your choice: ", 1, 7);

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                sortStudents();
                break;

            case 7:
                printf("Exiting the program.\n");
                break;
        }

    } while (choice != 7);

    return 0;
}