#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

void add() {
    struct node *newnode, *temp;
    newnode = malloc(sizeof(struct node));

    printf("Enter data: ");
    scanf("%d", &newnode->data);
    newnode->next = NULL;

    if (head == NULL)
        head = newnode;
    else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newnode;
    }
}

void display() {
    struct node *temp = head;

    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void delete() {
    struct node *temp;

    if (head == NULL)
        printf("List is empty\n");
    else {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int count() {
    int c = 0;
    struct node *temp = head;

    while (temp != NULL) {
        c++;
        temp = temp->next;
    }
    return c;
}

void reverse(struct node *temp) {
    if (temp == NULL)
        return;

    reverse(temp->next);
    printf("%d ", temp->data);
}

int main() {
    int ch, n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
        add();

    printf("Original linked list: ");
    display();

    do {
        printf("\n1. Add\n2. Delete\n3. Count\n4. Reverse\n5. Display\n6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                add();
                display();
                break;

            case 2:
                delete();
                display();
                break;

            case 3:
                printf("Total nodes = %d\n", count());
                break;

            case 4:
                printf("Reverse list: ");
                reverse(head);
                printf("\n");
                break;

            case 5:
                display();
                break;
        }
    } while (ch != 6);

    return 0;
}