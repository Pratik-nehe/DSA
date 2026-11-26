/*
 * WORMSURVE (Worm Survival)
 * --------------------------
 * Data structure: QUEUE (FIFO) implemented with a singly linked list.
 *
 *   The worm's body is a queue of grid cells:
 *       FRONT = tail of the worm   (oldest segment, leaves first)
 *       REAR  = head of the worm   (newest segment, joins last)
 *
 *   Move  : ENQUEUE the new head cell, DEQUEUE the tail cell  (worm slides)
 *   Eat   : ENQUEUE the new head cell, NO dequeue             (worm grows)
 *
 * Survival rules:
 *   - Hitting a wall           -> worm dies
 *   - Biting its own body      -> worm dies
 *   - Energy reaches 0         -> worm starves
 *   - Every move costs 1 energy, every food gives +5 energy (max 20) and +10 score
 *
 * CRUD:
 *   Create : create worm, add food (manual / random)
 *   Read   : display board, worm status (queue contents), list food
 *   Update : rename worm, move worm (changes the queue)
 *   Delete : remove food, delete worm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define SIZE      10
#define MAX_FOOD  20
#define NAME_LEN  30
#define START_EN  10
#define MAX_EN    20
#define FOOD_EN   5

/* ---------------- Queue (worm body) ---------------- */
typedef struct Seg {
    int r, c;
    struct Seg *next;
} Seg;

Seg *front = NULL;   /* tail of worm */
Seg *rear  = NULL;   /* head of worm */
int  wormLen = 0;

/* ---------------- Worm state ---------------- */
int  created = 0, alive = 0;
char wormName[NAME_LEN];
int  energy = 0, score = 0, moves = 0, foodEaten = 0;

/* ---------------- Food array ---------------- */
int foodR[MAX_FOOD], foodC[MAX_FOOD], foodCount = 0;

/* ================= Input helpers ================= */
void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\r\n")] = '\0';
}

