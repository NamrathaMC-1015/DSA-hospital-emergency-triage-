# Hospital Emergency Triage System

**Course:** 1BAI303 Data Structures and Applications – Capstone AAT
**Language:** C  |  **Data structure:** Priority Queue as a binary **min-heap** (array based)

## 1. Problem
An emergency room cannot treat patients in arrival order. A heart-attack patient who arrives
last must be treated before a sprained ankle that arrived first. The program keeps all waiting
patients and always gives the doctor the **most critical** one next. Patients with the same
severity are served first-come-first-served.

Severity levels: 1 Critical · 2 Emergent · 3 Urgent · 4 Less urgent · 5 Non-urgent.

## 2. Why a min-heap (and why not another structure)
| Option | Admit | Get most critical | Problem |
|---|---|---|---|
| Unsorted array | O(1) | O(n) | scan every time a doctor is free |
| Sorted array / sorted linked list | O(n) | O(1) | shifting / walking on every arrival |
| Plain queue | O(1) | O(1) | ignores severity – unsafe |
| BST | O(log n)* | O(log n)* | degenerates to O(n) if skewed; more pointers |
| **Min-heap** | **O(log n)** | **O(1) peek / O(log n) remove** | – |

The heap gives guaranteed O(log n) admit and treat, uses a plain array (no pointers), and
the most critical patient is always at index 0. (*balanced case)

**Priority key:** `(severity, arrival number)` – lower is served first. The arrival number
makes the order fair for equal severity.

## 3. Operations and complexity
| Operation | How | Time |
|---|---|---|
| Admit patient | add at end, `siftUp` | O(log n) |
| Treat next patient | take root, move last to root, `siftDown` | O(log n) |
| View next patient | read `data[0]` | O(1) |
| Update severity | find by ID, change key, `siftUp` + `siftDown` | O(n) |
| Remove by ID | find, replace with last element, fix heap | O(n) |
| Search by ID | linear scan of array | O(n) |
| Display in order | copy heap, extract repeatedly (original untouched) | O(n log n) |
| Count / isEmpty / isFull | read `size` | O(1) |

Space: O(n) (fixed capacity 100).

## 4. Edge cases handled
- Treat / view / update / remove / search on an **empty** queue → friendly message
- **Full** hospital (100 patients) → admission refused
- **Duplicate** patient ID → rejected
- ID **not found** → message
- **Invalid input** (letters, out-of-range numbers, blank name) → re-prompt, no crash

## 5. Build and run
```
gcc -Wall -Wextra -o triage triage.c
./triage
```

## 6. Sample run
```
Admit: Asha(3), Ravi(1), Meena(3), John(2)
Display:
 1  102  Ravi   1 - Critical
 2  104  John   2 - Emergent
 3  101  Asha   3 - Urgent
 4  103  Meena  3 - Urgent      <- Asha arrived before Meena
Update Meena -> severity 1, Treat next -> Ravi, then Meena ...
```
(Add your own screenshots here.)

## 7. Team
| Name | USN | Role |
|---|---|---|
| _Member 1_ | _USN_ | e.g. heap core (siftUp/siftDown, insert, extract) |
| _Member 2_ | _USN_ | e.g. update/remove/search + input validation |
| _Member 3 (optional)_ | _USN_ | e.g. menu, testing, README, PPT |

## 8. Files
`triage.c` · `README.md` · `AI_LOG.md`
