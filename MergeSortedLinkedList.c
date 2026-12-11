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

struct node* mergeList(struct node *head1, struct node *head2) {
    struct node *head = NULL;
    struct node *tail = NULL;
    struct node *temp;

    if (head1 == NULL) {
        return head2;
    }

    if (head2 == NULL) {
        return head1;
    }

    if (head1->data <= head2->data) {
        head = head1;
        head1 = head1->next;
    } else {
        head = head2;
        head2 = head2->next;
    }

    tail = head;

    while (head1 != NULL && head2 != NULL) {
        if (head1->data <= head2->data) {
            tail->next = head1;
            head1 = head1->next;
        } else {
            tail->next = head2;
            head2 = head2->next;
        }

        tail = tail->next;
    }

    if (head1 != NULL) {
        tail->next = head1;
    } else {
        tail->next = head2;
    }

    return head;
}

int main() {
    struct node *head1 = NULL;
    struct node *head2 = NULL;
    struct node *merged = NULL;
    int n, value, i;

    printf("Enter number of nodes in first list: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        head1 = insertEnd(head1, value);
    }

    printf("Enter number of nodes in second list: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        head2 = insertEnd(head2, value);
    }

    printf("\nFirst Sorted Linked List:\n");
    display(head1);

    printf("\nSecond Sorted Linked List:\n");
    display(head2);

    merged = mergeList(head1, head2);

    printf("\nMerged Sorted Linked List:\n");
    display(merged);

    freeList(merged);

    return 0;
}