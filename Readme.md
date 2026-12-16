# University Print Shop Management System

A console-based C++ application that simulates a university print shop. The system manages customers, printing services, waiting print jobs, completed-job history, service-price changes, and paper inventory.

The project is designed to practise implementing data structures manually, applying object-oriented programming (OOP), and organizing a multi-file C++ application. Everything runs in memory: there is no GUI, database, or file saving.

## Features

### Customer Management
- Register customers using a unique, positive ID and a non-empty name.
- Find a customer by ID.
- Display all registered customers.
- Store customers in a singly linked list.

### Printing Services
- Display the available printing services and their current prices.
- Support three predefined services:
  - Black-and-white printing
  - Colour printing
  - Photo printing
- Change a service's price (the new price must be positive).
- Undo price changes, including repeated undo operations.
- Store the three services in an array and price-change records in an array-based stack.

### Print Job Management
- Submit a print job for an existing customer.
- Validate the customer ID, service ID, and page count.
- Capture the service's current unit price when the job is submitted. Later price changes do not affect jobs that are already waiting.
- Display waiting jobs in arrival order.
- Process the oldest waiting job.
- Cancel a waiting job by its job ID; the order of the remaining jobs is kept.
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
| Array-based stack | Keeping price-change records for undo (up to 20) | `ServiceManager` |
| Singly linked list | Customer records | `CustomerList` |
| Circular array queue | Waiting print jobs, with a capacity of 20 | `PrintQueue` |
| Doubly linked list | Completed print-job history, with `head` and `tail` pointers | `CompletedHistory` |
| Binary Search Tree (BST) | Paper inventory records, ordered by paper ID | `PaperStock` |
| Pointers (`new` / `delete`) | Linked-list and BST nodes | `CustomerList`, `CompletedHistory`, `PaperStock` |

The linked-list nodes and BST nodes are dynamically allocated using `new` and released using `delete` in the destructors when the program ends.

The project avoids standard-library containers such as `vector`, `list`, `queue`, `stack`, and `map` for its core data structures.

## Project Structure

```text
UniversityPrintShop/
├── main.cpp
├── Customer.h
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

- `main.cpp` — Displays the main menu, reads and validates user input, and connects the different modules. It also contains the Paper Stock submenu.
- `Customer.h` — The customer record (ID and name).
- `CustomerList.h/.cpp` — Implements customer management using a singly linked list.
- `ServiceManager.h/.cpp` — Manages printing services, their prices, and the price-change undo stack.
- `PrintQueue.h/.cpp` — Defines the `PrintJob` record and implements the waiting print-job queue using a circular array.
- `CompletedHistory.h/.cpp` — Stores completed jobs in a doubly linked list and supports forward and backward traversal.
- `PaperStock/PaperStock.h/.cpp` — Implements paper inventory management using a Binary Search Tree.

User input is read and validated in `main.cpp`, which then calls the operations exposed by the data-structure classes. The classes print the result messages of their operations.

## Build and Run

The project requires a C++ compiler such as `g++` with C++17 support.

From the project root directory:

```bash
g++ -std=c++17 -Wall \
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

On Windows, run `printshop.exe` instead.

## Usage

Choose an option by typing its number and pressing Enter. The menu is shown again after every action until you choose `0`.

### Main Menu

| # | Option | What it does |
|---|---|---|
| 1 | Register customer | Adds a customer (positive unique ID and a name) |
| 2 | Find customer | Searches for a customer by ID |
| 3 | List customers | Shows all registered customers |
| 4 | Show services | Shows the services and their current prices |
| 5 | Submit print job | Adds a job for an existing customer to the waiting queue |
| 6 | Show waiting jobs | Shows waiting jobs in arrival order |
| 7 | Cancel waiting job | Removes a waiting job by its ID |
| 8 | Process next job | Moves the oldest waiting job to the completed history |
| 9 | History oldest first | Completed jobs from oldest to newest |
| 10 | History newest first | Completed jobs from newest to oldest |
| 11 | Change service price | Sets a new price for a service |
| 12 | Undo price change | Restores the price from before the last change |
| 13 | Paper Stock Management | Opens the Paper Stock submenu |
| 0 | Exit | Closes the program |

### Paper Stock Submenu

| # | Option | What it does |
|---|---|---|
| 1 | Receive Paper | Adds a new paper type, or increases the quantity of an existing one |
| 2 | Check Paper Stock | Shows the name and available quantity of a paper |
| 3 | Issue Paper | Removes paper from stock (rejected if the paper does not exist or the quantity is not enough) |
| 4 | Display All Papers | Lists all papers sorted by ID |
| 0 | Back to Main Menu | Returns to the main menu |

### Initial Printing Services

The project uses the following sample services and prices:

