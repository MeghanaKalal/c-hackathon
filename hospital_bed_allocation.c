/*
 * Hospital Bed Allocation (C-039)
 * --------------------------------
 * Functions:
 *   1) Add wards and beds
 *   2) Admit a patient to a free bed
 *   3) Transfer or discharge a patient
 *   4) Show occupancy of every ward
 * Level up:
 *   When a ward is full, suggest another ward that has a free bed.
 *
 * Simple console program, no graphical interface.
 * Compile:  gcc hospital_bed_allocation.c -o hospital
 * Run:      ./hospital
 */

#include <stdio.h>
#include <string.h>

#define MAX_WARDS 10
#define MAX_BEDS  20
#define NAME_LEN  50

/* One bed inside a ward */
struct Bed {
    int  occupied;              /* 0 = free, 1 = occupied */
    int  patientId;             /* id of the patient in this bed */
    char patientName[NAME_LEN]; /* name of the patient */
};

/* One ward containing many beds */
struct Ward {
    char       name[NAME_LEN];
    int        totalBeds;
    struct Bed beds[MAX_BEDS];
};

struct Ward wards[MAX_WARDS];
int wardCount = 0;

/* ---------- Helper functions ---------- */

/* Read a whole line safely (so names with spaces work) */
void readLine(char *text, int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

/* Read an integer safely; keeps asking until valid */
int readInt(void) {
    char line[50];
    int value;
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, "%d", &value) == 1)
            return value;
        printf("Please enter a valid number: ");
    }
}

/* Count free beds in a ward */
int freeBeds(int w) {
    int count = 0;
    for (int i = 0; i < wards[w].totalBeds; i++)
        if (!wards[w].beds[i].occupied)
            count++;
    return count;
}

/* Find the first free bed in a ward, -1 if none */
int findFreeBed(int w) {
    for (int i = 0; i < wards[w].totalBeds; i++)
        if (!wards[w].beds[i].occupied)
            return i;
    return -1;
}

/* Find a ward by its name, -1 if not found */
int findWard(const char *name) {
    for (int i = 0; i < wardCount; i++)
        if (strcmp(wards[i].name, name) == 0)
            return i;
    return -1;
}

/* Find a patient anywhere in the hospital.
   Gives back the ward and bed through pointers. Returns 1 if found. */
int findPatient(int id, int *w, int *b) {
    for (int i = 0; i < wardCount; i++) {
        for (int j = 0; j < wards[i].totalBeds; j++) {
            if (wards[i].beds[j].occupied && wards[i].beds[j].patientId == id) {
                *w = i;
                *b = j;
                return 1;
            }
        }
    }
    return 0;
}

/* Level up: suggest another ward with a free bed.
   skipWard is the ward to ignore (the full one). */
void suggestAnotherWard(int skipWard) {
    for (int i = 0; i < wardCount; i++) {
        if (i != skipWard && freeBeds(i) > 0) {
            printf("Suggestion: ward '%s' has %d free bed(s).\n",
                   wards[i].name, freeBeds(i));
            return;
        }
    }
    printf("Sorry, no other ward has a free bed right now.\n");
}

/* ---------- Main features ---------- */

/* 1) Add a ward with some beds */
void addWard(void) {
    if (wardCount >= MAX_WARDS) {
        printf("Cannot add more wards (limit %d).\n", MAX_WARDS);
        return;
    }

    char name[NAME_LEN];
    printf("Enter ward name: ");
    readLine(name, NAME_LEN);

    if (findWard(name) != -1) {
        printf("A ward with this name already exists.\n");
        return;
    }

    printf("Enter number of beds (1-%d): ", MAX_BEDS);
    int beds = readInt();
    if (beds < 1 || beds > MAX_BEDS) {
        printf("Invalid number of beds.\n");
        return;
    }

    strcpy(wards[wardCount].name, name);
    wards[wardCount].totalBeds = beds;
    for (int i = 0; i < beds; i++)
        wards[wardCount].beds[i].occupied = 0;
    wardCount++;

    printf("Ward '%s' added with %d beds.\n", name, beds);
}

/* Add extra beds to an existing ward */
void addBeds(void) {
    char name[NAME_LEN];
    printf("Enter ward name: ");
    readLine(name, NAME_LEN);

    int w = findWard(name);
    if (w == -1) {
        printf("Ward not found.\n");
        return;
    }

    printf("How many beds to add? ");
    int extra = readInt();
    if (extra < 1 || wards[w].totalBeds + extra > MAX_BEDS) {
        printf("Invalid number. Ward can hold at most %d beds.\n", MAX_BEDS);
        return;
    }

    for (int i = wards[w].totalBeds; i < wards[w].totalBeds + extra; i++)
        wards[w].beds[i].occupied = 0;
    wards[w].totalBeds += extra;

    printf("Now ward '%s' has %d beds.\n", wards[w].name, wards[w].totalBeds);
}

