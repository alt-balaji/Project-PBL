#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REQUESTS 100
#define MAX_VOLUNTEERS 50
#define MAX_RESOURCES 3
#define MAX_AUDIT 100

// Structures
typedef struct {
    char area[50];
    int population;
    int injuries;
    int severity;
    float priority_score;
    int allocated;
} Request;

typedef struct Volunteer {
    char name[30];
    char assigned_area[50];
    struct Volunteer *next;
} Volunteer;

typedef struct {
    char name[20];
    int quantity;
} Resource;

typedef struct {
    char log[100];
} Audit;

// Globals
Request requests[MAX_REQUESTS];
int req_count = 0;

Resource resources[MAX_RESOURCES] = {
    {"Food", 500},
    {"Water", 500},
    {"Medicine", 300}
};

Volunteer *volunteer_head = NULL;
Audit audit_trail[MAX_AUDIT];
int audit_count = 0;

// Functions
float calc_priority(int pop, int inj, int sev) {
    return pop * 0.5f + inj * 0.3f + sev * 0.2f;
}

void add_request() {
    if (req_count >= MAX_REQUESTS) {
        printf("Request limit reached.\n");
        return;
    }
    printf("Area Name: "); scanf("%s", requests[req_count].area);
    printf("Population Affected: "); scanf("%d", &requests[req_count].population);
    printf("Injuries Reported: "); scanf("%d", &requests[req_count].injuries);
    printf("Severity Level (1-10): "); scanf("%d", &requests[req_count].severity);
    requests[req_count].priority_score = calc_priority(
        requests[req_count].population,
        requests[req_count].injuries,
        requests[req_count].severity
    );
    requests[req_count].allocated = 0;
    req_count++;
    printf("Request added.\n");
}

void sort_requests_by_priority() {
    for (int i = 0; i < req_count - 1; i++) {
        for (int j = i + 1; j < req_count; j++) {
            if (requests[j].priority_score > requests[i].priority_score) {
                Request temp = requests[i];
                requests[i] = requests[j];
                requests[j] = temp;
            }
        }
    }
}

void allocate_resources() {
    sort_requests_by_priority();
    for (int i = 0; i < req_count; i++) {
        if (!requests[i].allocated) {
            // Simple allocation logic
            if (resources[0].quantity >= 50 && resources[1].quantity >= 50 && resources[2].quantity >= 30) {
                resources[0].quantity -= 50;
                resources[1].quantity -= 50;
                resources[2].quantity -= 30;
                requests[i].allocated = 1;
                sprintf(audit_trail[audit_count++].log, "Allocated resources to %s", requests[i].area);
                printf("Resources allocated to %s\n", requests[i].area);
            } else {
                printf("Not enough resources for %s\n", requests[i].area);
            }
        }
    }
}

void add_volunteer() {
    Volunteer *v = (Volunteer*)malloc(sizeof(Volunteer));
    printf("Volunteer Name: "); scanf("%s", v->name);
    printf("Assigned Area: "); scanf("%s", v->assigned_area);
    v->next = volunteer_head;
    volunteer_head = v;
    printf("Volunteer added.\n");
}

void view_volunteers() {
    Volunteer *v = volunteer_head;
    printf("Volunteers:\n");
    while (v) {
        printf("%s -> %s\n", v->name, v->assigned_area);
        v = v->next;
    }
}

void view_audit_trail() {
    printf("Audit Trail:\n");
    for (int i = audit_count - 1; i >= 0; i--) {
        printf("%s\n", audit_trail[i].log);
    }
}

void generate_report() {
    printf("Report:\n");
    printf("Total Requests: %d\n", req_count);
    int served = 0;
    for (int i = 0; i < req_count; i++)
        if (requests[i].allocated) served++;
    printf("Areas Served: %d\n", served);
    printf("Resources Left: Food=%d, Water=%d, Medicine=%d\n",
        resources[0].quantity, resources[1].quantity, resources[2].quantity);
    printf("Top Critical Areas:\n");
    sort_requests_by_priority();
    for (int i = 0; i < (req_count < 3 ? req_count : 3); i++)
        printf("%s (Score: %.2f)\n", requests[i].area, requests[i].priority_score);
}

int main() {
    int choice;
    while (1) {
        printf("\n--- Disaster Management System ---\n");
        printf("1. Add Request\n2. Allocate Resources\n3. Add Volunteer\n4. View Volunteers\n5. View Audit Trail\n6. Generate Report\n7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: add_request(); break;
            case 2: allocate_resources(); break;
            case 3: add_volunteer(); break;
            case 4: view_volunteers(); break;
            case 5: view_audit_trail(); break;
            case 6: generate_report(); break;
            case 7: exit(0);
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
