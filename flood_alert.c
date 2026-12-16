#include <stdio.h>
#include <stdlib.h>

int *stack;
int top = -1;
int capacity = 2;

// Function to increase stack capacity
void resizeStack()
{
    capacity = capacity * 2;

    stack = (int *)realloc(stack, capacity * sizeof(int));

    if (stack == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("\nStack capacity increased to %d\n", capacity);
}

// Push sensor reading
void push(int reading)
{
    if (top == capacity - 1)
    {
        resizeStack();
    }

    stack[++top] = reading;

    printf("Sensor reading added: %d cm\n", reading);
}

// Display readings
void display()
{
    int i;

    if (top == -1)
    {
        printf("\nNo sensor readings available.\n");
        return;
    }

    printf("\nRecent sensor readings:\n");

    for (i = top; i >= 0; i--)
    {
        printf("%d cm\n", stack[i]);
    }
}

// Pop reading
void pop()
{
    if (top == -1)
    {
        printf("\nNo readings to remove!\n");
    }
    else
    {
        printf("\nRemoved reading: %d cm\n", stack[top--]);
    }
}

// Main function
int main()
{
    int choice, reading;

    stack = (int *)malloc(capacity * sizeof(int));

    if (stack == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    while (1)
    {
        printf("\n===== FLOOD ALERT SENSOR SYSTEM =====\n");
        printf("1. Add Sensor Reading\n");
        printf("2. Remove Latest Reading\n");
        printf("3. Display Readings\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter water level in cm: ");
                scanf("%d", &reading);
                push(reading);
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                free(stack);
                printf("Flood monitoring system closed.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
