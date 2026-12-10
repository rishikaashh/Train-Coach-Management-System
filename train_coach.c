#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Coach {
    int coachNumber;
    char coachType[30];
    struct Coach *prev;
    struct Coach *next;
} Coach;

Coach *head = NULL;
Coach *tail = NULL;

/* Create a new coach node */
Coach* createCoach(int number, const char type[]) {
    Coach *newCoach = (Coach*)malloc(sizeof(Coach));

    if (newCoach == NULL) {
        printf("\nMemory allocation failed!\n");
        return NULL;
    }

    newCoach->coachNumber = number;
    strcpy(newCoach->coachType, type);
    newCoach->prev = NULL;
    newCoach->next = NULL;

    return newCoach;
}

/* Check whether a coach number already exists */
int coachExists(int number) {
    if (head == NULL)
        return 0;

    Coach *temp = head;

    do {
        if (temp->coachNumber == number)
            return 1;

        temp = temp->next;
    } while (temp != head);

    return 0;
}

/* Add coach at the beginning */
void addAtBeginning(int number, const char type[]) {
    if (coachExists(number)) {
        printf("\nCoach number already exists!\n");
        return;
    }

    Coach *newCoach = createCoach(number, type);
    if (newCoach == NULL)
        return;

    if (head == NULL) {
        head = tail = newCoach;

        /* Circular connection */
        newCoach->next = newCoach;
        newCoach->prev = newCoach;
    } else {
        newCoach->next = head;
        newCoach->prev = tail;

        head->prev = newCoach;
        tail->next = newCoach;

        head = newCoach;
    }

    printf("\nCoach added at the beginning successfully.\n");
}

/* Add coach at the end */
void addAtEnd(int number, const char type[]) {
    if (coachExists(number)) {
        printf("\nCoach number already exists!\n");
        return;
    }

    Coach *newCoach = createCoach(number, type);
    if (newCoach == NULL)
        return;

    if (head == NULL) {
        head = tail = newCoach;

        /* Circular connection */
        newCoach->next = newCoach;
        newCoach->prev = newCoach;
    } else {
        newCoach->prev = tail;
        newCoach->next = head;

        tail->next = newCoach;
        head->prev = newCoach;

        tail = newCoach;
    }

    printf("\nCoach added at the end successfully.\n");
}

/* Add coach at a particular position */
void addAtPosition(int number, const char type[], int position) {
    if (position <= 0) {
        printf("\nInvalid position!\n");
        return;
    }

    if (coachExists(number)) {
        printf("\nCoach number already exists!\n");
        return;
    }

    if (head == NULL && position == 1) {
        addAtBeginning(number, type);
        return;
    }

    if (position == 1) {
        addAtBeginning(number, type);
        return;
    }

    Coach *temp = head;
    int i;

    for (i = 1; i < position - 1 && temp->next != head; i++) {
        temp = temp->next;
    }

    if (i != position - 1) {
        printf("\nPosition does not exist.\n");
        return;
    }

    Coach *newCoach = createCoach(number, type);
    if (newCoach == NULL)
        return;

    newCoach->next = temp->next;
    newCoach->prev = temp;

    temp->next->prev = newCoach;
    temp->next = newCoach;

    if (temp == tail)
        tail = newCoach;

    printf("\nCoach added at position %d successfully.\n", position);
}

