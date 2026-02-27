#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100 // Maximum number of students allowed

// Define the student structure
struct student {
    int id;
    char name[30];
    char date_of_birth[11];
    char father_name[30];
    char mother_name[30];
    char contact_number[15];
    char email[50];
    char address[50];
    struct student *next;
};

struct student *head = NULL;
int student_count = 0;

// Stack for tracking recently added students
struct stack {
    struct student *data[MAX_STUDENTS];
    int top;
};

// Initialize the stack
struct stack recent_additions = {.top = -1};

// Function to push a student onto the stack
void push(struct stack *s, struct student *student) {
    if (s->top >= MAX_STUDENTS - 1) {
        printf("\nStack is full. Cannot track more additions.\n");
        return;
    }
    s->data[++s->top] = student;
}

// Function to pop a student from the stack
struct student *pop(struct stack *s) {
    if (s->top < 0) {
        printf("\nStack is empty.\n");
        return NULL;
    }
    return s->data[s->top--];
}

// Function to add a student
void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("\nMaximum student limit reached. Cannot add more students.\n");
        return;
    }

    struct student *temp = (struct student *)malloc(sizeof(struct student));
    temp->id = ++student_count;
    printf("\nEnter name of the student: ");
    getchar(); // Clear buffer
    scanf("%[^\n]s", temp->name);
    getchar();
    printf("Enter the date of birth (DD/MM/YYYY): ");
    scanf("%s", temp->date_of_birth);
    getchar();
    printf("Enter father's name: ");
    scanf("%[^\n]s", temp->father_name);
    getchar();
    printf("Enter mother's name: ");
    scanf("%[^\n]s", temp->mother_name);
    getchar();
    printf("Enter contact number: ");
    scanf("%s", temp->contact_number);
    getchar();
    printf("Enter email: ");
    scanf("%s", temp->email);
    getchar();
    printf("Enter address: ");
    scanf("%[^\n]s", temp->address);
    getchar();

    temp->next = head;
    head = temp;

    // Push the new student onto the recent additions stack
    push(&recent_additions, temp);
    printf("\nStudent added successfully! ID: %d\n", temp->id);
}

// Function to display all students
void display_all_students() {
    if (head == NULL) {
        printf("\nNo records: Linked list is empty!\n");
        return;
    }

    struct student *temp = head;
    printf("\nAll Students:\n");
    while (temp != NULL) {
        printf("\nID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nDate of Birth: %s", temp->date_of_birth);
        printf("\nFather's Name: %s", temp->father_name);
        printf("\nMother's Name: %s", temp->mother_name);
        printf("\nContact Number: %s", temp->contact_number);
        printf("\nEmail: %s", temp->email);
        printf("\nAddress: %s", temp->address);
        printf("\n------------------------\n");
        temp = temp->next;
    }
}

// Function to view the last student added
void view_last_added() {
    struct student *last_added = pop(&recent_additions);
    if (last_added != NULL) {
        printf("\nLast Added Student:");
        printf("\nID: %d", last_added->id);
        printf("\nName: %s", last_added->name);
        printf("\nDate of Birth: %s", last_added->date_of_birth);
        printf("\nFather's Name: %s", last_added->father_name);
        printf("\nMother's Name: %s", last_added->mother_name);
        printf("\nContact Number: %s", last_added->contact_number);
        printf("\nEmail: %s", last_added->email);
        printf("\nAddress: %s\n", last_added->address);
    } else {
        printf("\nNo recent additions available.\n");
    }
}

// Function to search for a student by ID
void search_student_by_id(int id) {
    struct student *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nStudent Found:");
            printf("\nID: %d", temp->id);
            printf("\nName: %s", temp->name);
            printf("\nDate of Birth: %s", temp->date_of_birth);
            printf("\nFather's Name: %s", temp->father_name);
            printf("\nMother's Name: %s", temp->mother_name);
            printf("\nContact Number: %s", temp->contact_number);
            printf("\nEmail: %s", temp->email);
            printf("\nAddress: %s\n", temp->address);
            return;
        }
        temp = temp->next;
    }
    printf("\nStudent with ID %d not found.\n", id);
}

// Function to update a student's information
void update_student_info(int id) {
    struct student *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nUpdating details for Student ID: %d", id);
            printf("\nEnter new name: ");
            getchar();
            scanf("%[^\n]s", temp->name);
            printf("Enter new date of birth (DD/MM/YYYY): ");
            scanf("%s", temp->date_of_birth);
            getchar();
            printf("Enter new father's name: ");
            scanf("%[^\n]s", temp->father_name);
            getchar();
            printf("Enter new mother's name: ");
            scanf("%[^\n]s", temp->mother_name);
            getchar();
            printf("Enter new contact number: ");
            scanf("%s", temp->contact_number);
            getchar();
            printf("Enter new email: ");
            scanf("%s", temp->email);
            getchar();
            printf("Enter new address: ");
            scanf("%[^\n]s", temp->address);
            printf("\nStudent information updated successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("\nStudent with ID %d not found.\n", id);
}

int main() {
    int choice, id;

    do {
        printf("\n********** Main Menu **********");
        printf("\n1. Add Student");
        printf("\n2. Display All Students");
        printf("\n3. View Last Added Student");
        printf("\n4. Search Student by ID");
        printf("\n5. Update Student Information");
        printf("\n0. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_all_students();
                break;
            case 3:
                view_last_added();
                break;
            case 4:
                printf("\nEnter Student ID to search: ");
                scanf("%d", &id);
                search_student_by_id(id);
                break;
            case 5:
                printf("\nEnter Student ID to update: ");
                scanf("%d", &id);
                update_student_info(id);
                break;
            case 0:
                printf("\nExiting Program. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice, please input a valid number.\n");
        }
    } while (choice != 0);

    return 0;
}
