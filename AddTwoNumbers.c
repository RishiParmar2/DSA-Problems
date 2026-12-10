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

void displayList(struct node *head) {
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

struct node* addTwoNumbers(struct node *l1, struct node *l2) {

    struct node *temp1 = l1;
    struct node *temp2 = l2;
    struct node *answer = NULL;
    int carry = 0;

    while(temp1 != NULL || temp2 != NULL) {
        int totalSum = 0;
        
        int digit1 = (temp1 != NULL) ? temp1->data : 0;
        int digit2 = (temp2 != NULL) ? temp2->data : 0;

        totalSum = digit1 + digit2 + carry;

        carry = totalSum/10;
        int ans = totalSum%10;
        answer = insertEnd(answer, ans);
        temp1 = temp1->next;
        temp2 = temp2->next;
    }
    if (carry > 0) 
        answer = insertEnd(answer, carry);

    return answer;
}

int main() {
    struct node *l1 = NULL;
    struct node *l2 = NULL;
    struct node *result = NULL;

    int n, value, i;

    printf("Enter number of nodes in first list: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter digit: ");
        scanf("%d", &value);

        l1 = insertEnd(l1, value);
    }

    printf("Enter number of nodes in second list: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter digit: ");
        scanf("%d", &value);

        l2 = insertEnd(l2, value);
    }

    printf("\nFirst Linked List:\n");
    displayList(l1);

    printf("\nSecond Linked List:\n");
    displayList(l2);

    result = addTwoNumbers(l1, l2);

    printf("\nSum Linked List:\n");
    displayList(result);

    freeList(l1);
    freeList(l2);
    freeList(result);

    return 0;
}