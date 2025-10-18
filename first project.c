#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

// Define student structure
typedef struct {
    int id;
    char name[100];
    int age;
    float grade;
} Student;

// Function declarations
void add_student(Student* students, int* count);
void delete_student(Student* students, int* count, int id);
void modify_student(Student* students, int count, int id);
void display_students(Student* students, int count);
void save_to_file(Student* students, int count);
void load_from_file(Student* students, int* count);
void sort_students(Student* students, int count);
int search_student(Student* students, int count, int id);

// Main function
int main() {
    Student students[MAX_STUDENTS];
    int student_count = 0;

    // Load existing students from file
    load_from_file(students, &student_count);

    int choice;
    do {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n");
        printf("2. Delete Student\n");
        printf("3. Modify Student\n");
        printf("4. Display Students\n");
        printf("5. Save and Exit\n");
        printf("6. Sort Students by ID\n");
        printf("7. Search Student by ID\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_student(students, &student_count);
                break;
            case 2: {
                int id;
                printf("Enter student ID to delete: ");
                scanf("%d", &id);
                delete_student(students, &student_count, id);
                break;
            }
            case 3: {
                int id;
                printf("Enter student ID to modify: ");
                scanf("%d", &id);
                modify_student(students, student_count, id);
                break;
            }
            case 4:
                display_students(students, student_count);
                break;
            case 5:
                save_to_file(students, student_count);
                printf("Data saved. Exiting...\n");
                break;
            case 6:
                sort_students(students, student_count);
                break;
            case 7: {
                int id;
                printf("Enter student ID to search: ");
                scanf("%d", &id);
                int index = search_student(students, student_count, id);
                if (index != -1) {
                    printf("Student found: %d, %s, Age: %d, Grade: %.2f\n",
                           students[index].id, students[index].name,
                           students[index].age, students[index].grade);
                } else {
                    printf("Student with ID %d not found.\n", id);
                }
                break;
            }
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to add a student
void add_student(Student* students, int* count) {
    if (*count >= MAX_STUDENTS) {
        printf("Cannot add more students. Limit reached.\n");
        return;
    }

    Student new_student;
    printf("Enter student ID: ");
    scanf("%d", &new_student.id);
    getchar(); // clear newline
    printf("Enter student name: ");
    fgets(new_student.name, sizeof(new_student.name), stdin);
    new_student.name[strcspn(new_student.name, "\n")] = 0;
    printf("Enter student age: ");
    scanf("%d", &new_student.age);
    printf("Enter student grade: ");
    scanf("%f", &new_student.grade);

    students[*count] = new_student;
    (*count)++;
    printf("Student added successfully.\n");
}

// Function to delete a student
void delete_student(Student* students, int* count, int id) {
    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            for (int j = i; j < *count - 1; j++) {
                students[j] = students[j + 1];
            }
            (*count)--;
            printf("Student with ID %d deleted successfully.\n", id);
            return;
        }
    }
    printf("Student with ID %d not found.\n", id);
}

// Function to modify a student
void modify_student(Student* students, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            getchar(); // clear newline
            printf("Enter new name: ");
            fgets(students[i].name, sizeof(students[i].name), stdin);
            students[i].name[strcspn(students[i].name, "\n")] = 0;
            printf("Enter new age: ");
            scanf("%d", &students[i].age);
            printf("Enter new grade: ");
            scanf("%f", &students[i].grade);
            printf("Student updated successfully.\n");
            return;
        }
    }
    printf("Student with ID %d not found.\n", id);
}

// Function to display all students
void display_students(Student* students, int count) {
    if (count == 0) {
        printf("No students to display.\n");
        return;
    }

    printf("\n--- List of Students ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Age: %d, Grade: %.2f\n",
               students[i].id, students[i].name,
               students[i].age, students[i].grade);
    }
}

// Function to save students to file
void save_to_file(Student* students, int count) {
    FILE* file = fopen("students.dat", "wb");
    if (!file) {
        printf("Error opening file to save.\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, file);
    fwrite(students, sizeof(Student), count, file);
    fclose(file);
}

// Function to load students from file
void load_from_file(Student* students, int* count) {
    FILE* file = fopen("students.dat", "rb");
    if (!file) {
        printf("No previous data found.\n");
        return;
    }

    fread(count, sizeof(int), 1, file);
    fread(students, sizeof(Student), *count, file);
    fclose(file);
}

// Function to sort students by ID
void sort_students(Student* students, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (students[i].id > students[j].id) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
    printf("Students sorted by ID.\n");
}

// Function to search for a student by ID
int search_student(Student* students, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}
