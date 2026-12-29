#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

Node* createNode(int value) {

    Node* newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

Node* insertAtHead(Node* head, int value) {

    Node* newNode = createNode(value);

    if (newNode == NULL)
        return head;

    newNode->next = head;

    if (head != NULL) {
        head->prev = newNode;
    }

    return newNode;
}

Node* insertAtTail(Node* head, int value) {

    Node* newNode = createNode(value);

    if (newNode == NULL)
        return head;

    if (head == NULL)
        return newNode;

    Node* current = head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newNode;
    newNode->prev = current;

    return head;
}

Node* deleteNode(Node* head, int target) {

    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }

    Node* current = head;

    while (current != NULL &&
           current->data != target) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Value not found!\n");
        return head;
    }

    if (current == head) {
        head = current->next;
    }

    if (current->prev != NULL) {
        current->prev->next = current->next;

    if (current->next != NULL) {
        current->next->prev = current->prev;
    }

    free(current);

    printf("%d deleted successfully.\n", target);

    return head;
}

void printForward(Node* head) {

    printf("Forward: NULL <-> ");

    Node* current = head;

    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->next;
    }

    printf("NULL\n");
}

void printBackward(Node* head) {

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    Node* current = head;

    while (current->next != NULL) {
        current = current->next;
    }

    printf("Backward: NULL <-> ");

    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->prev;
    }

    printf("NULL\n");
}

void freeList(Node* head) {

    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {

    Node* head = NULL;

    int choice;
    int value;

    while (1) {

        printf("\n===== DOUBLY LINKED LIST MENU =====\n");
        printf("1. Insert at Head\n");
        printf("2. Insert at Tail\n");
        printf("3. Delete Node\n");
        printf("4. Display Forward\n");
        printf("5. Display Backward\n");
        printf("6. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {

            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1)
                    goto cleanup;

                head = insertAtHead(head, value);
                break;

            case 2:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1)
                    goto cleanup;

                head = insertAtTail(head, value);
                break;

            case 3:
                printf("Enter value to delete: ");
                if (scanf("%d", &value) != 1)
                    goto cleanup;

                head = deleteNode(head, value);
                break;

            case 4:
                printForward(head);
                break;

            case 5:
                printBackward(head);
                break;

            case 6:
                goto cleanup;

            default:
                printf("Invalid choice!\n");
        }
    }

cleanup:
    freeList(head);
    printf("Exiting program...\n");

    return 0;
}