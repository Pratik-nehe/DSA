/*
 * TICKET COUNTER (Answer to Sell)
 * --------------------------------
 * Data structures:
 *   - Queue (FIFO)  : singly linked list of customers (front / rear pointers)
 *   - Array         : question bank (static array of structs) with full CRUD
 *
 * Rules of the game (assumed):
 *   1. Customers join the queue and are served strictly first-in-first-out.
 *   2. To buy tickets, the customer at the front must answer a random
 *      question from the question bank.
 *   3. Correct answer -> tickets are sold (limited by remaining stock).
 *   4. Wrong answer   -> attempts++ ; customer goes to the REAR of the queue.
 *                        After MAX_ATTEMPTS wrong answers the customer leaves.
 *   5. When tickets are sold out, no more sales are possible.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_Q        50
#define TEXT_LEN     120
#define ANS_LEN      60
#define NAME_LEN     50
#define MAX_ATTEMPTS 2

/* ---------------- Question bank (array) ---------------- */
typedef struct {
    int  id;
    char text[TEXT_LEN];
    char ans[ANS_LEN];
} Question;

Question bank[MAX_Q];
int qCount = 0, nextQid = 1;

/* ---------------- Customer queue (linked list) ---------------- */
typedef struct Customer {
    int   token;
    char  name[NAME_LEN];
    int   want;
    int   attempts;
    struct Customer *next;
} Customer;

Customer *front = NULL, *rear = NULL;
int nextToken = 1, queueSize = 0;

/* ---------------- Counter statistics ---------------- */
int ticketsLeft = 20, ticketsSold = 0, customersServed = 0, customersTurnedAway = 0;

/* ================= Input helpers ================= */
void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\r\n")] = '\0';
}

