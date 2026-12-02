/*
 * Hospital Emergency Triage System
 * Data structure : Priority Queue implemented as a binary MIN-HEAP (array based)
 * Course         : 1BAI303 Data Structures and Applications - Capstone AAT
 *
 * Priority rule  : lower severity number = more critical = treated first.
 *                  Same severity -> earlier arrival is treated first (FIFO tie-break).
 * No STL / library containers: the heap, its sift-up / sift-down and every
 * operation are written by hand below.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX      100      /* heap capacity (ER beds + waiting area)   */
#define NAME_LEN 50

typedef struct {
    int  id;              /* unique patient ID                        */
    char name[NAME_LEN];
    int  severity;        /* 1 (critical) .. 5 (non-urgent)           */
    long arrival;         /* arrival sequence number, for tie-break   */
} Patient;

typedef struct {
    Patient data[MAX];    /* the heap array: parent(i) = (i-1)/2      */
    int     size;
    long    counter;      /* increases with every admission           */
} Heap;

static const char *LEVEL[] = {
    "", "Critical", "Emergent", "Urgent", "Less urgent", "Non-urgent"
};

/* ---------------------------------------------------------------- */
/*  Heap core                                                        */
/* ---------------------------------------------------------------- */

/* returns 1 if a must be treated before b */
static int higher(const Patient *a, const Patient *b) {
    if (a->severity != b->severity) return a->severity < b->severity;
    return a->arrival < b->arrival;
}

static void swap(Patient *a, Patient *b) {
    Patient t = *a; *a = *b; *b = t;
}

static void init(Heap *h) { h->size = 0; h->counter = 0; }
static int  isEmpty(const Heap *h) { return h->size == 0; }
static int  isFull(const Heap *h)  { return h->size == MAX; }

/* move element at i up until heap property holds        O(log n) */
static void siftUp(Heap *h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (higher(&h->data[i], &h->data[p])) {
            swap(&h->data[i], &h->data[p]);
            i = p;
        } else break;
    }
}

/* move element at i down until heap property holds      O(log n) */
static void siftDown(Heap *h, int i) {
    for (;;) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;
        if (l < h->size && higher(&h->data[l], &h->data[best])) best = l;
        if (r < h->size && higher(&h->data[r], &h->data[best])) best = r;
        if (best == i) break;
        swap(&h->data[i], &h->data[best]);
        i = best;
    }
}

/* linear search by ID; returns index or -1                 O(n) */
static int findIndex(const Heap *h, int id) {
    for (int i = 0; i < h->size; i++)
        if (h->data[i].id == id) return i;
    return -1;
}

/* admit a patient                                       O(log n)
 * returns 0 ok, -1 full, -2 duplicate ID                        */
static int insert(Heap *h, int id, const char *name, int severity) {
    if (isFull(h)) return -1;
    if (findIndex(h, id) != -1) return -2;
    Patient p;
    p.id = id;
    strncpy(p.name, name, NAME_LEN - 1);
    p.name[NAME_LEN - 1] = '\0';
    p.severity = severity;
    p.arrival = h->counter++;
    h->data[h->size] = p;
    siftUp(h, h->size);
    h->size++;
    return 0;
}

/* look at the most critical patient                        O(1) */
static int peek(const Heap *h, Patient *out) {
    if (isEmpty(h)) return 0;
    *out = h->data[0];
    return 1;
}

/* remove element at index i                             O(log n) */
static void removeAt(Heap *h, int i) {
    h->data[i] = h->data[h->size - 1];
    h->size--;
    if (i < h->size) {          /* the moved element may need to go either way */
        siftUp(h, i);
        siftDown(h, i);
    }
}

/* treat (remove) the most critical patient              O(log n) */
static int extractMin(Heap *h, Patient *out) {
    if (isEmpty(h)) return 0;
    *out = h->data[0];
    removeAt(h, 0);
    return 1;
}

/* change severity (patient's condition got better/worse)
 * O(n) to find + O(log n) to fix heap
 * returns 0 ok, -1 not found                                    */
static int updateSeverity(Heap *h, int id, int newSev) {
    int i = findIndex(h, id);
    if (i == -1) return -1;
    h->data[i].severity = newSev;
    siftUp(h, i);
    siftDown(h, i);
    return 0;
}

/* discharge / cancel a patient by ID                O(n + log n) */
static int removeById(Heap *h, int id) {
    int i = findIndex(h, id);
    if (i == -1) return -1;
    removeAt(h, i);
    return 0;
}

/* print waiting list in treatment order without disturbing the heap:
 * work on a copy and extract repeatedly                  O(n log n) */
