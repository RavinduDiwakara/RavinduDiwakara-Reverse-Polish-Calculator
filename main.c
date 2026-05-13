#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Stack structure
typedef struct {
    float items[MAX];
    int top;
} Stack;

// Initialize stack
void initialize(Stack *s) {
    s->top = -1;
}

// Check if stack is full
int isFull(Stack *s) {
    return s->top == MAX - 1;
}

// Check if stack is empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

// Push value into stack
void push(Stack *s, float value) {
    if (isFull(s)) {
        printf("Error: Stack Overflow!\n");
        return;
    }

    s->items[++(s->top)] = value;
}

// Pop value from stack
float pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Error: Stack Underflow!\n");
        return 0;
    }

    return s->items[(s->top)--];
}

// Perform arithmetic operations
void performOperation(Stack *s, char op) {

    // Need at least 2 operands
    if (s->top < 1) {
        printf("Error: Not enough operands for '%c'\n", op);
        return;
    }

    float op2 = pop(s);
    float op1 = pop(s);

    switch(op) {

        case '+':
            push(s, op1 + op2);
            break;

        case '-':
            push(s, op1 - op2);
            break;

        case '*':
            push(s, op1 * op2);
            break;

        case '/':
            if (op2 == 0) {
                printf("Error: Division by zero!\n");

                // Push operands back to avoid losing data
                push(s, op1);
                push(s, op2);
            }
            else {
                push(s, op1 / op2);
            }
            break;

        default:
            printf("Invalid operator!\n");
    }
}

int main() {

    Stack s;
    initialize(&s);

    char expression[256];
    char *token;

    printf("=====================================\n");
    printf("     Reverse Polish Calculator\n");
    printf("=====================================\n\n");

    printf("Instructions:\n");
    printf(" ? number   -> Push number into stack\n");
    printf(" + - * /    -> Perform operations\n");
    printf(" =          -> Display top of stack\n\n");

    printf("Example:\n");
    printf(" ? 10 ? 5 + ? 2 * =\n");
    printf("Result: 30.00\n\n");

    printf("Enter instructions:\n");

    // Read input line
    fgets(expression, sizeof(expression), stdin);

    // Split input into tokens
    token = strtok(expression, " \n");

    while (token != NULL) {

        // Read number after '?'
        if (strcmp(token, "?") == 0) {

            token = strtok(NULL, " \n");

            if (token != NULL) {
                push(&s, atof(token));
            }
            else {
                printf("Error: Expected a number after '?'\n");
            }
        }

        // Addition
        else if (strcmp(token, "+") == 0) {
            performOperation(&s, '+');
        }

        // Subtraction
        else if (strcmp(token, "-") == 0) {
            performOperation(&s, '-');
        }

        // Multiplication
        else if (strcmp(token, "*") == 0) {
            performOperation(&s, '*');
        }

        // Division
        else if (strcmp(token, "/") == 0) {
            performOperation(&s, '/');
        }

        // Print top value
        else if (strcmp(token, "=") == 0) {

            if (!isEmpty(&s)) {
                printf("\nTop of Stack: %.2f\n", s.items[s.top]);
            }
            else {
                printf("Stack is empty!\n");
            }
        }

        // Invalid instruction
        else {
            printf("Invalid instruction: %s\n", token);
        }

        // Move to next token
        token = strtok(NULL, " \n");
    }

    printf("\n");
    printf("Calculation Finished\n");

    return 0;
}
