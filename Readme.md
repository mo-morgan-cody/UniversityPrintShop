# University Print Shop Management System

A console application written in C++ that simulates a university print shop. It registers customers, queues print jobs, processes them in arrival order, keeps a history of completed jobs, and lets you change service prices and undo those changes.

The goal of the project is to practise **implementing data structures by hand** (no `vector`, `list`, `queue`, `stack`, or `map`), together with structured programming and OOP.

## Features

- Register a customer (unique ID + name), find a customer by ID, list all customers
- Show the three printing services and their current prices
- Submit a print job for an existing customer; the unit price is captured at submission time
- Show waiting jobs in arrival order
- Process the next job (moves exactly the oldest waiting job into the completed history)
- Show completed history from oldest to newest and from newest to oldest
- Change a service price and undo price changes (repeated undo supported)
- Input validation: duplicate or unknown IDs, non-positive page counts and prices, non-numeric input, empty and full structures

## Data structures

| Structure | Used for | Class |
|---|---|---|
| Array | The three services and their prices | `ServiceManager` |
| Singly linked list | Customers (insert, search, traverse, cleanup) | `CustomerList` |
| Circular array queue | Up to 20 waiting jobs (enqueue, dequeue, display) | `PrintQueue` |
| Doubly linked list | Completed jobs, with `head` and `tail` pointers; traversed in both directions | `CompletedHistory` |
| Array stack | Up to 20 price-change records for undo (push, pop) | `ServiceManager` |

All nodes are allocated with `new` and released with `delete` in destructors, so nothing is leaked when the program exits.

## Project structure

```
.
├── main.cpp              # menu and input handling
├── Customer.h            # Customer struct
├── CustomerList.h/.cpp   # singly linked list of customers
├── ServiceManager.h/.cpp # services array + price-change stack
├── PrintQueue.h/.cpp     # PrintJob struct + circular queue
├── CompletedHistory.h/.cpp  # doubly linked list of completed jobs
└── README.md
```

Menu handling is kept in `main.cpp`; the data-structure classes only expose their operations and keep their data `private`.

## Build and run

Requires a C++11 compiler (tested with `g++`).

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o printshop
./printshop
```

## Menu

```
1. Register customer      7. Process next job
2. Find customer          8. History oldest first
3. List customers         9. History newest first
4. Show services         10. Change service price
5. Submit print job      11. Undo price change
6. Show waiting jobs      0. Exit
```

Initial services (project sample prices, whole EGP per page):

| ID | Service | Price per page |
|---|---|---|
| 1 | Black-and-white | EGP 2 |
| 2 | Colour | EGP 5 |
| 3 | Photo printing | EGP 10 |

## Example session

Register customer 11, submit three jobs, process two, view the history, change a price and undo it:

```
Customer registered successfully.
Job 101 added to waiting queue.
Unit price: EGP 2 | Total: EGP 8
Job 102 added to waiting queue.
Unit price: EGP 5 | Total: EGP 10
Job 103 added to waiting queue.
Unit price: EGP 10 | Total: EGP 10
Processed job 101 | Customer 11 | Total EGP 8
Processed job 102 | Customer 11 | Total EGP 10
Waiting jobs: 1
103 | Customer 11 | Photo printing | 1 page | EGP 10 | EGP 10
Completed history: oldest first
101 | Customer 11 | Black-and-white | 4 pages | EGP 8
102 | Customer 11 | Colour | 2 pages | EGP 10
Completed history: newest first
102 | Customer 11 | Colour | 2 pages | EGP 10
101 | Customer 11 | Black-and-white | 4 pages | EGP 8
Service 1 price changed: EGP 2 to EGP 3
Undo complete: service 1 restored to EGP 2
```

(Prompts and the menu are omitted here for brevity.) Waiting-job lines show the job ID, customer, service, pages, unit price and total.

## Design notes

- **Price capture:** each job stores the unit price at submission time, so later price changes (or undos) never alter existing totals.
- **Queue and history store job values**, not pointers into reusable queue slots.
- **Failed operations leave data unchanged:** a full queue rejects the new job, a full undo stack rejects the price change, and invalid IDs or values are rejected before anything is modified.
- **Undo** restores the previous price and removes its record without creating another undo record. Redo is not implemented.
- **Capacity:** the queue and the undo stack each hold up to 20 entries. The queue wraps around using `% 20`.
- **Input handling:** numeric fields are checked with `cin.fail()`; invalid input is rejected and the program keeps running. Customer names are read with `getline`, so names with spaces work.

## Limitations

- Everything runs in memory only; there is no file or database persistence.
- Services are fixed at three, and job IDs start at 101 on every run.