static void display(const Heap *h) {
    if (isEmpty(h)) { printf("\n  Waiting room is empty.\n"); return; }
    Heap *tmp = (Heap *)malloc(sizeof(Heap));
    if (!tmp) { printf("  Out of memory.\n"); return; }
    *tmp = *h;
    printf("\n  %-4s %-6s %-20s %s\n", "No.", "ID", "Name", "Severity");
    printf("  ------------------------------------------------\n");
    Patient p;
    int n = 1;
    while (extractMin(tmp, &p))
        printf("  %-4d %-6d %-20s %d - %s\n",
               n++, p.id, p.name, p.severity, LEVEL[p.severity]);
    free(tmp);
}

/* ---------------------------------------------------------------- */
/*  Safe input helpers (invalid input handling)                      */
/* ---------------------------------------------------------------- */

static int readInt(const char *prompt, int lo, int hi) {
    char buf[64], *end;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) exit(0);    /* EOF */
        long v = strtol(buf, &end, 10);
        if (end != buf && (*end == '\n' || *end == '\0') && v >= lo && v <= hi)
            return (int)v;
        printf("  Invalid input. Enter a number between %d and %d.\n", lo, hi);
    }
}

static void readName(const char *prompt, char *out, int size) {
    for (;;) {
        printf("%s", prompt);
        if (!fgets(out, size, stdin)) exit(0);
        out[strcspn(out, "\n")] = '\0';
        /* reject blank names */
        int ok = 0;
        for (char *c = out; *c; c++) if (*c != ' ' && *c != '\t') ok = 1;
        if (ok) return;
        printf("  Name cannot be empty.\n");
    }
}

static void printSeverityGuide(void) {
    printf("  Severity: 1=Critical 2=Emergent 3=Urgent 4=Less urgent 5=Non-urgent\n");
}

/* ---------------------------------------------------------------- */
/*  Menu                                                             */
/* ---------------------------------------------------------------- */

int main(void) {
    Heap h;
    init(&h);
    int choice;

    do {
        printf("\n===== HOSPITAL EMERGENCY TRIAGE =====\n");
        printf(" 1. Admit new patient\n");
        printf(" 2. Treat next patient (most critical)\n");
        printf(" 3. View next patient\n");
        printf(" 4. Update a patient's severity\n");
        printf(" 5. Discharge / remove patient by ID\n");
        printf(" 6. Search patient by ID\n");
        printf(" 7. Display waiting list (in treatment order)\n");
        printf(" 8. Number of patients waiting\n");
        printf(" 0. Exit\n");
        choice = readInt("Enter choice: ", 0, 8);

        switch (choice) {
        case 1: {
            if (isFull(&h)) { printf("  Hospital full! Cannot admit more (capacity %d).\n", MAX); break; }
            int id = readInt("  Patient ID (positive number): ", 1, 999999);
            if (findIndex(&h, id) != -1) { printf("  Duplicate ID: patient %d is already registered.\n", id); break; }
            char name[NAME_LEN];
            readName("  Patient name: ", name, NAME_LEN);
            printSeverityGuide();
            int sev = readInt("  Severity (1-5): ", 1, 5);
            insert(&h, id, name, sev);
            printf("  Admitted %s (ID %d) as %s.\n", name, id, LEVEL[sev]);
            break;
        }
        case 2: {
            Patient p;
            if (!extractMin(&h, &p)) printf("  No patients waiting.\n");
            else printf("  Treating: %s (ID %d, %s)\n", p.name, p.id, LEVEL[p.severity]);
            break;
        }
        case 3: {
            Patient p;
            if (!peek(&h, &p)) printf("  No patients waiting.\n");
            else printf("  Next: %s (ID %d, %s)\n", p.name, p.id, LEVEL[p.severity]);
            break;
        }
        case 4: {
            if (isEmpty(&h)) { printf("  No patients waiting.\n"); break; }
            int id = readInt("  Patient ID: ", 1, 999999);
            if (findIndex(&h, id) == -1) { printf("  Patient %d not found.\n", id); break; }
            printSeverityGuide();
            int sev = readInt("  New severity (1-5): ", 1, 5);
            updateSeverity(&h, id, sev);
            printf("  Patient %d is now %s.\n", id, LEVEL[sev]);
            break;
        }
        case 5: {
            if (isEmpty(&h)) { printf("  No patients waiting.\n"); break; }
            int id = readInt("  Patient ID: ", 1, 999999);
            if (removeById(&h, id) == -1) printf("  Patient %d not found.\n", id);
            else printf("  Patient %d removed.\n", id);
            break;
        }
        case 6: {
            if (isEmpty(&h)) { printf("  No patients waiting.\n"); break; }
            int id = readInt("  Patient ID: ", 1, 999999);
            int i = findIndex(&h, id);
            if (i == -1) printf("  Patient %d not found.\n", id);
            else printf("  Found: %s, severity %d - %s\n",
                        h.data[i].name, h.data[i].severity, LEVEL[h.data[i].severity]);
            break;
        }
        case 7: display(&h); break;
        case 8: printf("  %d patient(s) waiting (capacity %d).\n", h.size, MAX); break;
        case 0: printf("  Goodbye.\n"); break;
        }
    } while (choice != 0);

    return 0;
}
