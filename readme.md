# 🅿️ Parking Lot Management System
### Automated Categorized Slot Allocation, FIFO Queueing & Real-Time Billing in C

<p align="center">
  <strong>A modular C application that automates vehicle entry, categorized slot allocation, FIFO waiting queue management, real-time duration-based billing, and itemized ticket/receipt generation.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Compiler-GCC-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Build-Makefile-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Data_Structures-Array_%2B_Linked_List/Queue-purple?style=for-the-badge" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Time_Tracking-time.h_%2F_difftime-0EA5E9?style=flat-square" />
  <img src="https://img.shields.io/badge/Memory-Dynamic_(malloc%2Ffree)-8B5CF6?style=flat-square" />
  <img src="https://img.shields.io/badge/Architecture-Modular_C-14B8A6?style=flat-square" />
  <img src="https://img.shields.io/badge/Platform-Linux-EF4444?style=flat-square" />
</p>

---

## 📑 Table of Contents

- [📌 Project Overview](#-project-overview)
- [🎯 Objectives](#-objectives)
- [✨ Key Features](#-key-features)
- [🏗️ System Architecture](#️-system-architecture)
- [🔄 Project Workflow](#-project-workflow)
- [🚗 Vehicle Entry & Slot Allocation](#-vehicle-entry--slot-allocation)
- [⏳ FIFO Waiting Queue & Category Dequeue](#-fifo-waiting-queue--category-dequeue)
- [💳 Real-Time Billing & Auto-Assignment](#-real-time-billing--auto-assignment)
- [💻 Software Requirements](#-software-requirements)
- [📂 Repository Structure](#-repository-structure)
- [🧪 Testing and Validation](#-testing-and-validation)
- [🛠️ Build & Execution Instructions (Makefile)](#️-build--execution-instructions-makefile)
- [🧩 Challenges and Solutions](#-challenges-and-solutions)
- [🚀 Future Enhancements](#-future-enhancements)
- [🏢 Applications](#-applications)
- [👨‍💻 Author](#-author)

---

## 📌 Project Overview

The **Parking Lot Management System** is a modular C programming application designed to automate day-to-day parking lot operations through a structured command-line interface.

The system manages a fixed 10-slot parking lot partitioned into three vehicle categories (**Bike**, **Car**, and **Truck**) using an array of `ParkingSlot` structs, paired with a dynamic **FIFO linked-list `Queue`** for vehicles arriving when their category is at full capacity.

Upon entry, each parked vehicle is dynamically allocated on the heap, assigned a unique sequential `ticket_id` (starting at `1001`), and stamped with `time(NULL)`. On exit, the system computes elapsed seconds using `difftime()`, applies ceiling-hour rounding (with a 1-hour minimum), prints an itemized receipt, frees the exiting node, and automatically promotes the earliest waiting vehicle of the matching category into the vacated slot.

### 🔍 System at a Glance

| Parameter | Description |
|---|---|
| Project | Parking Lot Management System |
| Language | C (C99 / C11 compliant) |
| Compiler & Build | GCC + `makefile` |
| Standard Libraries | `stdio.h`, `stdlib.h`, `string.h`, `time.h` |
| Total Lot Capacity | 10 Slots (`4` Bike, `4` Car, `2` Truck) |
| Rate – Bike (`BIKE = 1`) | Slots 1–4 · `$2.00 / hour` |
| Rate – Car (`CAR = 2`) | Slots 5–8 · `$5.00 / hour` |
| Rate – Truck (`TRUCK = 3`) | Slots 9–10 · `$10.00 / hour` |
| Ticket ID Sequence | Starts at `1001` |
| Billing Policy | Ceiling rounded to next full hour (Minimum `1 hr`) |

---

## 🎯 Objectives

- Implement categorized parking slot management using a fixed array of `ParkingSlot` structures.
- Automate first-available slot scanning based on incoming `VehicleType` (`BIKE`, `CAR`, `TRUCK`).
- Manage overflow vehicles fairly using a dynamic FIFO linked-list `Queue`.
- Generate unique entry tickets (`1001+`) with real-time `time_t` timestamps.
- Calculate duration-based parking fees using `difftime()` with ceiling-hour rounding.
- Automatically dequeue and park the first category-matched waiting vehicle when a slot opens.
- Separate functionality into modular `.c` and `.h` files compiled via `makefile`.

---

## ✨ Key Features

| Feature | Description |
|---|---|
| 🅿️ Categorized Slots | Dedicated capacity and hourly rates for Bikes, Cars, and Trucks |
| ⚡ Automated Allocation | Scans and assigns the first unoccupied slot matching the vehicle category |
| 🎫 Entry Ticket Generation | Issues sequential Ticket IDs (`1001+`) with exact `ctime()` entry timestamps |
| ⏳ FIFO Waiting Queue | Enqueues overflow vehicles dynamically and reports live queue position |
| 🔄 Auto-Assignment on Exit | Dequeues the first matching waiting vehicle and parks it with a fresh timestamp |
| 💵 Real-Time Billing | Computes `difftime()` seconds, rounds up to full hours (min 1 hr), and prints receipts |
| 📊 Live Status Dashboard | Displays all 10 slots alongside the full waiting queue |
| 🧩 Modular Codebase | Cleanly split across 5 `.c` modules and `main.h` |

---

## 🏗️ System Architecture

The application follows a modular architecture where main.c drives the interactive CLI menu and delegates operations to dedicated source modules sharing definitions through main.h.

### 🖼️ System Block Diagram

<p align="center">
  <img src="Images/Parking_Lot_Management_System.png"
       alt="Parking Lot Management System"
       width="100%">
</p>

<p align="center">
  <em>Parking Lot Management System</em>
</p>
### 🔷 Functional Architecture

```mermaid
flowchart TB
    subgraph INPUT["USER INTERFACE"]
        MENU["CLI Menu Loop (main.c)"]
    end

    subgraph MODULES["APPLICATION MODULES"]
        INIT["Initializations.c (InitLot, InitQueue)"]
        PARK["park_vehicle.c (parkVehicle, enqueue)"]
        EXIT["exit_vehicle.c (exitVehicle, dequeueByCategory)"]
        DISP["Display_slot_Details.c (DisplayStatus)"]
    end

    subgraph DATA["IN-MEMORY DATA STRUCTURES"]
        SLOTS["ParkingSlot[10] Fixed Array"]
        QUEUE["FIFO Queue (front, rear, count)"]
        HEAP["Dynamic Vehicle Nodes (malloc / free)"]
    end

    subgraph STDLIB["C STANDARD LIBRARY"]
        TIME["time.h (time, difftime, ctime)"]
        MEM["stdlib.h (malloc, free)"]
    end

    MENU --> INIT
    MENU --> PARK
    MENU --> EXIT
    MENU --> DISP

    INIT --> SLOTS
    INIT --> QUEUE
    PARK --> SLOTS
    PARK --> QUEUE
    EXIT --> SLOTS
    EXIT --> QUEUE
    DISP --> SLOTS
    DISP --> QUEUE

    SLOTS -.->|"parked_vehicle"| HEAP
    QUEUE -.->|"linked nodes"| HEAP
    PARK --> TIME
    EXIT --> TIME
    PARK --> MEM
    EXIT --> MEM
```

### 🧩 Functional Modules

| Module | File | Responsibility |
|---|---|---|
| Main Controller | `main.c` | Initializes structures and runs the CLI menu loop |
| Shared Header | `main.h` | Defines `VehicleType`, `Vehicle`, `ParkingSlot`, `Queue`, and prototypes |
| Initialization | `Initializations.c` | Sets up 10 categorized slots (`InitLot`) and empty queue (`InitQueue`) |
| Entry & Enqueue | `park_vehicle.c` | Allocates `Vehicle` nodes, assigns open slots, or enqueues when full |
| Exit & Billing | `exit_vehicle.c` | Computes `difftime()` fee, prints receipt, frees memory, and auto-assigns |
| Live Status | `Display_slot_Details.c` | Prints the 10-slot occupancy table and waiting queue list |

---

## 🔄 Project Workflow

```mermaid
flowchart TD
    A(["Program Start"]) --> B["InitLot(slots) & InitQueue(&waiting_queue)"]
    B --> C["Display Menu (1: Park, 2: Exit, 3: Status, 4: Quit)"]
    C --> D{"Menu Choice"}
    D -->|"1"| E["parkVehicle()"]
    D -->|"2"| F["exitVehicle()"]
    D -->|"3"| G["DisplayStatus()"]
    D -->|"4"| H(["Exit Program"])
    D -->|"Other"| I["Print Invalid Choice"]
    E --> C
    F --> C
    G --> C
    I --> C
```

---

## 🚗 Vehicle Entry & Slot Allocation

1. Prompt for the vehicle's `plate_number` (bounded with `scanf("%19s", plate_num)`) and `category` (`1` = Bike, `2` = Car, `3` = Truck).
2. Validate the category (`1`–`3`) and dynamically allocate a `Vehicle` node using `malloc(sizeof(Vehicle))`.
3. Scan `slots[0..9]` for the first slot where `slots[i].category == v->type && slots[i].is_occupied == 0`.
4. **If a slot is open:** Mark `is_occupied = 1`, link `parked_vehicle = v`, record `entry_time = time(NULL)`, assign `ticket_id = (*next_ticket_id)++`, and print the entry ticket.
5. **If the category is full:** Set `ticket_id = 0` and `entry_time = 0`, append to the FIFO queue via `enqueue(q, v)`, and display the queue position.

---

## ⏳ FIFO Waiting Queue & Category Dequeue

Because one shared `Queue` stores waiting Bikes, Cars, and Trucks in arrival order, `dequeueByCategory(Queue *q, VehicleType category)` traverses from `q->front` using `cur` and `prev` pointers to unlink the **first** node matching the newly vacated slot's category:

```mermaid
flowchart TD
    A(["dequeueByCategory(q, category)"]) --> B["cur = q->front, prev = NULL"]
    B --> C{"cur != NULL && cur->type != category?"}
    C -->|"Yes"| D["prev = cur; cur = cur->next"]
    D --> C
    C -->|"No"| E{"cur == NULL?"}
    E -->|"Yes"| F(["Return NULL (No Match)"])
    E -->|"No"| G{"prev == NULL?"}
    G -->|"Yes (Front)"| H["q->front = cur->next"]
    G -->|"No (Middle/Rear)"| I["prev->next = cur->next"]
    H --> J{"cur == q->rear?"}
    I --> J
    J -->|"Yes"| K["q->rear = prev"]
    J -->|"No"| L["cur->next = NULL; q->count--"]
    K --> L
    L --> M(["Return cur"])
```

---

## 💳 Real-Time Billing & Auto-Assignment

1. Prompt for the active `ticket_id` and scan occupied slots for a match.
2. If not found, print `"Inactive Ticket ID"` and return safely.
3. Capture `exit_time = time(NULL)` and calculate elapsed seconds with `difftime(exit_time, v->entry_time)`.
4. Apply ceiling-hour rounding with a 1-hour minimum:
   ```c
   long hours = (seconds <= 0) ? 1 : (seconds + 3599) / 3600;
   ```
5. Multiply `hours` by the category's hourly rate (`$2`, `$5`, or `$10`) and print the itemized exit receipt.
6. Call `free(v)` and reset the slot (`parked_vehicle = NULL`, `is_occupied = 0`).
7. Call `dequeueByCategory(q, slots[found].category)`. If a waiting vehicle is returned, assign it to `slots[found]` with a fresh `time(NULL)` timestamp and a new `ticket_id`.

---

## 💻 Software Requirements

| Software / Tool | Purpose |
|---|---|
| GCC (`gcc`) | C99 / C11 compilation and linking |
| GNU Make (`make`) | Automated modular build via `makefile` |
| Standard C Library | `stdio.h`, `stdlib.h`, `string.h`, `time.h` |
| Linux / POSIX Terminal | Execution environment |

---

## 📂 Repository Structure

```text
parking_lot_management/
├── main.h                     # Shared enums, structs, constants, and function prototypes
├── main.c                     # CLI menu loop and program entry point
├── Initializations.c          # Lot and FIFO queue initialization (InitLot, InitQueue)
├── park_vehicle.c             # Vehicle entry, slot allocation, and queue enqueueing
├── exit_vehicle.c             # Ticket lookup, duration billing, free(), and auto-assignment
├── Display_slot_Details.c     # Live slot occupancy table and waiting queue display
├── makefile                   # Build rules for compiling object files into parking_mgmt
└── parking_mgmt               # Compiled executable binary
```

---

## 🧪 Testing and Validation

| Test ID | Scenario | Expected Behaviour |
|---|---|---|
| TC01 | Park Bike, Car, Truck | Assigned to Slot `1` (`1001`), Slot `5` (`1002`), Slot `9` (`1003`) |
| TC02 | Invalid Category (`9`) | Prints `"No selected category available"` without allocating |
| TC03 | Category Overflow | 3rd Truck queues at position `1` while Bike/Car slots remain open |
| TC04 | Middle-of-Queue Dequeue | Exiting a Car auto-assigns a queued Car without disturbing a waiting Truck |
| TC05 | Immediate Exit Billing | Stay under 1 hour bills the 1-hour minimum (`$2` Bike / `$5` Car / `$10` Truck) |
| TC06 | Invalid Ticket Exit | Prints `"Inactive Ticket ID"` and returns to menu |
| TC07 | Live Status Display | Shows all 10 slots (`OCCUPIED` / `VACANT`) and current waiting queue |

---

## 🛠️ Build & Execution Instructions (Makefile)

This repository uses a `makefile` to compile each `.c` module into an object file (`.o`) and link them into the final `parking_mgmt` executable.

### How the `makefile` Works
- **Incremental Compilation:** Each `.c` file (`main.c`, `Initializations.c`, `park_vehicle.c`, `exit_vehicle.c`, `Display_slot_Details.c`) is compiled separately with `gcc -c` into its corresponding `.o` object file.
- **Linking:** All five `.o` files are linked together into the final `parking_mgmt` binary. If you edit only one `.c` file later, running `make` recompiles only that modified file and re-links `parking_mgmt`.

### Step-by-Step Execution

1. **Navigate to the project directory:**
   ```bash
   cd parking_lot_management
   ```

2. **Build the executable using `make`:**
   ```bash
   make
   ```
   *(Make automatically reads `makefile` and runs the `parking_mgmt` target, generating the `.o` files and the `parking_mgmt` binary.)*

3. **Run the application:**
   ```bash
   ./parking_mgmt
   ```

4. **Rebuild after editing any `.c` file:**
   ```bash
   make
   ./parking_mgmt
   ```
   *(If you modify `main.h`, remove old `.o` files first with `rm -f *.o parking_mgmt` and run `make` again so every module picks up the header changes.)*

---

## 🧩 Challenges and Solutions

| Area | Challenge | Solution Implemented |
|---|---|---|
| Shared Queue Dequeue | Removing a category-matched vehicle from the middle or tail of a single FIFO queue | Tracked both `cur` and `prev` pointers, separating `if (cur == q->rear)` from `if (prev == NULL)` |
| Ceiling Hour Math | Rounding partial seconds up to full hours without linking `<math.h>` | Used integer arithmetic `(seconds + 3599) / 3600` with a `1`-hour minimum check |
| `ctime()` Static Buffer | Printing entry and exit timestamps in one `printf()` overwrote both with the same string | Separated Entry Time and Exit Time into two distinct `printf()` statements |
| Out-of-Bounds Lookup | Accessing `slots[found]` before checking `found == -1` risked invalid memory reads | Validated `if (found == -1)` immediately after the search loop before dereferencing |

---

## 🚀 Future Enhancements

- Persist active parking records and billing history to a local CSV or binary file across restarts.
- Add duplicate `plate_number` validation across occupied slots and the waiting queue.
- Guard `scanf("%d", &choice)` against non-numeric input to prevent infinite menu loops.
- Add a `cleanup()` routine on exit and a `clean:` target in `makefile` for automated `valgrind` verification.

---

## 🏢 Applications

- Small-to-medium commercial parking garages and valet lots.
- Campus, hospital, and residential complex vehicle management.
- Systems programming reference for modular C, dynamic memory management, and linked-list queues.

---

## 👨‍💻 Author
**Name:** Narendra Machavarapu  
**E-Mail:** narendramachavarapu274@gmail.com

**Parking Lot Management System – Modular C11 Implementation**  
**Language:** C (C99 / C11) · **Compiler:** GCC · **Build System:** GNU Make (`makefile`)
