#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

struct Order {
    int id, priority, type;
    char name[30], food[30];
    struct Order *next;
};

struct Order *head = NULL;
struct Order *pq[MAX], *cq[MAX];
int pc = 0, front = -1, rear = -1;

// Linked List
void save(struct Order *p) {
    p->next = head;
    head = p;
}

// Circular Queue
void regular(struct Order *p) {
    if ((rear + 1) % MAX == front) {
        printf("Queue Full!\n");
        return;
    }
    if (front == -1) front = 0;
    rear = (rear + 1) % MAX;
    cq[rear] = p;
}

// Add Order
void addOrder() {
    struct Order *p = malloc(sizeof(struct Order));

    printf("Enter ID, Customer and Food: ");
    scanf("%d %29s %29s", &p->id, p->name, p->food);

    printf("1.Express  2.Regular: ");
    scanf("%d", &p->type);

    if (p->type == 1) {
        printf("Priority (1-High, 2-Medium, 3-Low): ");
        scanf("%d", &p->priority);

        int i = pc - 1;
        while (i >= 0 && pq[i]->priority > p->priority) {
            pq[i + 1] = pq[i];
            i--;
        }
        pq[i + 1] = p;
        pc++;
    }
    else if (p->type == 2) {
        p->priority = 0;
        regular(p);
    }
    else {
        free(p);
        printf("Invalid Type!\n");
        return;
    }

    save(p);
    printf("Order Added!\n");
}

// Display Orders
void display() {
    struct Order *p = head;

    while (p != NULL) {
        printf("\n%d %s %s", p->id, p->name, p->food);
        p = p->next;
    }
}

// Search Order
void search() {
    int id;
    printf("Enter ID: ");
    scanf("%d", &id);

    struct Order *p = head;
    while (p != NULL) {
        if (p->id == id) {
            printf("Found: %s - %s\n", p->name, p->food);
            return;
        }
        p = p->next;
    }
    printf("Order Not Found!\n");
}

// Deliver Order
void deliver() {
    struct Order *p = NULL;

    if (pc > 0) {
        p = pq[0];
        for (int i = 0; i < pc - 1; i++)
            pq[i] = pq[i + 1];
        pc--;
    }
    else if (front != -1) {
        p = cq[front];
        if (front == rear)
            front = rear = -1;
        else
            front = (front + 1) % MAX;
    }

    if (p)
        printf("Delivered: %d %s\n", p->id, p->name);
    else
        printf("No Pending Orders!\n");
}

int main() {
    int ch;

    do {
        printf("\n\n1.Add Order\n2.Display Orders");
        printf("\n3.Search Order\n4.Deliver Order\n5.Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addOrder(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: deliver(); break;
            case 5: printf("Thank You!"); break;
            default: printf("Invalid Choice!");
        }
    } while (ch != 5);

    while (head != NULL) {
        struct Order *p = head;
        head = head->next;
        free(p);
    }

    return 0;
}