| ID | Service | Price per page |
|---|---|---:|
| 1 | Black-and-white | EGP 2 |
| 2 | Colour | EGP 5 |
| 3 | Photo printing | EGP 10 |

These are sample initial prices. The user can change service prices through the main menu.

### Example Session

```text
Choice: 1
Customer ID: 11
Customer name: Mona Ali
Customer registered successfully.

Choice: 5
Customer ID: 11
Service ID: 1
Number of pages: 4
Job 101 added to waiting queue.
Unit price: EGP 2 | Total: EGP 8

Choice: 11
Service ID: 1
New price: 3
Service 1 price changed: EGP 2 to EGP 3

Choice: 8
Processed job 101 | Customer 11 | Total EGP 8

Choice: 9
Completed history: oldest first
101 | Customer 11 | Black-and-white | 4 pages | EGP 8 | Tue Dec 15 09:50:14 2026

Choice: 12
Undo complete: service 1 restored to EGP 2
```

Note that the total of job 101 stays EGP 8 even though the service price changed to EGP 3 before the job was processed.

Paper Stock example:

```text
Choice: 13
Choice: 1
Paper ID: 101
Paper Name: A4 white
Quantity: 500
New paper added successfully.

Choice: 3
Paper ID: 101
Quantity: 150
Paper issued successfully.
Remaining quantity: 350
```

## How It Works

- **Price capture:** A print job stores the unit price that was active when the job was submitted. Updating or undoing a service price does not change the price stored in an existing job.
- **Circular queue:** `PrintQueue` keeps `front`, `rear`, and `count` over a fixed array of 20 jobs and uses `% 20` to wrap around. Jobs are stored by value, not by pointer. A 21st job is rejected and no existing job is overwritten.
- **Cancel:** `cancelJob` finds the job in the circular array, shifts the jobs after it one step back, and moves `rear` back, so the queue stays in first-in-first-out order.
- **Completed history:** `CompletedHistory` appends at `tail` and maintains both `next` and `previous` links, so it can be printed in both directions. Each node also stores its completion time (`time(0)` converted with `ctime`).
- **Undo stack:** Before a price changes, the old price is pushed onto an array stack of 20 records. Undo pops the last record and restores that price without creating a new record. When the stack is full, new price changes are rejected.
- **Paper inventory:** Papers are stored in a binary search tree keyed by paper ID. An in-order traversal displays the records in ascending ID order without any sorting step. A paper whose quantity reaches 0 stays in the tree.
- **Existing paper IDs:** Receiving more paper with an existing ID increases its quantity rather than creating a duplicate record.
- **Memory management:** Dynamically allocated linked-list and BST nodes are released in the destructors of `CustomerList`, `CompletedHistory`, and `PaperStock`.

## Input Validation and Error Handling

Invalid input never crashes the program, and a rejected operation leaves the existing data unchanged.

| Situation | Result |
|---|---|
| Duplicate customer ID | `Customer ID already exists.` — nothing is added |
| Unknown customer ID | `Customer not found; job not added.` |
| Unknown service ID | `Invalid service ID; job not added.` |
| Page count, price, or quantity of 0 or less | Rejected with a message |
| Waiting queue full (20 jobs) | `Queue is full; job not added.` |
| Undo stack full (20 changes) | `Undo history is full. Price change rejected.` |
| Process or cancel with an empty queue | `No waiting jobs ...` — nothing changes |
| History while empty | `No completed jobs.` |
| Undo with nothing to undo | `No price changes to undo.` |
| Letters instead of a number in the main menu | `Invalid input; please enter a menu number.` |
| Menu number that does not exist | `Invalid menu option.` |
| Issue paper that does not exist, or more than available | `Paper not found.` / `Not enough paper in stock.` |

## Testing

The program was tested manually. The cases covered include:

- Customer registration, search, and listing; duplicate and unknown customer IDs
- Invalid service IDs, zero and negative page counts or prices, and non-numeric menu input
- Empty queue, empty history, and undo with an empty stack
- Queue order, processing, and the history in both directions
- Two price changes followed by two undos, and undo across different services
- Existing jobs keeping their original price after a price change
- Queue capacity of 20, rejection of the 21st job, and wraparound after several dequeues
- Undo stack capacity of 20 and reuse after a pop
- Paper stock: new paper, adding to an existing paper, issuing, not enough stock, unknown paper, reaching exactly 0, and sorted display

## Limitations

- Data is stored in memory only. Customer records, jobs, history, service-price changes, and paper quantities are not saved to a file or database.
- The printing services are predefined and limited to three.
- Job IDs start from 101 each time the program runs.
- The waiting-job queue and price-change undo stack have a capacity of 20 entries.
- Paper Stock currently operates as its own inventory module. Paper is not automatically deducted from stock when a print job is submitted or processed.
- The project does not currently implement redo for service-price changes.

## Team

