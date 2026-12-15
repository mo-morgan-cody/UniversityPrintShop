# University Print Shop Management System

A console-based C++ application that simulates a university print shop. The system manages customers, printing services, waiting print jobs, completed-job history, service-price changes, and paper inventory.

The project is designed to practise implementing data structures manually, applying object-oriented programming (OOP), and organizing a multi-file C++ application.

## Features

### Customer Management
- Register customers using a unique, positive ID and a name.
- Find a customer by ID.
- Display all registered customers.
- Store customers in a singly linked list.

### Printing Services
- Display the available printing services and their current prices.
- Support three predefined services:
  - Black-and-white printing
  - Colour printing
  - Photo printing
- Change a service's price.
- Undo price changes, including repeated undo operations.
- Store the three services in an array and price-change records in an array-based stack.

### Print Job Management
- Submit a print job for an existing customer.
- Validate the customer ID, service ID, and page count.
- Capture the service's current unit price when the job is submitted. Later price changes do not affect jobs that are already waiting.
- Display waiting jobs in arrival order.
- Process the oldest waiting job.
- Cancel a waiting job by its job ID.
- Assign job IDs starting from 101.

### Completed Job History
- Move processed jobs into the completed-job history.
- Display completed jobs from oldest to newest.
- Display completed jobs from newest to oldest.
- Record the completion date and time for each completed job.

### Paper Stock Management
- Add a new paper type using its ID, name, and available quantity.
- Increase the quantity when paper with an existing ID is received again.
- Check the available quantity of a paper type by ID.
- Issue a requested quantity of paper, provided enough stock is available.
- Display all paper types in ascending order of their IDs.
- Organize paper records using a Binary Search Tree (BST).

> **Current integration note:** Paper Stock is available as a separate option in the main project menu. At this stage, its stock operations are managed independently; automatic deduction of paper when a print job is processed is not yet implemented.

## Data Structures

| Data structure | Used for | Class / component |
|---|---|---|
| Array | The three printing services and their prices | `ServiceManager` |
| Array-based stack | Keeping price-change records for undo | `ServiceManager` |
| Singly linked list | Customer records | `CustomerList` |
| Circular array queue | Waiting print jobs, with a capacity of 20 | `PrintQueue` |
| Doubly linked list | Completed print-job history, with `head` and `tail` pointers | `CompletedHistory` |
| Binary Search Tree (BST) | Paper inventory records, ordered by paper ID | `PaperStock` |

The linked-list nodes and BST nodes are dynamically allocated using `new` and released using `delete` in the relevant cleanup functions and destructors.

The project avoids standard-library containers such as `vector`, `list`, `queue`, `stack`, and `map` for its core data structures.

## Project Structure

```text
UniversityPrintShop/
├── main.cpp
├── PrintShopTypes.h
├── CustomerList.h
├── CustomerList.cpp
├── ServiceManager.h
├── ServiceManager.cpp
├── PrintQueue.h
├── PrintQueue.cpp
├── CompletedHistory.h
├── CompletedHistory.cpp
└── PaperStock/
    ├── PaperStock.h
    └── PaperStock.cpp
```

### Main Components

- `main.cpp` — Displays the main menu, handles user input, and connects the different modules.
- `PrintShopTypes.h` — Contains shared data types used by the project, such as customer and print-job records.
- `CustomerList.h/.cpp` — Implements customer management using a singly linked list.
- `ServiceManager.h/.cpp` — Manages printing services, their prices, and the price-change undo stack.
- `PrintQueue.h/.cpp` — Implements the waiting print-job queue using a circular array.
- `CompletedHistory.h/.cpp` — Stores completed jobs in a doubly linked list and supports forward and backward traversal.
- `PaperStock/PaperStock.h/.cpp` — Implements paper inventory management using a Binary Search Tree.

Menu handling is kept in the main project's `main.cpp`. The data-structure modules expose operations that the main program calls.

There should be only **one `main()` function** in the integrated project. If a separate `main.cpp` was used to test the Paper Stock module, do not include that test file in the integrated project's build.

## Main Menu

The main menu includes the original print-shop operations and the Paper Stock module:

```text
1. Register customer
2. Find customer
3. List customers
4. Show services
5. Submit print job
6. Show waiting jobs
7. Cancel waiting job
8. Process next job
9. History oldest first
10. History newest first
11. Change service price
12. Undo price change
13. Paper Stock Management
0. Exit
```

The Paper Stock submenu provides:

```text
1. Receive Paper
2. Check Paper Stock
3. Issue Paper
4. Display All Papers
0. Back to Main Menu
```

## Initial Printing Services

The project uses the following sample services and prices:

| ID | Service | Price per page |
|---|---|---:|
| 1 | Black-and-white | EGP 2 |
| 2 | Colour | EGP 5 |
| 3 | Photo printing | EGP 10 |

These are sample initial prices. The user can change service prices through the main menu.

## Build and Run

The project requires a C++ compiler that supports the language features used by the source files.

From the project root directory, compile the integrated project by listing its `.cpp` files. For example:

```bash
g++ -std=c++11 -Wall -Wextra \
    main.cpp \
    CustomerList.cpp \
    ServiceManager.cpp \
    PrintQueue.cpp \
    CompletedHistory.cpp \
    PaperStock/PaperStock.cpp \
    -o printshop
```

Run the application:

```bash
./printshop
```

Do not add a separate Paper Stock test `main.cpp` to this build command. The integrated application must be built with the project's main `main.cpp` only.

## Design Notes

- **Price capture:** A print job stores the unit price that was active when the job was submitted. Updating or undoing a service price does not change the price stored in an existing job.
- **Queue order:** The circular queue processes jobs in arrival order.
- **Completed history:** The doubly linked list supports traversal from the oldest completed job to the newest, and in the reverse direction.
- **Paper inventory ordering:** The BST organizes paper records by paper ID. An in-order traversal displays the records in ascending ID order.
- **Existing paper IDs:** Receiving more paper with an existing ID increases its quantity rather than creating a duplicate record.
- **Input validation:** Numeric input is checked, and invalid values are rejected before the related operation is performed.
- **Memory management:** Dynamically allocated linked-list and BST nodes are released during cleanup.

## Limitations

- Data is stored in memory only. Customer records, jobs, history, service-price changes, and paper quantities are not saved to a file or database.
- The printing services are predefined and limited to three.
- Job IDs start from 101 each time the program runs.
- The waiting-job queue and price-change undo stack have a capacity of 20 entries.
- Paper Stock currently operates as its own inventory module. Paper is not automatically deducted from stock when a print job is submitted or processed.
- The project does not currently implement redo for service-price changes.