/* Delete a coach by coach number */
void deleteCoach(int number) {
    if (head == NULL) {
        printf("\nTrain is empty. Nothing to delete.\n");
        return;
    }

    Coach *temp = head;

    do {
        if (temp->coachNumber == number)
            break;

        temp = temp->next;
    } while (temp != head);

    if (temp->coachNumber != number) {
        printf("\nCoach not found.\n");
        return;
    }

    /* Only one coach */
    if (head == tail) {
        head = tail = NULL;
        free(temp);
        printf("\nCoach deleted successfully.\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    if (temp == head)
        head = temp->next;

    if (temp == tail)
        tail = temp->prev;

    free(temp);

    printf("\nCoach deleted successfully.\n");
}

/* Display from head to tail */
void displayForward() {
    if (head == NULL) {
        printf("\nTrain is empty.\n");
        return;
    }

    Coach *temp = head;

    printf("\n========== TRAIN (FORWARD) ==========\n");

    do {
        printf("Coach %d [%s]", temp->coachNumber, temp->coachType);

        if (temp->next != head)
            printf(" <-> ");

        temp = temp->next;
    } while (temp != head);

    printf("\n=====================================\n");
}

/* Display from tail to head */
void displayBackward() {
    if (head == NULL) {
        printf("\nTrain is empty.\n");
        return;
    }

    Coach *temp = tail;

    printf("\n========== TRAIN (BACKWARD) ==========\n");

    do {
        printf("Coach %d [%s]", temp->coachNumber, temp->coachType);

        if (temp->prev != tail)
            printf(" <-> ");

        temp = temp->prev;
    } while (temp != tail);

    printf("\n======================================\n");
}

/* Search for a coach */
void searchCoach(int number) {
    if (head == NULL) {
        printf("\nTrain is empty.\n");
        return;
    }

    Coach *temp = head;
    int position = 1;

    do {
        if (temp->coachNumber == number) {
            printf("\nCoach found!\n");
            printf("Coach Number : %d\n", temp->coachNumber);
            printf("Coach Type   : %s\n", temp->coachType);
            printf("Position     : %d\n", position);
            return;
        }

        temp = temp->next;
        position++;
    } while (temp != head);

    printf("\nCoach not found.\n");
}

/* Count coaches */
void countCoaches() {
    if (head == NULL) {
        printf("\nTotal coaches: 0\n");
        return;
    }

    int count = 0;
    Coach *temp = head;

    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    printf("\nTotal coaches: %d\n", count);
}

/* Demonstrate circular traversal */
void circularTraversal(int startCoach) {
    if (head == NULL) {
        printf("\nTrain is empty.\n");
        return;
    }

    Coach *start = head;
    int found = 0;

    do {
        if (start->coachNumber == startCoach) {
            found = 1;
            break;
        }
        start = start->next;
    } while (start != head);

    if (!found) {
        printf("\nStarting coach not found.\n");
        return;
    }

    printf("\nCircular traversal starting from Coach %d:\n", startCoach);

    Coach *temp = start;

    do {
        printf("Coach %d [%s]", temp->coachNumber, temp->coachType);
        temp = temp->next;

        if (temp != start)
            printf(" -> ");
    } while (temp != start);

    printf(" -> back to Coach %d\n", startCoach);
}

/* Free all nodes before program exits */
void freeTrain() {
    if (head == NULL)
        return;

    Coach *current = head->next;

    while (current != head) {
        Coach *nextCoach = current->next;
        free(current);
        current = nextCoach;
    }

    free(head);
    head = tail = NULL;
}

int main() {
    int choice;
    int number;
    int position;
    int startCoach;
    char type[30];

    do {
        printf("\n\n============================================\n");
        printf("       TRAIN COACH MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("1. Add Coach at Beginning\n");
        printf("2. Add Coach at End\n");
        printf("3. Add Coach at Position\n");
        printf("4. Delete Coach\n");
        printf("5. Display Train Forward\n");
        printf("6. Display Train Backward\n");
        printf("7. Search Coach\n");
        printf("8. Count Total Coaches\n");
        printf("9. Circular Traversal\n");
        printf("10. Exit\n");
        printf("============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter coach number: ");
                scanf("%d", &number);

                printf("Enter coach type (e.g. Sleeper): ");
                scanf(" %29[^\n]", type);

                addAtBeginning(number, type);
                break;

            case 2:
                printf("Enter coach number: ");
                scanf("%d", &number);

                printf("Enter coach type (e.g. AC): ");
                scanf(" %29[^\n]", type);

                addAtEnd(number, type);
                break;

            case 3:
                printf("Enter coach number: ");
                scanf("%d", &number);

                printf("Enter coach type: ");
                scanf(" %29[^\n]", type);

                printf("Enter position: ");
                scanf("%d", &position);

                addAtPosition(number, type, position);
                break;

            case 4:
                printf("Enter coach number to delete: ");
                scanf("%d", &number);

                deleteCoach(number);
                break;

            case 5:
                displayForward();
                break;

            case 6:
                displayBackward();
                break;

            case 7:
                printf("Enter coach number to search: ");
                scanf("%d", &number);

                searchCoach(number);
                break;

            case 8:
                countCoaches();
                break;

            case 9:
                printf("Enter starting coach number: ");
                scanf("%d", &startCoach);

                circularTraversal(startCoach);
                break;

            case 10:
                freeTrain();
                printf("\nThank you for using Train Coach Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 10);

    return 0;
}
