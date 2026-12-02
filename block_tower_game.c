#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 50
#define MAX_PLAYERS 10
#define NAME_SIZE 30

/* =========================================================
   STACK IMPLEMENTATION
   Used for the main block tower and game history
   ========================================================= */

typedef struct
{
    int block[MAX_BLOCKS];
    int top;
} Stack;

/* Initialize Stack */
void initStack(Stack *s)
{
    s->top = -1;
}

/* Check whether Stack is empty */
int isEmpty(Stack *s)
{
    return s->top == -1;
}

/* Check whether Stack is full */
int isFull(Stack *s)
{
    return s->top == MAX_BLOCKS - 1;
}

/* Push a block */
int push(Stack *s, int value)
{
    if (isFull(s))
    {
        return 0;
    }

    s->block[++s->top] = value;
    return 1;
}

/* Pop a block */
int pop(Stack *s, int *value)
{
    if (isEmpty(s))
    {
        return 0;
    }

    *value = s->block[s->top--];
    return 1;
}

/* Peek the top block */
int peek(Stack *s, int *value)
{
    if (isEmpty(s))
    {
        return 0;
    }

    *value = s->block[s->top];
    return 1;
}

/* Display tower */
void displayTower(Stack *tower)
{
    int i;

    if (isEmpty(tower))
    {
        printf("\nTower is empty.\n");
        return;
    }

    printf("\n========== BLOCK TOWER ==========\n");

    for (i = tower->top; i >= 0; i--)
    {
        printf("        +-------+\n");
        printf("        |  %3d  |\n", tower->block[i]);
    }

    printf("        +-------+\n");
    printf("        | BASE  |\n");
    printf("        +-------+\n");

    printf("\nNumber of blocks: %d\n", tower->top + 1);
}

/* =========================================================
   BLOCK SEARCH
   ========================================================= */

void searchBlock(Stack *tower, int blockNumber)
{
    int i;

    if (isEmpty(tower))
    {
        printf("\nTower is empty.\n");
        return;
    }

    for (i = tower->top; i >= 0; i--)
    {
        if (tower->block[i] == blockNumber)
        {
            printf("\nBlock %d found.\n", blockNumber);
            printf("Position from top    : %d\n",
                   tower->top - i + 1);
            printf("Position from bottom : %d\n",
                   i + 1);
            return;
        }
    }

    printf("\nBlock %d was not found.\n", blockNumber);
}

/* =========================================================
   REMOVE A SPECIFIC BLOCK
   Uses a temporary Stack
   ========================================================= */

int removeSpecificBlock(Stack *tower, int target)
{
    Stack temporary;
    int value;
    int found = 0;

    initStack(&temporary);

    /*
       Move blocks from the main tower to the
       temporary stack until the required block
       is reached.
    */

    while (!isEmpty(tower))
    {
        pop(tower, &value);

        if (value == target)
        {
            found = 1;
            break;
        }

        push(&temporary, value);
    }

    if (!found)
    {
        /*
           Target was not found.
           Restore all blocks.
        */
        while (!isEmpty(&temporary))
        {
            pop(&temporary, &value);
            push(tower, value);
        }

        return 0;
    }

    /*
       Restore the temporarily removed blocks.
    */
    while (!isEmpty(&temporary))
    {
        pop(&temporary, &value);
        push(tower, value);
    }

    return 1;
}

/* =========================================================
   LINKED LIST IMPLEMENTATION
   Used for block sequence/rearrangement
   ========================================================= */

typedef struct Node
{
    int blockNumber;
    struct Node *next;
} Node;

/* Create new node */
Node *createNode(int blockNumber)
{
    Node *newNode;

    newNode = (Node *)malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("\nMemory allocation failed.\n");
        exit(1);
    }

    newNode->blockNumber = blockNumber;
    newNode->next = NULL;

    return newNode;
}