/* 2) Admit a patient to a free bed */
void admitPatient(void) {
    if (wardCount == 0) {
        printf("No wards yet. Add a ward first.\n");
        return;
    }

    printf("Enter patient ID: ");
    int id = readInt();

    int w, b;
    if (findPatient(id, &w, &b)) {
        printf("This patient is already admitted in ward '%s'.\n", wards[w].name);
        return;
    }

    char patientName[NAME_LEN];
    printf("Enter patient name: ");
    readLine(patientName, NAME_LEN);

    char wardName[NAME_LEN];
    printf("Enter ward name to admit to: ");
    readLine(wardName, NAME_LEN);

    w = findWard(wardName);
    if (w == -1) {
        printf("Ward not found.\n");
        return;
    }

    b = findFreeBed(w);
    if (b == -1) {
        printf("Ward '%s' is full!\n", wards[w].name);
        suggestAnotherWard(w);   /* level up feature */
        return;
    }

    wards[w].beds[b].occupied = 1;
    wards[w].beds[b].patientId = id;
    strcpy(wards[w].beds[b].patientName, patientName);

    printf("%s admitted to ward '%s', bed %d.\n",
           patientName, wards[w].name, b + 1);
}

/* 3a) Discharge a patient */
void dischargePatient(void) {
    printf("Enter patient ID: ");
    int id = readInt();

    int w, b;
    if (!findPatient(id, &w, &b)) {
        printf("Patient not found.\n");
        return;
    }

    printf("%s discharged from ward '%s', bed %d.\n",
           wards[w].beds[b].patientName, wards[w].name, b + 1);
    wards[w].beds[b].occupied = 0;
}

/* 3b) Transfer a patient to another ward */
void transferPatient(void) {
    printf("Enter patient ID: ");
    int id = readInt();

    int oldW, oldB;
    if (!findPatient(id, &oldW, &oldB)) {
        printf("Patient not found.\n");
        return;
    }

    char wardName[NAME_LEN];
    printf("Enter ward name to transfer to: ");
    readLine(wardName, NAME_LEN);

    int newW = findWard(wardName);
    if (newW == -1) {
        printf("Ward not found.\n");
        return;
    }
    if (newW == oldW) {
        printf("Patient is already in this ward.\n");
        return;
    }

    int newB = findFreeBed(newW);
    if (newB == -1) {
        printf("Ward '%s' is full!\n", wards[newW].name);
        suggestAnotherWard(newW);   /* level up feature */
        return;
    }

    /* copy patient to new bed, then free the old bed */
    wards[newW].beds[newB].occupied = 1;
    wards[newW].beds[newB].patientId = id;
    strcpy(wards[newW].beds[newB].patientName, wards[oldW].beds[oldB].patientName);
    wards[oldW].beds[oldB].occupied = 0;

    printf("%s moved from '%s' to '%s', bed %d.\n",
           wards[newW].beds[newB].patientName,
           wards[oldW].name, wards[newW].name, newB + 1);
}

/* 4) Show occupancy of every ward */
void showOccupancy(void) {
    if (wardCount == 0) {
        printf("No wards added yet.\n");
        return;
    }

    printf("\n%-20s %-8s %-10s %-6s\n", "Ward", "Total", "Occupied", "Free");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < wardCount; i++) {
        int free = freeBeds(i);
        printf("%-20s %-8d %-10d %-6d\n",
               wards[i].name, wards[i].totalBeds,
               wards[i].totalBeds - free, free);
    }

    /* Optional detail: who is in which bed */
    printf("\nPatient details:\n");
    int any = 0;
    for (int i = 0; i < wardCount; i++) {
        for (int j = 0; j < wards[i].totalBeds; j++) {
            if (wards[i].beds[j].occupied) {
                printf("  Ward %s, Bed %d -> ID %d, %s\n", wards[i].name, j + 1,
                       wards[i].beds[j].patientId, wards[i].beds[j].patientName);
                any = 1;
            }
        }
    }
    if (!any)
        printf("  No patients admitted.\n");
}

/* ---------- Menu ---------- */

int main(void) {
    int choice;

    do {
        printf("\n===== HOSPITAL BED ALLOCATION =====\n");
        printf("1. Add ward\n");
        printf("2. Add beds to a ward\n");
        printf("3. Admit patient\n");
        printf("4. Transfer patient\n");
        printf("5. Discharge patient\n");
        printf("6. Show occupancy of all wards\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        choice = readInt();

        switch (choice) {
            case 1: addWard();          break;
            case 2: addBeds();          break;
            case 3: admitPatient();     break;
            case 4: transferPatient();  break;
            case 5: dischargePatient(); break;
            case 6: showOccupancy();    break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);

    return 0;
}
