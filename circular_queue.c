#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 5  // Define the maximum size of the queue

typedef struct {
    int items[SIZE];
    int front;
    int rear;
} CircularQueue;

// Initialize the queue
void initQueue(CircularQueue *q) {
    q->front = -1;
    q->rear = -1;
}

// Check if the queue is full
bool isFull(CircularQueue *q) {
    return ((q->rear + 1) % SIZE == q->front);
}

// Check if the queue is empty
bool isEmpty(CircularQueue *q) {
    return (q->front == -1);
}

// Enqueue an element
void enqueue(CircularQueue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full! Cannot insert %d\n", value);
        return;
    }

    if (isEmpty(q))
        q->front = 0;

    q->rear = (q->rear + 1) % SIZE;
    q->items[q->rear] = value;

    printf("%d enqueued to queue\n", value);
}

// Dequeue an element
int dequeue(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty! Cannot dequeue\n");
        return -1;
    }

    int value = q->items[q->front];

    if (q->front == q->rear)
        q->front = q->rear = -1;  // Reset after last element
    else
        q->front = (q->front + 1) % SIZE;

    return value;
}

// Display the queue
void display(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }

    printf("Circular Queue elements: ");
    int i = q->front;
    while (true) {
        printf("%d ", q->items[i]);
        if (i == q->rear)
            break;
        i = (i + 1) % SIZE;
    }
    printf("\n");
}
int main() {
    CircularQueue q;
    initQueue(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    enqueue(&q, 40);
    enqueue(&q, 50); 

    display(&q);

    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));

    enqueue(&q, 60);
    enqueue(&q, 70);

    display(&q);

    return 0;
}
