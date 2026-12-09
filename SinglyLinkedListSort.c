#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node* createNode(int value) {
    struct node *newNode;

    newNode = (struct node*)malloc(sizeof(struct node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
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

struct node* sortList(struct node *head) {
    struct node *temp;
    int p, swapped = 1;

    while(swapped) {
        temp = head;
        swapped = 0;
        while(temp->next != NULL) {
            p = temp->next->data;
            if(temp->data > p) {
                int extra = temp->data;
                temp->data = temp->next->data;
                temp->next->data = extra;
                swapped = 1;
            }
            temp = temp->next;
        }
    }

    return head;
}

int main() {
    struct node *head = NULL;
    int n, value, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        head = insertEnd(head, value);
    }

    printf("\nOriginal Linked List:\n");
    display(head);

    head = sortList(head);

    printf("\nSorted Linked List (Ascending):\n");
    display(head);

    freeList(head);

    return 0;
}
