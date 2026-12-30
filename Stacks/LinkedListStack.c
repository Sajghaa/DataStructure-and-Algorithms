#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int value) {

    Node* newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newNode->data = value;
    newNode->next = NULL;

    return newNode;
}

Node* push(Node* top, int value) {

    Node* newNode = createNode(value);

    if (newNode == NULL) {
        return top;
    }

    newNode->next = top;

    printf("%d pushed successfully.\n", value);

    return newNode;
}

Node* pop(Node* top) {

    if (top == NULL) {
        printf("Stack Underflow! Stack is empty.\n");
        return NULL;
    }

    Node* temp = top;

    printf("Popped: %d\n", temp->data);

    top = top->next;

    free(temp);

    return top;
}

void peek(Node* top) {

    if (top == NULL) {
        printf("Stack is empty!\n");
        return;
    }

    printf("Top Element: %d\n", top->data);
}

void display(Node* top) {

    if (top == NULL) {
        printf("Stack is empty!\n");
        return;
    }

    printf("Stack (Top to Bottom): ");

    Node* current = top;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

void freeStack(Node* top) {

    while (top != NULL) {
        Node* temp = top;
        top = top->next;
        free(temp);
    }
}

int main() {

    Node* top = NULL;

    int choice;
    int value;

    while (1) {

        printf("\n===== LINKED LIST STACK MENU =====\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {

            case 1:
                printf("Enter value: ");

                if (scanf("%d", &value) != 1) {
                    freeStack(top);
                    return 1;
                }

                top = push(top, value);
                break;

            case 2:
                top = pop(top);
                break;

            case 3:
                peek(top);
                break;

            case 4:
                display(top);
                break;

            case 5:
                freeStack(top);
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    freeStack(top);
    return 0;
}