#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Define the Stack structure
typedef struct {
    float items[MAX];
    int top;
} Stack;

// Initialize the stack by setting top to -1
void initialize(Stack *s) {
    s->top = -1;
}

// Check if the stack is full
int isFull(Stack *s) {
    return s->top == MAX - 1;
}

// Check if the stack is empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

// Push a value onto the stack
void push(Stack *s, float value) {
    if (isFull(s)) {
        printf("Error: Stack Overflow!\n");
        return;
    }
    s->items[++(s->top)] = value;
}

// Pop a value from the stack and return it
float pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Error: Stack Underflow! (Missing operands)\n");
        return 0;
    }
    return s->items[(s->top)--];
}

int main() {
    Stack s;
    initialize(&s);

    char expression[256];
    char *token;

    printf("--- Reverse Polish Calculator ---\n\n");
    printf("Instructions:\n");
    printf(" '?' followed by a number reads and pushes the value.\n\n");
    printf(" '+', '-', '*', '/' perform arithmetic operations.\n\n");
    printf(" '=' displays the top value of the stack.\n\n");
    printf("Example: ? 10 ? 5 + ? 2 * = \n\n");

    printf("Enter instructions: ");
    // Read the entire line of input from the user
    fgets(expression, sizeof(expression), stdin);

    // Split the input string into tokens based on spaces and newlines
    token = strtok(expression, " \n");

    while (token != NULL) {

        // If '?' is found, read the next token as the numerical value
        if (strcmp(token, "?") == 0) {
            token = strtok(NULL, " \n"); // Move to the actual number
            if (token != NULL) {
                push(&s, atof(token)); // Convert string to float and push
            } else {
                printf("Error: Expected a value after '?'\n");
            }
        }
        // Addition logic
        else if (strcmp(token, "+") == 0) {
            float op2 = pop(&s);
            float op1 = pop(&s);
            push(&s, op1 + op2);
        }
        // Subtraction logic
        else if (strcmp(token, "-") == 0) {
            float op2 = pop(&s);
            float op1 = pop(&s);
            push(&s, op1 - op2);
        }
        // Multiplication logic
        else if (strcmp(token, "*") == 0) {
            float op2 = pop(&s);
            float op1 = pop(&s);
            push(&s, op1 * op2);
        }
        // Division logic with zero-check
        else if (strcmp(token, "/") == 0) {
            float op2 = pop(&s);
            float op1 = pop(&s);
            if (op2 != 0) {
                push(&s, op1 / op2);
            } else {
                printf("Error: Division by zero!\n");
                push(&s, 0); // Push 0 as a placeholder to avoid empty stack errors
            }
        }
        // Print the top of the stack (without popping it)
        else if (strcmp(token, "=") == 0) {
            if (!isEmpty(&s)) {
                printf("Top of Stack: %.2f\n", s.items[s.top]);
            } else {
                printf("Stack is empty!\n");
            }
        }

        // Move to the next token in the input string
        token = strtok(NULL, " \n");
    }

    printf("\nCalculation finished.\n");
    return 0;
}