int readInt(const char *prompt, int min, int max) {
    char line[64], *end; long v;
    while (1) {
        readLine(prompt, line, sizeof line);
        v = strtol(line, &end, 10);
        if (end != line && *end == '\0' && v >= min && v <= max) return (int)v;
        printf("  Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

/* ================= Queue operations ================= */
void enqueue(int r, int c) {
    Seg *s = (Seg *)malloc(sizeof(Seg));
    if (!s) { printf("  Memory error!\n"); exit(1); }
    s->r = r; s->c = c; s->next = NULL;
    if (rear == NULL) front = rear = s;
    else { rear->next = s; rear = s; }
    wormLen++;
}

void dequeue(void) {
    if (front == NULL) return;
    Seg *t = front;
    front = front->next;
    if (front == NULL) rear = NULL;
    free(t);
    wormLen--;
}

void clearQueue(void) { while (front) dequeue(); }

int isBody(int r, int c) {
    for (Seg *p = front; p; p = p->next)
        if (p->r == r && p->c == c) return 1;
    return 0;
}

/* ================= Food (array) ================= */
int findFood(int r, int c) {
    for (int i = 0; i < foodCount; i++)
        if (foodR[i] == r && foodC[i] == c) return i;
    return -1;
}

void removeFoodAt(int i) {                                      /* D */
    for (int j = i; j < foodCount - 1; j++) { foodR[j] = foodR[j+1]; foodC[j] = foodC[j+1]; }
    foodCount--;
}

void addFoodManual(void) {                                      /* C */
    if (foodCount >= MAX_FOOD) { printf("  Food limit reached.\n"); return; }
    int r = readInt("  Row (0-9): ", 0, SIZE - 1);
    int c = readInt("  Col (0-9): ", 0, SIZE - 1);
    if (isBody(r, c))       { printf("  Cell is occupied by the worm.\n"); return; }
    if (findFood(r, c) >= 0){ printf("  Food already there.\n"); return; }
    foodR[foodCount] = r; foodC[foodCount] = c; foodCount++;
    printf("  [OK] Food placed at (%d,%d).\n", r, c);
}

void addFoodRandom(void) {                                      /* C */
    if (foodCount >= MAX_FOOD) { printf("  Food limit reached.\n"); return; }
    for (int t = 0; t < 500; t++) {
        int r = rand() % SIZE, c = rand() % SIZE;
        if (!isBody(r, c) && findFood(r, c) < 0) {
            foodR[foodCount] = r; foodC[foodCount] = c; foodCount++;
            printf("  [OK] Random food placed at (%d,%d).\n", r, c);
            return;
        }
    }
    printf("  No free cell found.\n");
}

void listFood(void) {                                           /* R */
    if (foodCount == 0) { printf("  No food on the board.\n"); return; }
    printf("  Food items (%d):\n", foodCount);
    for (int i = 0; i < foodCount; i++)
        printf("   %d. (%d,%d)\n", i + 1, foodR[i], foodC[i]);
}

void removeFoodMenu(void) {                                     /* D */
    if (foodCount == 0) { printf("  No food on the board.\n"); return; }
    listFood();
    int n = readInt("  Remove which food number: ", 1, foodCount);
    printf("  [OK] Food at (%d,%d) removed.\n", foodR[n-1], foodC[n-1]);
    removeFoodAt(n - 1);
}

void foodMenu(void) {
    int ch;
    do {
        printf("\n  --- FOOD MENU ---\n  1. Add (manual)  2. Add (random)  3. List  4. Remove  0. Back\n");
        ch = readInt("  Choice: ", 0, 4);
        switch (ch) {
            case 1: addFoodManual();  break;
            case 2: addFoodRandom();  break;
            case 3: listFood();       break;
            case 4: removeFoodMenu(); break;
        }
    } while (ch != 0);
}

/* ================= Worm CRUD ================= */
void createWorm(void) {                                         /* C */
    if (created) { printf("  A worm already exists. Delete it first.\n"); return; }
    readLine("  Worm name: ", wormName, sizeof wormName);
    if (!wormName[0]) strcpy(wormName, "Wormy");
    int r = readInt("  Head start row (0-9): ", 0, SIZE - 1);
    int c = readInt("  Head start col (2-9): ", 2, SIZE - 1);
    if (findFood(r, c) >= 0) removeFoodAt(findFood(r, c));
    /* initial length 3, laid out horizontally; enqueue tail first, head last */
    enqueue(r, c - 2); enqueue(r, c - 1); enqueue(r, c);
    for (int k = 1; k <= 2; k++) if (findFood(r, c - k) >= 0) removeFoodAt(findFood(r, c - k));
    created = alive = 1;
    energy = START_EN; score = moves = foodEaten = 0;
    printf("  [OK] Worm '%s' created (length %d, energy %d). Head at (%d,%d).\n",
           wormName, wormLen, energy, r, c);
}

void deleteWorm(void) {                                         /* D */
    if (!created) { printf("  No worm to delete.\n"); return; }
    clearQueue();
    created = alive = 0;
    printf("  [OK] Worm '%s' deleted.\n", wormName);
}

void renameWorm(void) {                                         /* U */
    if (!created) { printf("  Create a worm first.\n"); return; }
    char nm[NAME_LEN];
    readLine("  New name: ", nm, sizeof nm);
    if (!nm[0]) { printf("  Name unchanged.\n"); return; }
    strcpy(wormName, nm);
    printf("  [OK] Worm renamed to '%s'.\n", wormName);
}

/* ================= Display ================= */
void displayBoard(void) {                                       /* R */
    printf("\n    ");
    for (int c = 0; c < SIZE; c++) printf("%d ", c);
    printf("\n   +");
    for (int c = 0; c < SIZE; c++) printf("--");
    printf("-+\n");
    for (int r = 0; r < SIZE; r++) {
        printf(" %d | ", r);
        for (int c = 0; c < SIZE; c++) {
            char ch = '.';
            if (findFood(r, c) >= 0) ch = 'F';
            if (isBody(r, c))        ch = 'o';
            if (rear && rear->r == r && rear->c == c) ch = alive ? 'H' : 'X';
            printf("%c ", ch);
        }
        printf("|\n");
    }
    printf("   +");
    for (int c = 0; c < SIZE; c++) printf("--");
    printf("-+\n   H=head  o=body  F=food  X=dead head\n");
}

void showStatus(void) {                                         /* R */
    if (!created) { printf("  No worm created yet.\n"); return; }
    printf("\n  Worm   : %s (%s)\n", wormName, alive ? "ALIVE" : "DEAD");
    printf("  Length : %d | Energy: %d/%d | Score: %d | Moves: %d | Food eaten: %d\n",
           wormLen, energy, MAX_EN, score, moves, foodEaten);
    printf("  Queue  : TAIL(front) -> ");
    for (Seg *p = front; p; p = p->next)
        printf("(%d,%d)%s", p->r, p->c, p->next ? " -> " : "");
    printf(" <- HEAD(rear)\n");
}

/* ================= Movement ================= */
void killWorm(const char *why) {
    alive = 0;
    printf("  *** %s '%s' DIED: %s Final score: %d ***\n", "Worm", wormName, why, score);
}

void stepWorm(char d) {
    int dr = 0, dc = 0;
    switch (d) {
        case 'w': dr = -1; break;
        case 's': dr =  1; break;
        case 'a': dc = -1; break;
        case 'd': dc =  1; break;
    }
    int nr = rear->r + dr, nc = rear->c + dc;
    moves++;

    if (nr < 0 || nr >= SIZE || nc < 0 || nc >= SIZE) { killWorm("hit the wall."); return; }

    int fi = findFood(nr, nc);
    /* The tail leaves its cell on a normal move, so stepping into it is safe. */
    int tailCell = (front->r == nr && front->c == nc);
    if (isBody(nr, nc) && !(tailCell && fi < 0)) { killWorm("bit its own body."); return; }

    enqueue(nr, nc);                       /* new head joins the queue */
    energy--;
    if (fi >= 0) {                         /* ate food: grow (no dequeue) */
        removeFoodAt(fi);
        energy += FOOD_EN; if (energy > MAX_EN) energy = MAX_EN;
        score += 10; foodEaten++;
        printf("  Moved %c to (%d,%d): ATE FOOD! Length %d, energy %d, score %d.\n",
               d, nr, nc, wormLen, energy, score);
    } else {
        dequeue();                         /* tail leaves the queue */
        printf("  Moved %c to (%d,%d). Length %d, energy %d.\n", d, nr, nc, wormLen, energy);
    }
    if (energy <= 0) killWorm("starved (energy reached 0).");
}

void moveWorm(void) {                                           /* U */
    if (!created) { printf("  Create a worm first.\n"); return; }
    if (!alive)   { printf("  The worm is dead. Delete it and create a new one.\n"); return; }
    char line[100];
    readLine("  Enter moves (w/a/s/d, e.g. ddss): ", line, sizeof line);
    for (int i = 0; line[i] && alive; i++) {
        char d = (char)tolower((unsigned char)line[i]);
        if (d == 'w' || d == 'a' || d == 's' || d == 'd') stepWorm(d);
        else if (!isspace((unsigned char)d)) printf("  Ignored invalid key '%c'.\n", line[i]);
    }
}

/* ================= Main ================= */
int main(void) {
    srand((unsigned)time(NULL));
    int ch;
    printf("=====================================\n");
    printf("     WORMSURVE  (Worm Survival)      \n");
    printf("=====================================\n");
    do {
        printf("\n=========1= MAIN MENU ==========\n");
        printf(" 1. Create worm\n");
        printf(" 2. Move worm (enqueue head / dequeue tail)\n");
        printf(" 3. Display board\n");
        printf(" 4. Worm status (queue contents)\n");
        printf(" 5. Rename worm\n");
        printf(" 6. Food menu (add / list / remove)\n");
        printf(" 7. Delete worm\n");
        printf(" 0. Exit\n");
        ch = readInt("Enter choice: ", 0, 7);
        switch (ch) {
            case 1: createWorm();   break;
            case 2: moveWorm();     break;
            case 3: displayBoard(); break;
            case 4: showStatus();   break;
            case 5: renameWorm();   break;
            case 6: foodMenu();     break;
            case 7: deleteWorm();   break;
            case 0: printf("Goodbye!\n"); break;
        }
    } while (ch != 0);
    clearQueue();
    return 0;
}