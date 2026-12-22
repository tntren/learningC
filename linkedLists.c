#include <stdio.h>
#include <stdlib.h>

struct Node {
    int priority;
    struct Node *next;
};

void printList(struct Node *p) {
    while (p != NULL) {
        printf("priority: %d ", p->priority);
        p = p->next;
    }
    printf("\n");
}

struct Node* createNode(int priority) {
    struct Node *p = malloc(sizeof(struct Node));
    if (p == NULL) {
        return NULL;
    }

    p->priority = priority;
    p->next = NULL;

    return p;
}

void freeList(struct Node *head) {
    struct Node *p = head;
    while (p != NULL) {
        struct Node *next = p->next;
        free(p);
        p = next;
    }
}

struct Node* appendNode(struct Node *head, int priority) {
    struct Node *newNode = createNode(priority);
    if (head == NULL) {
        return newNode;
    }
    struct Node *p = head;

    while (p->next != NULL) {
        p = p->next;
    }
    p->next = newNode;

    return head;
}

int main(void) {
    int nodes = 3;
    struct Node *head = NULL, *tail = NULL;
    for (int i = 1; i <= nodes; i++) {
        struct Node *n = createNode(i);
        if (n == NULL) return 1;

        if (head == NULL) head = n;
        else tail->next = n;
        tail = n;
    }

    struct Node *p = head;
    printList(p);
    head = appendNode(head, 4);
    printList(p);

    freeList(head);
    return 0;
}