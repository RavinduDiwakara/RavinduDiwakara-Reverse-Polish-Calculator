#include <stdio.h>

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
        printf("Error: Not enough operands!\n");
        return;
    }

    float num2 = pop(s);
    float num1 = pop(s);

    switch(op) {

        case '+':
            push(s, num1 + num2);
            break;

        case '-':
            push(s, num1 - num2);
            break;

        case '*':
            push(s, num1 * num2);
            break;

        case '/':
            if (num2 == 0) {
                printf("Error: Division by zero!\n");

                // Push values back
                push(s, num1);
                push(s, num2);
            }
            else {
                push(s, num1 / num2);
            }
            break;
    }
}

int main() {

    Stack s;
    initialize(&s);

    char instruction;
    float number;

    printf("=====================================\n");
    printf("     Reverse Polish Calculator\n");
    printf("=====================================\n\n");

    printf("Instructions:\n");
    printf(" ? number   -> Push number into stack\n");
    printf(" +          -> Addition \n");
    printf(" -          -> Substraction \n");
    printf(" *          -> Multiplication \n");
    printf(" /          -> Division \n");
    printf(" =          -> Display top value\n");
    printf(" x          -> Exit program\n\n");

    printf("Example:");
    printf(" ? 10 ? 5 + ? 2 * =\n\n");

    printf("Enter Values or Operations : \n");

    while (1) {

        scanf(" %c", &instruction);

        // Exit
        if (instruction == 'x') {
            break;
        }

        // Read number
        else if (instruction == '?') {

            scanf("%f", &number);
            push(&s, number);
        }

        // Operations
        else if (instruction == '+') {
            performOperation(&s, '+');
        }

        else if (instruction == '-') {
            performOperation(&s, '-');
        }

        else if (instruction == '*') {
            performOperation(&s, '*');
        }

        else if (instruction == '/') {
            performOperation(&s, '/');
        }

        // Display top value
        else if (instruction == '=') {

            if (!isEmpty(&s)) {
                printf("Top of Stack: %.2f\n", s.items[s.top]);
            }
            else {
                printf("Stack is empty!\n");
            }
        }

        // Invalid instruction
        else {
            printf("Invalid instruction!\n");
        }
    }

    printf("\n=====================================\n");
    printf("     Calculation Finished\n");
    printf("=====================================\n");

    return 0;
}
