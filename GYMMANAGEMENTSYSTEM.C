#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Structures
typedef struct {
    int id;
    char name[50];
    int age;
    char gender[10];
    char plan[20];
} Member;

typedef struct {
    int id;
    char name[50];
    char specialty[50];
} Trainer;

// Function prototypes
void addMember();
void viewMembers();
void searchMember();
void deleteMember();

void addTrainer();
void viewTrainers();
void searchTrainer();
void deleteTrainer();

void menu();

// File names
const char *memberFile = "members.dat";
const char *trainerFile = "trainers.dat";

// Main function
int main() {
    menu();
    return 0;
}

// Menu function
void menu() {
    int choice;
    while (1) {
        printf("\n====== Gym Management System ======\n");
        printf("1. Add Member\n");
        printf("2. View Members\n");
        printf("3. Search Member\n");
        printf("4. Delete Member\n");
        printf("5. Add Trainer\n");
        printf("6. View Trainers\n");
        printf("7. Search Trainer\n");
        printf("8. Delete Trainer\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addMember(); break;
            case 2: viewMembers(); break;
            case 3: searchMember(); break;
            case 4: deleteMember(); break;
            case 5: addTrainer(); break;
            case 6: viewTrainers(); break;
            case 7: searchTrainer(); break;
            case 8: deleteTrainer(); break;
            case 9: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// Function to add a member
void addMember() {
    FILE *fp = fopen(memberFile, "ab");
    if (!fp) {
        printf("Cannot open file.\n");
        return;
    }

    Member m;
    printf("Enter Member ID: ");
    scanf("%d", &m.id);
    printf("Enter Name: ");
    scanf(" %[^\n]", m.name);
    printf("Enter Age: ");
    scanf("%d", &m.age);
    printf("Enter Gender: ");
    scanf("%s", m.gender);
    printf("Enter Plan (Monthly/Quarterly/Yearly): ");
    scanf("%s", m.plan);

    fwrite(&m, sizeof(Member), 1, fp);
    fclose(fp);
    printf("Member added successfully!\n");
}

// Function to view all members
void viewMembers() {
    FILE *fp = fopen(memberFile, "rb");
    if (!fp) {
        printf("No members found.\n");
        return;
    }

    Member m;
    printf("\n--- Members List ---\n");
    while (fread(&m, sizeof(Member), 1, fp)) {
        printf("ID: %d, Name: %s, Age: %d, Gender: %s, Plan: %s\n",
            m.id, m.name, m.age, m.gender, m.plan);
    }
    fclose(fp);
}

// Function to search a member
void searchMember() {
    FILE *fp = fopen(memberFile, "rb");
    if (!fp) {
        printf("No members found.\n");
        return;
    }

    int searchId;
    printf("Enter Member ID to search: ");
    scanf("%d", &searchId);

    Member m;
    int found = 0;
    while (fread(&m, sizeof(Member), 1, fp)) {
        if (m.id == searchId) {
            printf("ID: %d, Name: %s, Age: %d, Gender: %s, Plan: %s\n",
                m.id, m.name, m.age, m.gender, m.plan);
            found = 1;
            break;
        }
    }

    if (!found) printf("Member not found.\n");
    fclose(fp);
}

// Function to delete a member
void deleteMember() {
    FILE *fp = fopen(memberFile, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    int deleteId;
    printf("Enter Member ID to delete: ");
    scanf("%d", &deleteId);

    Member m;
    int found = 0;
    while (fread(&m, sizeof(Member), 1, fp)) {
        if (m.id != deleteId) {
            fwrite(&m, sizeof(Member), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(memberFile);
    rename("temp.dat", memberFile);

    if (found) printf("Member deleted successfully.\n");
    else printf("Member not found.\n");
}

// Functions for trainers (similar to members)
void addTrainer() {
    FILE *fp = fopen(trainerFile, "ab");
    if (!fp) { printf("Cannot open file.\n"); return; }

    Trainer t;
    printf("Enter Trainer ID: ");
    scanf("%d", &t.id);
    printf("Enter Name: ");
    scanf(" %[^\n]", t.name);
    printf("Enter Specialty: ");
    scanf(" %[^\n]", t.specialty);

    fwrite(&t, sizeof(Trainer), 1, fp);
    fclose(fp);
    printf("Trainer added successfully!\n");
}

void viewTrainers() {
    FILE *fp = fopen(trainerFile, "rb");
    if (!fp) { printf("No trainers found.\n"); return; }

    Trainer t;
    printf("\n--- Trainers List ---\n");
    while (fread(&t, sizeof(Trainer), 1, fp)) {
        printf("ID: %d, Name: %s, Specialty: %s\n",
            t.id, t.name, t.specialty);
    }
    fclose(fp);
}

void searchTrainer() {
    FILE *fp = fopen(trainerFile, "rb");
    if (!fp) { printf("No trainers found.\n"); return; }

    int searchId;
    printf("Enter Trainer ID to search: ");
    scanf("%d", &searchId);

    Trainer t;
    int found = 0;
    while (fread(&t, sizeof(Trainer), 1, fp)) {
        if (t.id == searchId) {
            printf("ID: %d, Name: %s, Specialty: %s\n",
                t.id, t.name, t.specialty);
            found = 1;
            break;
        }
    }

    if (!found) printf("Trainer not found.\n");
    fclose(fp);
}

void deleteTrainer() {
    FILE *fp = fopen(trainerFile, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) { printf("Error opening file.\n"); return; }

    int deleteId;
    printf("Enter Trainer ID to delete: ");
    scanf("%d", &deleteId);

    Trainer t;
    int found = 0;
    while (fread(&t, sizeof(Trainer), 1, fp)) {
        if (t.id != deleteId) {
            fwrite(&t, sizeof(Trainer), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);
    remove(trainerFile);
    rename("temp.dat", trainerFile);

    if (found) printf("Trainer deleted successfully.\n");
    else printf("Trainer not found.\n");
}