| Name | ID |
|---|---|
| | |
| | |
| | |# University Print Shop Management System

A console-based C++ application that simulates a university print shop. The system manages customers, printing services, waiting print jobs, completed-job history, service-price changes, and paper inventory.

The project is designed to practise implementing data structures manually, applying object-oriented programming (OOP), and organizing a multi-file C++ application. Everything runs in memory: there is no GUI, database, or file saving.

## Features

### Customer Management
- Register customers using a unique, positive ID and a non-empty name.
- Find a customer by ID.
- Display all registered customers.
- Store customers in a singly linked list.

### Printing Services
- Display the available printing services and their current prices.
- Support three predefined services:
  - Black-and-white printing
  - Colour printing
  - Photo printing
- Change a service's price (the new price must be positive).
- Undo price changes, including repeated undo operations.
- Store the three services in an array and price-change records in an array-based stack.

### Print Job Management
- Submit a print job for an existing customer.
- Validate the customer ID, service ID, and page count.
- Capture the service's current unit price when the job is submitted. Later price changes do not affect jobs that are already waiting.
- Display waiting jobs in arrival order.
- Process the oldest waiting job.
- Cancel a waiting job by its job ID; the order of the remaining jobs is kept.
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
| Array-based stack | Keeping price-change records for undo (up to 20) | `ServiceManager` |
| Singly linked list | Customer records | `CustomerList` |
| Circular array queue | Waiting print jobs, with a capacity of 20 | `PrintQueue` |
| Doubly linked list | Completed print-job history, with `head` and `tail` pointers | `CompletedHistory` |
| Binary Search Tree (BST) | Paper inventory records, ordered by paper ID | `PaperStock` |
| Pointers (`new` / `delete`) | Linked-list and BST nodes | `CustomerList`, `CompletedHistory`, `PaperStock` |

The linked-list nodes and BST nodes are dynamically allocated using `new` and released using `delete` in the destructors when the program ends.

The project avoids standard-library containers such as `vector`, `list`, `queue`, `stack`, and `map` for its core data structures.

## Project Structure

```text
UniversityPrintShop/
├── main.cpp
├── Customer.h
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

- `main.cpp` — Displays the main menu, reads and validates user input, and connects the different modules. It also contains the Paper Stock submenu.
- `Customer.h` — The customer record (ID and name).
- `CustomerList.h/.cpp` — Implements customer management using a singly linked list.
- `ServiceManager.h/.cpp` — Manages printing services, their prices, and the price-change undo stack.
- `PrintQueue.h/.cpp` — Defines the `PrintJob` record and implements the waiting print-job queue using a circular array.
- `CompletedHistory.h/.cpp` — Stores completed jobs in a doubly linked list and supports forward and backward traversal.
- `PaperStock/PaperStock.h/.cpp` — Implements paper inventory management using a Binary Search Tree.

User input is read and validated in `main.cpp`, which then calls the operations exposed by the data-structure classes. The classes print the result messages of their operations.

## Build and Run

The project requires a C++ compiler such as `g++` with C++17 support.

From the project root directory:

```bash
g++ -std=c++17 -Wall \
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

On Windows, run `printshop.exe` instead.

## Usage

Choose an option by typing its number and pressing Enter. The menu is shown again after every action until you choose `0`.

### Main Menu

| # | Option | What it does |
|---|---|---|
| 1 | Register customer | Adds a customer (positive unique ID and a name) |
| 2 | Find customer | Searches for a customer by ID |
| 3 | List customers | Shows all registered customers |
| 4 | Show services | Shows the services and their current prices |
| 5 | Submit print job | Adds a job for an existing customer to the waiting queue |
| 6 | Show waiting jobs | Shows waiting jobs in arrival order |
| 7 | Cancel waiting job | Removes a waiting job by its ID |
| 8 | Process next job | Moves the oldest waiting job to the completed history |
| 9 | History oldest first | Completed jobs from oldest to newest |
| 10 | History newest first | Completed jobs from newest to oldest |
| 11 | Change service price | Sets a new price for a service |
| 12 | Undo price change | Restores the price from before the last change |
| 13 | Paper Stock Management | Opens the Paper Stock submenu |
| 0 | Exit | Closes the program |

### Paper Stock Submenu

| # | Option | What it does |
|---|---|---|
| 1 | Receive Paper | Adds a new paper type, or increases the quantity of an existing one |
| 2 | Check Paper Stock | Shows the name and available quantity of a paper |
| 3 | Issue Paper | Removes paper from stock (rejected if the paper does not exist or the quantity is not enough) |
| 4 | Display All Papers | Lists all papers sorted by ID |
| 0 | Back to Main Menu | Returns to the main menu |

### Initial Printing Services

The project uses the following sample services and prices:

