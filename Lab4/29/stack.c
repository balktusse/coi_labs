/* stack.c */

#include "global.h"

Node* stack = NULL;

bool isEmpty()
{
    if(!stack)
    {
        return 1;    
    }
    else
    {
        return 0;
    }
}

Node* createNode(int data)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(!newNode)
    {
        printf("Error memory allocation!");
        exit(1);
    }
    else
    {
        newNode->data = data;
        newNode->next = NULL;
        return newNode;
    }
}

void push(int data)
{
    Node* newNode = createNode(data);
    newNode->next = stack;
    stack = newNode;
}

int pop()
{
    if(isEmpty())
    {
        printf("stack underflow!");
        exit(1);
    }
    Node* temp = stack;
    int popped = temp->data;
    stack = temp->next;
    free(temp);
    return popped;
}
