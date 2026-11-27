
#include <stdio.h>

int main()
{
    int queue[10], i, n;
    int front = -1, rear = -1;

    do
    {
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Display");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &n);

        switch(n)
        {
            case 1:
                if(rear == 9)
                {
                    printf("Queue is full\n");
                }
                else
                {
                    if(front == -1)
                        front = 0;

                    printf("Enter element: ");
                    scanf("%d", &queue[++rear]);
                }
                break;

            case 2:
                if(front == -1 || front > rear)
                {
                    printf("Queue is empty\n");
                }
                else
                {
                    printf("Deleted element: %d\n", queue[front++]);

                    if(front > rear)
                    {
                        front = rear = -1;
                    }
                }
                break;

            case 3:
                if(front == -1)
                {
                    printf("Queue is empty\n");
                }
                else
                {
                    printf("Queue elements:\n");

                    for(i = front; i <= rear; i++)
                    {
                        printf("%d\n", queue[i]);
                    }
                }
                break;

            case 4:
                printf("Exiting program\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(n != 4);

    return 0;
}
