
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char value) {
    if (top == MAX - 1) {
        printf("Stack Overflow!\n");
        exit(1);
    }

    stack[++top] = value;
}

char pop() {
    if (top == -1) {
        return '\0';
    }

    return stack[top--];
}

int isOperator(char ch) {
    return (ch == '+' || ch == '-' ||
            ch == '*' || ch == '/' ||
            ch == '^');
}

int precedence(char ch) {
    switch (ch) {
        case '^':
            return 3;

        case '*':
        case '/':
            return 2;

        case '+':
        case '-':
            return 1;

        default:
            return 0;
    }
}

void infixToPostfix(char infix[], char postfix[]) {

    int i, j = 0;
    char ch;

    for (i = 0; infix[i] != '\0'; i++) {

        ch = infix[i];

        if (isalnum((unsigned char)ch)) {
            postfix[j++] = ch;
        }

        else if (ch == '(') {
            push(ch);
        }

        else if (ch == ')') {

            while (top != -1 && stack[top] != '(') {
                postfix[j++] = pop();
            }

            if (top != -1) {
                pop();
            }
        }

        else if (isOperator(ch)) {

            while (top != -1 &&
                   stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(ch) ||
                   (precedence(stack[top]) == precedence(ch) && ch != '^'))) {

                postfix[j++] = pop();
            }

            push(ch);
        }
    }

    while (top != -1) {
        postfix[j++] = pop();
    }

    postfix[j] = '\0';
}

int main() {

    char infix[MAX];
    char postfix[MAX];

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    infixToPostfix(infix, postfix);

    printf("Postfix expression: %s\n", postfix);

    return 0;
}