| ID | Service | Price per page |
|---|---|---:|
| 1 | Black-and-white | EGP 2 |
| 2 | Colour | EGP 5 |
| 3 | Photo printing | EGP 10 |

These are sample initial prices. The user can change service prices through the main menu.

### Example Session

```text
Choice: 1
Customer ID: 11
Customer name: Mona Ali
Customer registered successfully.

Choice: 5
Customer ID: 11
Service ID: 1
Number of pages: 4
Job 101 added to waiting queue.
Unit price: EGP 2 | Total: EGP 8

Choice: 11
Service ID: 1
New price: 3
Service 1 price changed: EGP 2 to EGP 3

Choice: 8
Processed job 101 | Customer 11 | Total EGP 8

Choice: 9
Completed history: oldest first
101 | Customer 11 | Black-and-white | 4 pages | EGP 8 | Tue Dec 15 09:50:14 2026

Choice: 12
Undo complete: service 1 restored to EGP 2
```

Note that the total of job 101 stays EGP 8 even though the service price changed to EGP 3 before the job was processed.

Paper Stock example:

```text
Choice: 13
Choice: 1
Paper ID: 101
Paper Name: A4 white
Quantity: 500
New paper added successfully.

Choice: 3
Paper ID: 101
Quantity: 150
Paper issued successfully.
Remaining quantity: 350
```

## How It Works

- **Price capture:** A print job stores the unit price that was active when the job was submitted. Updating or undoing a service price does not change the price stored in an existing job.
- **Circular queue:** `PrintQueue` keeps `front`, `rear`, and `count` over a fixed array of 20 jobs and uses `% 20` to wrap around. Jobs are stored by value, not by pointer. A 21st job is rejected and no existing job is overwritten.
- **Cancel:** `cancelJob` finds the job in the circular array, shifts the jobs after it one step back, and moves `rear` back, so the queue stays in first-in-first-out order.
- **Completed history:** `CompletedHistory` appends at `tail` and maintains both `next` and `previous` links, so it can be printed in both directions. Each node also stores its completion time (`time(0)` converted with `ctime`).
- **Undo stack:** Before a price changes, the old price is pushed onto an array stack of 20 records. Undo pops the last record and restores that price without creating a new record. When the stack is full, new price changes are rejected.
- **Paper inventory:** Papers are stored in a binary search tree keyed by paper ID. An in-order traversal displays the records in ascending ID order without any sorting step. A paper whose quantity reaches 0 stays in the tree.
- **Existing paper IDs:** Receiving more paper with an existing ID increases its quantity rather than creating a duplicate record.
- **Memory management:** Dynamically allocated linked-list and BST nodes are released in the destructors of `CustomerList`, `CompletedHistory`, and `PaperStock`.

## Input Validation and Error Handling

Invalid input never crashes the program, and a rejected operation leaves the existing data unchanged.

| Situation | Result |
|---|---|
| Duplicate customer ID | `Customer ID already exists.` — nothing is added |
| Unknown customer ID | `Customer not found; job not added.` |
| Unknown service ID | `Invalid service ID; job not added.` |
| Page count, price, or quantity of 0 or less | Rejected with a message |
| Waiting queue full (20 jobs) | `Queue is full; job not added.` |
| Undo stack full (20 changes) | `Undo history is full. Price change rejected.` |
| Process or cancel with an empty queue | `No waiting jobs ...` — nothing changes |
| History while empty | `No completed jobs.` |
| Undo with nothing to undo | `No price changes to undo.` |
| Letters instead of a number in the main menu | `Invalid input; please enter a menu number.` |
| Menu number that does not exist | `Invalid menu option.` |
| Issue paper that does not exist, or more than available | `Paper not found.` / `Not enough paper in stock.` |

## Testing

The program was tested manually. The cases covered include:

- Customer registration, search, and listing; duplicate and unknown customer IDs
- Invalid service IDs, zero and negative page counts or prices, and non-numeric menu input
- Empty queue, empty history, and undo with an empty stack
- Queue order, processing, and the history in both directions
- Two price changes followed by two undos, and undo across different services
- Existing jobs keeping their original price after a price change
- Queue capacity of 20, rejection of the 21st job, and wraparound after several dequeues
- Undo stack capacity of 20 and reuse after a pop
- Paper stock: new paper, adding to an existing paper, issuing, not enough stock, unknown paper, reaching exactly 0, and sorted display

## Limitations

- Data is stored in memory only. Customer records, jobs, history, service-price changes, and paper quantities are not saved to a file or database.
- The printing services are predefined and limited to three.
- Job IDs start from 101 each time the program runs.
- The waiting-job queue and price-change undo stack have a capacity of 20 entries.
- Paper Stock currently operates as its own inventory module. Paper is not automatically deducted from stock when a print job is submitted or processed.
- The project does not currently implement redo for service-price changes.