int readInt(const char *prompt, int min, int max) {
    char line[64]; char *end; long v;
    while (1) {
        readLine(prompt, line, sizeof line);
        v = strtol(line, &end, 10);
        if (end != line && *end == '\0' && v >= min && v <= max) return (int)v;
        printf("  Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

/* trim + lowercase copy, used for answer comparison */
void normalize(const char *src, char *dst) {
    while (isspace((unsigned char)*src)) src++;
    int n = 0;
    while (*src) dst[n++] = (char)tolower((unsigned char)*src++);
    while (n > 0 && isspace((unsigned char)dst[n - 1])) n--;
    dst[n] = '\0';
}

/* ================= Question bank CRUD ================= */
void addQuestionRaw(const char *t, const char *a) {
    bank[qCount].id = nextQid++;
    strncpy(bank[qCount].text, t, TEXT_LEN - 1); bank[qCount].text[TEXT_LEN - 1] = '\0';
    strncpy(bank[qCount].ans,  a, ANS_LEN - 1);  bank[qCount].ans[ANS_LEN - 1]  = '\0';
    qCount++;
}

void seedQuestions(void) {
    addQuestionRaw("Which data structure follows FIFO order?", "queue");
    addQuestionRaw("Which data structure follows LIFO order?", "stack");
    addQuestionRaw("What is 12 * 12?", "144");
    addQuestionRaw("What is the capital of India?", "new delhi");
    addQuestionRaw("Which operation inserts an element into a queue?", "enqueue");
}

int findQuestionIndex(int id) {
    for (int i = 0; i < qCount; i++) if (bank[i].id == id) return i;
    return -1;
}

void createQuestion(void) {                                   /* C */
    if (qCount >= MAX_Q) { printf("  Question bank is full.\n"); return; }
    char t[TEXT_LEN], a[ANS_LEN];
    readLine("  Enter question : ", t, sizeof t);
    readLine("  Enter answer   : ", a, sizeof a);
    if (!t[0] || !a[0]) { printf("  Question/answer cannot be empty.\n"); return; }
    addQuestionRaw(t, a);
    printf("  [OK] Question added with ID %d.\n", bank[qCount - 1].id);
}

void readQuestions(void) {                                    /* R */
    if (qCount == 0) { printf("  Question bank is empty.\n"); return; }
    printf("\n  ID | Question                                         | Answer\n");
    printf("  ---+--------------------------------------------------+----------\n");
    for (int i = 0; i < qCount; i++)
        printf("  %-2d | %-48s | %s\n", bank[i].id, bank[i].text, bank[i].ans);
}

void updateQuestion(void) {                                   /* U */
    if (qCount == 0) { printf("  Question bank is empty.\n"); return; }
    readQuestions();
    int id = readInt("  Enter ID to update: ", 1, 100000);
    int i = findQuestionIndex(id);
    if (i < 0) { printf("  Question ID %d not found.\n", id); return; }
    char t[TEXT_LEN], a[ANS_LEN];
    readLine("  New question (blank = keep): ", t, sizeof t);
    readLine("  New answer   (blank = keep): ", a, sizeof a);
    if (t[0]) strcpy(bank[i].text, t);
    if (a[0]) strcpy(bank[i].ans, a);
    printf("  [OK] Question %d updated.\n", id);
}

void deleteQuestion(void) {                                   /* D */
    if (qCount == 0) { printf("  Question bank is empty.\n"); return; }
    readQuestions();
    int id = readInt("  Enter ID to delete: ", 1, 100000);
    int i = findQuestionIndex(id);
    if (i < 0) { printf("  Question ID %d not found.\n", id); return; }
    for (int j = i; j < qCount - 1; j++) bank[j] = bank[j + 1];  /* shift left */
    qCount--;
    printf("  [OK] Question %d deleted.\n", id);
}

/* ================= Queue operations ================= */
void enqueue(Customer *c) {
    c->next = NULL;
    if (rear == NULL) front = rear = c;
    else { rear->next = c; rear = c; }
    queueSize++;
}

Customer *dequeue(void) {
    if (front == NULL) return NULL;
    Customer *c = front;
    front = front->next;
    if (front == NULL) rear = NULL;
    c->next = NULL;
    queueSize--;
    return c;
}

/* ================= Customer CRUD ================= */
void joinQueue(void) {                                        /* C */
    Customer *c = (Customer *)malloc(sizeof(Customer));
    if (!c) { printf("  Memory error.\n"); return; }
    readLine("  Customer name: ", c->name, sizeof c->name);
    if (!c->name[0]) strcpy(c->name, "Guest");
    c->want = readInt("  Tickets wanted (1-5): ", 1, 5);
    c->attempts = 0;
    c->token = nextToken++;
    enqueue(c);
    printf("  [OK] %s joined the queue with token #%d (position %d).\n", c->name, c->token, queueSize);
}

void displayQueue(void) {                                     /* R */
    if (front == NULL) { printf("  The queue is empty.\n"); return; }
    printf("\n  FRONT -> ");
    for (Customer *p = front; p; p = p->next)
        printf("[#%d %s, wants %d, tries %d] %s", p->token, p->name, p->want, p->attempts, p->next ? "-> " : "");
    printf(" <- REAR\n  Queue size: %d\n", queueSize);
}

void peekFront(void) {
    if (!front) { printf("  The queue is empty.\n"); return; }
    printf("  Next customer: #%d %s (wants %d ticket(s), %d failed attempt(s)).\n",
           front->token, front->name, front->want, front->attempts);
}

void updateCustomer(void) {                                   /* U */
    if (!front) { printf("  The queue is empty.\n"); return; }
    displayQueue();
    int tk = readInt("  Enter token to update: ", 1, 100000);
    for (Customer *p = front; p; p = p->next) {
        if (p->token == tk) {
            char nm[NAME_LEN];
            readLine("  New name (blank = keep): ", nm, sizeof nm);
            if (nm[0]) strcpy(p->name, nm);
            p->want = readInt("  New ticket count (1-5): ", 1, 5);
            printf("  [OK] Token #%d updated.\n", tk);
            return;
        }
    }
    printf("  Token #%d not found in queue.\n", tk);
}

void removeCustomer(void) {                                   /* D (leave queue) */
    if (!front) { printf("  The queue is empty.\n"); return; }
    displayQueue();
    int tk = readInt("  Enter token to remove: ", 1, 100000);
    Customer *prev = NULL, *p = front;
    while (p && p->token != tk) { prev = p; p = p->next; }
    if (!p) { printf("  Token #%d not found in queue.\n", tk); return; }
    if (prev) prev->next = p->next; else front = p->next;
    if (p == rear) rear = prev;
    queueSize--;
    printf("  [OK] %s (token #%d) left the queue.\n", p->name, p->token);
    free(p);
}

/* ================= Core game: serve a customer ================= */
void serveCustomer(void) {
    if (!front)         { printf("  No customers to serve.\n"); return; }
    if (ticketsLeft==0) { printf("  Tickets are SOLD OUT. Restock to continue.\n"); return; }
    if (qCount == 0)    { printf("  Question bank is empty. Add questions first.\n"); return; }

    Customer *c = dequeue();
    int qi = rand() % qCount;
    printf("\n  Now serving #%d %s (wants %d ticket(s), attempt %d of %d)\n",
           c->token, c->name, c->want, c->attempts + 1, MAX_ATTEMPTS);
    printf("  QUESTION: %s\n", bank[qi].text);

    char given[ANS_LEN * 2], g[ANS_LEN * 2], correct[ANS_LEN];
    readLine("  Answer  : ", given, sizeof given);
    normalize(given, g);
    normalize(bank[qi].ans, correct);

    if (strcmp(g, correct) == 0) {
        int sell = c->want <= ticketsLeft ? c->want : ticketsLeft;
        ticketsLeft -= sell; ticketsSold += sell; customersServed++;
        printf("  CORRECT! %d ticket(s) sold to %s.", sell, c->name);
        if (sell < c->want) printf(" (Only %d were left.)", sell);
        printf(" Tickets remaining: %d\n", ticketsLeft);
        free(c);
    } else {
        c->attempts++;
        if (c->attempts < MAX_ATTEMPTS) {
            printf("  WRONG! %s goes to the back of the queue.\n", c->name);
            enqueue(c);
        } else {
            printf("  WRONG! %s failed %d times and leaves the counter.\n", c->name, MAX_ATTEMPTS);
            customersTurnedAway++;
            free(c);
        }
    }
}

void restock(void) {
    int n = readInt("  Add how many tickets (1-100)? ", 1, 100);
    ticketsLeft += n;
    printf("  [OK] Stock updated. Tickets available: %d\n", ticketsLeft);
}

void summary(void) {
    printf("\n  ---- COUNTER SUMMARY ----\n");
    printf("  Tickets available    : %d\n", ticketsLeft);
    printf("  Tickets sold         : %d\n", ticketsSold);
    printf("  Customers served     : %d\n", customersServed);
    printf("  Customers turned away: %d\n", customersTurnedAway);
    printf("  Waiting in queue     : %d\n", queueSize);
    printf("  Questions in bank    : %d\n", qCount);
}

/* ================= Menus ================= */
void questionMenu(void) {
    int ch;
    do {
        printf("\n  --- QUESTION BANK ---\n  1. Add  2. View  3. Update  4. Delete  0. Back\n");
        ch = readInt("  Choice: ", 0, 4);
        switch (ch) {
            case 1: createQuestion(); break;
            case 2: readQuestions();  break;
            case 3: updateQuestion(); break;
            case 4: deleteQuestion(); break;
        }
    } while (ch != 0);
}

void freeQueue(void) { Customer *c; while ((c = dequeue())) free(c); }

int main(void) {
    srand((unsigned)time(NULL));
    seedQuestions();
    int ch;
    printf("=====================================\n");
    printf("   TICKET COUNTER  (Answer to Sell)  \n");
    printf("=====================================\n");
    do {
        printf("\n========== MAIN MENU ==========\n");
        printf(" 1. Join queue (Enqueue)\n");
        printf(" 2. Serve next customer (Dequeue + Question)\n");
        printf(" 3. Display queue\n");
        printf(" 4. Peek front customer\n");
        printf(" 5. Update customer details\n");
        printf(" 6. Remove customer from queue\n");
        printf(" 7. Question bank (CRUD)\n");
        printf(" 8. Restock tickets\n");
        printf(" 9. Counter summary\n");
        printf(" 0. Exit\n");
        ch = readInt("Enter choice: ", 0, 9);
        switch (ch) {
            case 1: joinQueue();       break;
            case 2: serveCustomer();   break;
            case 3: displayQueue();    break;
            case 4: peekFront();       break;
            case 5: updateCustomer();  break;
            case 6: removeCustomer();  break;
            case 7: questionMenu();    break;
            case 8: restock();         break;
            case 9: summary();         break;
            case 0: printf("Counter closed. Goodbye!\n"); break;
        }
    } while (ch != 0);
    freeQueue();
    return 0;
}