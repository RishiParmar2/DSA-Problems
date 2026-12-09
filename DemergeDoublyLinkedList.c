#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev;
    struct node *next;
};

struct Lists {
    struct node *oddHead;
    struct node *evenHead;
};

struct node* createNode(int value) {
    struct node *newNode;

    newNode = (struct node*)malloc(sizeof(struct node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

struct node* insertEnd(struct node *head, int value) {
    struct node *newNode = createNode(value);
    struct node *temp;

    if (head == NULL) {
        return newNode;
    }

    temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;

    return head;
}

void displayForward(struct node *head) {
    struct node *temp = head;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

void displayBackward(struct node *head) {
    struct node *temp = head;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }

    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    }

    printf("NULL\n");
}

void freeList(struct node *head) {
    struct node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}


struct Lists demerge(struct node *head) {

    struct Lists result;

    struct node *temp = head;
    struct node *nextNode;

    struct node *oddTail = NULL;
    struct node *evenTail = NULL;

    result.oddHead = NULL;
    result.evenHead = NULL;

    while (temp != NULL) {

        // Save the next node before modifying links
        nextNode = temp->next;

        // Disconnect current node from original list
        temp->prev = NULL;
        temp->next = NULL;

        if (temp->data % 2 == 0) {

            // If even list is empty
            if (result.evenHead == NULL) {
                result.evenHead = temp;
                evenTail = temp;
            }
            else {
                evenTail->next = temp;
                temp->prev = evenTail;
                evenTail = temp;
            }
        }

        else {

            // If odd list is empty
            if (result.oddHead == NULL) {
                result.oddHead = temp;
                oddTail = temp;
            }
            else {
                oddTail->next = temp;
                temp->prev = oddTail;
                oddTail = temp;
            }
        }

        // Move to next original node
        temp = nextNode;
    }

    return result;
}


int main() {
    struct node *head = NULL;
    struct Lists result;

    int n, value, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        head = insertEnd(head, value);
    }

    printf("\nOriginal Doubly Linked List:\n");
    displayForward(head);

    result = demerge(head);

    printf("\nOdd Numbers Linked List:\n");
    displayForward(result.oddHead);

    printf("\nEven Numbers Linked List:\n");
    displayForward(result.evenHead);

    freeList(result.oddHead);
    freeList(result.evenHead);

    return 0;
}
