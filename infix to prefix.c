
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char x) {
    stack[++top] = x;
}

char pop() {
    if (top == -1)
        return -1;
    return stack[top--];
}

int precedence(char x) {
    if (x == '^') return 3;
    if (x == '*' || x == '/') return 2;
    if (x == '+' || x == '-') return 1;
    return 0;
}

void reverse(char *exp) {
    int i, j;
    char temp;
    i = 0;
    j = strlen(exp) - 1;
    while (i < j) {
        temp = exp[i];
        exp[i] = exp[j];
        exp[j] = temp;
        i++;
        j--;
    }
}

void infixToPrefix(char infix[], char prefix[]) {
    char rev[MAX], postfix[MAX];
    strcpy(rev, infix);

    reverse(rev);

    for (int i = 0; i < strlen(rev); i++) {
        if (rev[i] == '(') rev[i] = ')';
        else if (rev[i] == ')') rev[i] = '(';
    }

    int j = 0;
    top = -1;

    for (int i = 0; i < strlen(rev); i++) {
        char ch = rev[i];

        if (isalnum(ch)) {
            postfix[j++] = ch;
        }
        else if (ch == '(') {
            push(ch);
        }
        else if (ch == ')') {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();
            pop();
        }
        else {
            while (top != -1 && precedence(stack[top]) >= precedence(ch))
                postfix[j++] = pop();
            push(ch);
        }
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';

    strcpy(prefix, postfix);
    reverse(prefix);
}

int main() {
    char infix[MAX], prefix[MAX];

    printf("Enter infix expression: ");
    scanf("%s", infix);

    infixToPrefix(infix, prefix);

    printf("Prefix expression: %s\n", prefix);

    return 0;
}