/* Insert block at end */
void insertBlock(Node **head, int blockNumber)
{
    Node *newNode;
    Node *temp;

    newNode = createNode(blockNumber);

    if (*head == NULL)
    {
        *head = newNode;
        return;
    }

    temp = *head;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newNode;
}

/* Delete block */
int deleteBlock(Node **head, int blockNumber)
{
    Node *temp;
    Node *previous;

    temp = *head;
    previous = NULL;

    while (temp != NULL &&
           temp->blockNumber != blockNumber)
    {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        return 0;
    }

    if (previous == NULL)
    {
        *head = temp->next;
    }
    else
    {
        previous->next = temp->next;
    }

    free(temp);

    return 1;
}

/* Display linked list */
void displayLinkedList(Node *head)
{
    Node *temp = head;

    if (head == NULL)
    {
        printf("\nBlock sequence is empty.\n");
        return;
    }

    printf("\nBlock Sequence:\n");

    while (temp != NULL)
    {
        printf("[%d]", temp->blockNumber);

        if (temp->next != NULL)
        {
            printf(" -> ");
        }

        temp = temp->next;
    }

    printf(" -> NULL\n");
}

/* Free linked list */
void freeLinkedList(Node *head)
{
    Node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/* =========================================================
   QUEUE IMPLEMENTATION
   Used for player turn management
   ========================================================= */

typedef struct
{
    char players[MAX_PLAYERS][NAME_SIZE];
    int front;
    int rear;
    int count;
} Queue;

/* Initialize queue */
void initQueue(Queue *q)
{
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

/* Check whether queue is empty */
int queueEmpty(Queue *q)
{
    return q->count == 0;
}

/* Check whether queue is full */
int queueFull(Queue *q)
{
    return q->count == MAX_PLAYERS;
}

/* Add player */
int enqueue(Queue *q, const char *name)
{
    if (queueFull(q))
    {
        return 0;
    }

    q->rear = (q->rear + 1) % MAX_PLAYERS;

    strcpy(q->players[q->rear], name);

    q->count++;

    return 1;
}

/* Remove player */
int dequeue(Queue *q, char *name)
{
    if (queueEmpty(q))
    {
        return 0;
    }

    strcpy(name, q->players[q->front]);

    q->front = (q->front + 1) % MAX_PLAYERS;

    q->count--;

    return 1;
}

/* Display players */
void displayPlayers(Queue *q)
{
    int i;
    int index;

    if (queueEmpty(q))
    {
        printf("\nNo players are currently registered.\n");
        return;
    }

    printf("\n========== PLAYER QUEUE ==========\n");

    index = q->front;

    for (i = 0; i < q->count; i++)
    {
        printf("%d. %s", i + 1, q->players[index]);

        if (i == 0)
        {
            printf("  <-- Current Player");
        }

        printf("\n");

        index = (index + 1) % MAX_PLAYERS;
    }
}

/* Move current player to rear */
void nextPlayer(Queue *q)
{
    char currentPlayer[NAME_SIZE];

    if (dequeue(q, currentPlayer))
    {
        printf("\nCurrent Player: %s\n", currentPlayer);

        enqueue(q, currentPlayer);

        printf("Turn completed.\n");
    }
    else
    {
        printf("\nNo players available.\n");
    }
}

/* =========================================================
   GAME HISTORY
   ========================================================= */

typedef struct
{
    char operation[20];
    int blockNumber;
} History;

History history[MAX_BLOCKS];
int historyTop = -1;

/* Add operation to history */
void addHistory(const char *operation, int blockNumber)
{
    if (historyTop == MAX_BLOCKS - 1)
    {
        return;
    }

    historyTop++;

    strcpy(history[historyTop].operation, operation);
    history[historyTop].blockNumber = blockNumber;
}

/* Display history */
void displayHistory()
{
    int i;

    if (historyTop == -1)
    {
        printf("\nNo game history available.\n");
        return;
    }

    printf("\n========== GAME HISTORY ==========\n");

    for (i = 0; i <= historyTop; i++)
    {
        printf("%d. %s Block %d\n",
               i + 1,
               history[i].operation,
               history[i].blockNumber);
    }
}

/* =========================================================
   VALID MOVE CHECKING
   ========================================================= */

/*
   Rule:
   At least two blocks should remain in the tower.
*/

int validRemove(Stack *tower)
{
    if (tower->top < 1)
    {
        printf("\nInvalid move!\n");
        printf("At least two blocks must remain in the tower.\n");
        return 0;
    }

    return 1;
}

/* =========================================================
   UNDO OPERATION
   ========================================================= */

void undo(Stack *tower)
{
    int value;

    if (historyTop == -1)
    {
        printf("\nNo operation available for undo.\n");
        return;
    }

    /*
       If the last operation was PUSH,
       remove that block.
    */

    if (strcmp(history[historyTop].operation, "PUSH") == 0)
    {
        if (pop(tower, &value))
        {
            printf("\nUndo successful.\n");
            printf("Block %d has been removed.\n", value);
        }
    }

    /*
       If the last operation was POP,
       restore the block.
    */

    else if (strcmp(history[historyTop].operation, "POP") == 0)
    {
        push(tower, history[historyTop].blockNumber);

        printf("\nUndo successful.\n");
        printf("Block %d has been restored.\n",
               history[historyTop].blockNumber);
    }

    historyTop--;
}

/* =========================================================
   GAME STATISTICS
   ========================================================= */

void displayStatistics(Stack *tower)
{
    printf("\n========== GAME STATISTICS ==========\n");

    printf("Current number of blocks : %d\n",
           tower->top + 1);

    printf("Maximum tower capacity   : %d\n",
           MAX_BLOCKS);

    printf("Available capacity       : %d\n",
           MAX_BLOCKS - (tower->top + 1));

    printf("Total recorded operations: %d\n",
           historyTop + 1);
}

/* =========================================================
   MAIN PROGRAM
   ========================================================= */

int main()
{
    Stack tower;
    Queue playerQueue;

    Node *head = NULL;

    int choice;
    int blockNumber;
    int removedBlock;

    char playerName[NAME_SIZE];

    /* Initialize data structures */
    initStack(&tower);
    initQueue(&playerQueue);

    printf("\n");
    printf("=============================================\n");
    printf("           BLOCK TOWER GAME\n");
    printf("      DATA STRUCTURES PROJECT - C\n");
    printf("=============================================\n");

    do
    {
        printf("\n");
        printf("--------------- MAIN MENU ----------------\n");
        printf("1.  Add Block\n");
        printf("2.  Remove Top Block\n");
        printf("3.  View Top Block\n");
        printf("4.  Display Tower\n");
        printf("5.  Search Block\n");
        printf("6.  Remove Specific Block\n");
        printf("7.  Block Sequence - Linked List\n");
        printf("8.  Add Player\n");
        printf("9.  Next Player\n");
        printf("10. Display Players\n");
        printf("11. Game History\n");
        printf("12. Undo Last Move\n");
        printf("13. Game Statistics\n");
        printf("0.  Exit\n");
        printf("--------------------------------------------\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            /* ---------------------------------
               ADD BLOCK
               --------------------------------- */

            case 1:
                printf("\nEnter block number: ");
                scanf("%d", &blockNumber);

                if (isFull(&tower))
                {
                    printf("\nInvalid move!\n");
                    printf("Tower is full.\n");
                }
                else
                {
                    push(&tower, blockNumber);

                    addHistory("PUSH",
                               blockNumber);

                    printf("\nBlock %d added successfully.\n",
                           blockNumber);
                }

                break;

            /* ---------------------------------
               REMOVE TOP BLOCK
               --------------------------------- */

            case 2:
                if (validRemove(&tower))
                {
                    if (pop(&tower, &removedBlock))
                    {
                        printf("\nBlock %d removed successfully.\n",
                               removedBlock);

                        addHistory("POP",
                                   removedBlock);
                    }
                }

                break;

            /* ---------------------------------
               VIEW TOP BLOCK
               --------------------------------- */

            case 3:
                if (peek(&tower, &blockNumber))
                {
                    printf("\nTopmost block: %d\n",
                           blockNumber);
                }
                else
                {
                    printf("\nTower is empty.\n");
                }

                break;

            /* ---------------------------------
               DISPLAY TOWER
               --------------------------------- */

            case 4:
                displayTower(&tower);
                break;

            /* ---------------------------------
               SEARCH BLOCK
               --------------------------------- */

            case 5:
                printf("\nEnter block number to search: ");
                scanf("%d", &blockNumber);

                searchBlock(&tower,
                            blockNumber);
                break;

            /* ---------------------------------
               REMOVE SPECIFIC BLOCK
               --------------------------------- */

            case 6:
                printf("\nEnter block number to remove: ");
                scanf("%d", &blockNumber);

                if (validRemove(&tower))
                {
                    if (removeSpecificBlock(&tower,
                                            blockNumber))
                    {
                        printf("\nBlock %d removed successfully.\n",
                               blockNumber);
                    }
                    else
                    {
                        printf("\nBlock %d was not found.\n",
                               blockNumber);
                    }
                }

                break;

            /* ---------------------------------
               LINKED LIST
               --------------------------------- */

            case 7:

                printf("\n");
                printf("1. Insert Block\n");
                printf("2. Delete Block\n");
                printf("3. Display Sequence\n");

                printf("Enter choice: ");
                scanf("%d", &choice);

                if (choice == 1)
                {
                    printf("Enter block number: ");
                    scanf("%d", &blockNumber);

                    insertBlock(&head,
                                blockNumber);

                    printf("\nBlock inserted successfully.\n");

                    displayLinkedList(head);
                }
                else if (choice == 2)
                {
                    printf("Enter block number: ");
                    scanf("%d", &blockNumber);

                    if (deleteBlock(&head,
                                    blockNumber))
                    {
                        printf("\nBlock deleted successfully.\n");
                    }
                    else
                    {
                        printf("\nBlock not found.\n");
                    }

                    displayLinkedList(head);
                }
                else if (choice == 3)
                {
                    displayLinkedList(head);
                }
                else
                {
                    printf("\nInvalid choice.\n");
                }

                break;

            /* ---------------------------------
               ADD PLAYER
               --------------------------------- */

            case 8:
                printf("\nEnter player name: ");
                scanf("%29s", playerName);

                if (enqueue(&playerQueue,
                            playerName))
                {
                    printf("\nPlayer %s added successfully.\n",
                           playerName);
                }
                else
                {
                    printf("\nPlayer queue is full.\n");
                }

                break;

            /* ---------------------------------
               NEXT PLAYER
               --------------------------------- */

            case 9:
                nextPlayer(&playerQueue);
                break;

            /* ---------------------------------
               DISPLAY PLAYERS
               --------------------------------- */

            case 10:
                displayPlayers(&playerQueue);
                break;

            /* ---------------------------------
               GAME HISTORY
               --------------------------------- */

            case 11:
                displayHistory();
                break;

            /* ---------------------------------
               UNDO
               --------------------------------- */

            case 12:
                undo(&tower);
                break;

            /* ---------------------------------
               STATISTICS
               --------------------------------- */

            case 13:
                displayStatistics(&tower);
                break;

            /* ---------------------------------
               EXIT
               --------------------------------- */

            case 0:
                printf("\n=============================================\n");
                printf("       Thank you for playing!\n");
                printf("       Block Tower Game Completed.\n");
                printf("=============================================\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 0);

    /* Free dynamically allocated memory */
    freeLinkedList(head);

    return 0;
}
