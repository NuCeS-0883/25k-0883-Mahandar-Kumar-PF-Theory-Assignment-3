#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILENAME "members.dat"

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[10];
    char registrationDate[11]; 
    char interest[10];         
} Student;

Student *students = NULL;     
size_t studentCount = 0;       
size_t studentCapacity = 0;    

void *safeMalloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void *safeRealloc(void *ptr, size_t size) {
    void *temp = realloc(ptr, size);
    if (!temp) {
        fprintf(stderr, "Memory reallocation failed!\n");
        exit(EXIT_FAILURE);
    }
    return temp;
}
void ensureCapacity() {
    if (studentCount >= studentCapacity) {
        size_t newCap = studentCapacity == 0 ? 10 : studentCapacity * 2;
        students = safeRealloc(students, newCap * sizeof(Student));
        studentCapacity = newCap;
    }
}

void loadDatabase(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        return;
    }

    Student temp;
    while (fread(&temp, sizeof(Student), 1, f) == 1) {
        ensureCapacity();
        students[studentCount++] = temp;
    }

    fclose(f);
}

void saveDatabase(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file '%s' for writing!\n", filename);
        return;
    }

    if (fwrite(students, sizeof(Student), studentCount, f) != studentCount) {
        fprintf(stderr, "Error writing to file '%s'\n", filename);
    }

    fclose(f);
}

int studentIDExists(int id) {
    for (size_t i = 0; i < studentCount; i++) {
        if (students[i].studentID == id)
            return 1;
    }
    return 0;
}

void addStudent() {
    Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);
    getchar(); 

    if (studentIDExists(s.studentID)) {
        printf("Student ID already exists!\n");
        return;
    }

    printf("Enter Full Name: ");
    fgets(s.fullName, sizeof(s.fullName), stdin);
    s.fullName[strcspn(s.fullName, "\n")] = '\0';

    printf("Enter Batch (CS, SE, Cyber Security, AI): ");
    fgets(s.batch, sizeof(s.batch), stdin);
    s.batch[strcspn(s.batch, "\n")] = '\0';

    printf("Enter Membership Type (IEEE/ACM): ");
    fgets(s.membershipType, sizeof(s.membershipType), stdin);
    s.membershipType[strcspn(s.membershipType, "\n")] = '\0';

    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.registrationDate, sizeof(s.registrationDate), stdin);
    s.registrationDate[strcspn(s.registrationDate, "\n")] = '\0';

    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(s.interest, sizeof(s.interest), stdin);
    s.interest[strcspn(s.interest, "\n")] = '\0';

    ensureCapacity();
    students[studentCount++] = s;

    saveDatabase(FILENAME);
    printf("Student added successfully.\n");
}

void updateStudent() {
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    getchar();

    for (size_t i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            printf("Updating Student: %s\n", students[i].fullName);

            printf("Enter new Batch (current: %s): ", students[i].batch);
            fgets(students[i].batch, sizeof(students[i].batch), stdin);
            students[i].batch[strcspn(students[i].batch, "\n")] = '\0';

            printf("Enter new Membership Type (current: %s): ", students[i].membershipType);
            fgets(students[i].membershipType, sizeof(students[i].membershipType), stdin);
            students[i].membershipType[strcspn(students[i].membershipType, "\n")] = '\0';

            saveDatabase(FILENAME);
            printf("Student updated successfully.\n");
            return;
        }
    }
    printf("Student ID not found.\n");
}

void deleteStudent() {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);
    getchar();

    for (size_t i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            for (size_t j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            saveDatabase(FILENAME);
            printf("Student deleted successfully.\n");
            return;
        }
    }
    printf("Student ID not found.\n");
}

void displayAll() {
    printf("ID\tName\tBatch\tMembership\tRegDate\tInterest\n");
    printf("-------------------------------------------------------------\n");
    for (size_t i = 0; i < studentCount; i++) {
        printf("%d\t%s\t%s\t%s\t%s\t%s\n",
               students[i].studentID,
               students[i].fullName,
               students[i].batch,
               students[i].membershipType,
               students[i].registrationDate,
               students[i].interest);
    }
}

void batchReport() {
    char batch[20];
    char interest[10];
    printf("Enter Batch for report: ");
    fgets(batch, sizeof(batch), stdin);
    batch[strcspn(batch, "\n")] = '\0';

    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(interest, sizeof(interest), stdin);
    interest[strcspn(interest, "\n")] = '\0';

    printf("ID\tName\tBatch\tMembership\tRegDate\tInterest\n");
    printf("-------------------------------------------------------------\n");
    for (size_t i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, batch) == 0 &&
            strcmp(students[i].interest, interest) == 0) {
            printf("%d\t%s\t%s\t%s\t%s\t%s\n",
                   students[i].studentID,
                   students[i].fullName,
                   students[i].batch,
                   students[i].membershipType,
                   students[i].registrationDate,
                   students[i].interest);
        }
    }
}

void stressTest() {
    const char *names[] = {
        "Ali", "Sara", "Ahmed", "Fatima", "Zain", "Hina", "Omar",
        "Ayesha", "Bilal", "Noor", "Hassan", "Maryam"
    };
    const char *batches[] = {"CS", "SE", "Cyber Security", "AI"};
    const char *memberships[] = {"IEEE", "ACM"};
    const char *interests[] = {"IEEE", "ACM", "Both"};

    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        Student s;
        s.studentID = 1000 + rand() % 9000;
        snprintf(s.fullName, sizeof(s.fullName), "%s", names[rand() % 12]);
        snprintf(s.batch, sizeof(s.batch), "%s", batches[rand() % 4]);
        snprintf(s.membershipType, sizeof(s.membershipType), "%s", memberships[rand() % 2]);
        snprintf(s.registrationDate, sizeof(s.registrationDate), "2025-%02d-%02d", 1 + rand() % 12, 1 + rand() % 28);
        snprintf(s.interest, sizeof(s.interest), "%s", interests[rand() % 3]);

        if (!studentIDExists(s.studentID)) {
            ensureCapacity();
            students[studentCount++] = s;
        }
    }

    saveDatabase(FILENAME);
    printf("Stress test: Added 20 random students.\n");
}

void freeMemory() {
    free(students);
    students = NULL;
    studentCount = 0;
    studentCapacity = 0;
}

void menu() {
    int choice;
    while (1) {
        printf("\n1. Register Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Batch-wise Report\n");
        printf("6. Stress Test (Add Random 20 Students)\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: displayAll(); break;
            case 5: batchReport(); break;
            case 6: stressTest(); break;
            case 7:
                saveDatabase(FILENAME);
                freeMemory();
                printf("Exiting.\n");
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

int main() {
    loadDatabase(FILENAME);
    menu();
    return 0;
}

