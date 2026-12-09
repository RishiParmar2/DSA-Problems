#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *createNode(int value) {
    struct node *newNode;

    newNode = (struct node *)malloc(sizeof(struct node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->next = NULL;

    return newNode;
}

struct node *insertEnd(struct node *head, int value) {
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

    return head;
}

void display(struct node *head) {
    struct node *temp = head;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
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

struct node *insertSorted(struct node *head, int value) {
    struct node *newNode = createNode(value);
    struct node *temp = head;
    struct node *pred = head;
    if(head == NULL){
        head = newNode;
        return head;
    }

        while (temp != NULL) {
            if(temp == head && temp->data > newNode->data) {
                newNode->next = temp;
                head = newNode;
                break;
            }
            if(temp->data > newNode->data) {
                pred->next = newNode;
                newNode->next = temp;
                break;
            }
            if(temp->next == NULL) {
                temp->next = newNode;
                break;
            }  
            pred = temp;
            temp = temp->next;
        }

    return head;
}

// Main function
int main() {
    struct node *head = NULL;
    int n, value, i, newValue;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements in ascending order:\n");

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        head = insertEnd(head, value);
    }

    printf("\nOriginal Sorted Linked List:\n");
    display(head);

    printf("\nEnter element to insert: ");
    scanf("%d", &newValue);

    head = insertSorted(head, newValue);

    printf("\nLinked List after insertion:\n");
    display(head);

    freeList(head);

    return 0;
}
