# 🅿️ Parking Lot Management System
### Automated Categorized Slot Allocation, FIFO Queueing, Real-Time Billing & File Persistence in C

<p align="center">
  <strong>A modular C application that automates vehicle entry, categorized slot allocation, FIFO waiting queue management, real-time duration-based billing, itemized receipt generation, and persistent file storage.</strong>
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
  <img src="https://img.shields.io/badge/Persistence-File_I%2FO_(parking__data.txt)-F59E0B?style=flat-square" />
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
- [💾 Persistent File Storage (`save_to_files.c`)](#-persistent-file-storage-save_to_filesc)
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

The **Parking Lot Management System** is a modular C programming application designed to automate day-to-day parking lot operations through a structured command-line interface with persistent state recovery.

The system manages a fixed 10-slot parking lot partitioned into three vehicle categories (**Bike**, **Car**, and **Truck**) using an array of `ParkingSlot` structs, paired with a dynamic **FIFO linked-list `Queue`** for vehicles arriving when their category is at full capacity.

Upon entry, each parked vehicle is dynamically allocated on the heap, assigned a unique sequential `ticket_id` (starting at `1001`), and stamped with `time(NULL)`. On exit, the system computes elapsed seconds using `difftime()`, applies ceiling-hour rounding (with a 1-hour minimum), prints an itemized receipt, frees the exiting node, and automatically promotes the earliest waiting vehicle of the matching category into the vacated slot. Every entry, exit, and queue update is persisted to `parking_data.txt` so active slots, waiting vehicles, and ticket sequences restore automatically on restart.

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
| Ticket ID Sequence | Starts at `1001` (persisted across restarts) |
| Billing Policy | Ceiling rounded to next full hour (Minimum `1 hr`) |
| Persistence Store | `parking_data.txt` (`saveData` / `load_Data`) |

---

## 🎯 Objectives

- Implement categorized parking slot management using a fixed array of `ParkingSlot` structures.
- Automate first-available slot scanning based on incoming `VehicleType` (`BIKE`, `CAR`, `TRUCK`).
- Manage overflow vehicles fairly using a dynamic FIFO linked-list `Queue`.
- Generate unique entry tickets (`1001+`) with real-time `time_t` timestamps.
- Calculate duration-based parking fees using `difftime()` with ceiling-hour rounding.
- Automatically dequeue and park the first category-matched waiting vehicle when a slot opens.
- Persist and restore active parked slots, waiting queue entries, and `next_ticket_id` via `parking_data.txt`.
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
| 💾 Persistent File Storage | Saves and reloads parked vehicles, waiting queue, and ticket counter via `parking_data.txt` |
| 📊 Live Status Dashboard | Displays all 10 slots alongside the full waiting queue |
| 🧩 Modular Codebase | Cleanly split across 6 `.c` modules and `main.h` |

---

## 🏗️ System Architecture

The application follows a modular architecture where `main.c` drives the interactive CLI menu and delegates operations to dedicated source modules sharing definitions through `main.h`.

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
        FILEOPS["save_to_files.c (saveData, load_Data)"]
    end

    subgraph DATA["IN-MEMORY & DISK STORAGE"]
        SLOTS["ParkingSlot[10] Fixed Array"]
        QUEUE["FIFO Queue (front, rear, count)"]
        HEAP["Dynamic Vehicle Nodes (malloc / free)"]
        DISK["parking_data.txt (Persistent Store)"]
    end

    subgraph STDLIB["C STANDARD LIBRARY"]
        TIME["time.h (time, difftime, ctime)"]
        MEM["stdlib.h (malloc, free)"]
        IO["stdio.h (fopen, fprintf, fscanf)"]
    end

    MENU --> INIT
    MENU --> PARK
    MENU --> EXIT
    MENU --> DISP
    MENU --> FILEOPS

    INIT --> SLOTS
    INIT --> QUEUE
    PARK --> SLOTS
    PARK --> QUEUE
    PARK --> FILEOPS
    EXIT --> SLOTS
    EXIT --> QUEUE
    EXIT --> FILEOPS
    DISP --> SLOTS
    DISP --> QUEUE
    FILEOPS <--> DISK
    FILEOPS --> SLOTS
    FILEOPS --> QUEUE

    SLOTS -.->|"parked_vehicle"| HEAP
    QUEUE -.->|"linked nodes"| HEAP
    PARK --> TIME
    EXIT --> TIME
    PARK --> MEM
    EXIT --> MEM
    FILEOPS --> IO
```

### 🧩 Functional Modules

| Module | File | Responsibility |
|---|---|---|
| Main Controller | `main.c` | Initializes structures, loads saved state, and runs the CLI menu loop |
| Shared Header | `main.h` | Defines `VehicleType`, `Vehicle`, `ParkingSlot`, `Queue`, and prototypes |
| Initialization | `Initializations.c` | Sets up 10 categorized slots (`InitLot`) and empty queue (`InitQueue`) |
| Entry & Enqueue | `park_vehicle.c` | Allocates `Vehicle` nodes, assigns open slots or enqueues, and triggers `saveData` |
| Exit & Billing | `exit_vehicle.c` | Computes `difftime()` fee, prints receipt, frees memory, auto-assigns, and triggers `saveData` |
| Live Status | `Display_slot_Details.c` | Prints the 10-slot occupancy table and waiting queue list |
| File Persistence | `save_to_files.c` | Serializes and restores `next_ticket_id`, parked slots, and waiting queue via `parking_data.txt` |

---

## 🔄 Project Workflow

```mermaid
flowchart TD
    A(["Program Start"]) --> B["InitLot(slots) & InitQueue(&waiting_queue)"]
    B --> B2["load_Data(slots, &waiting_queue, &next_ticket_id)"]
    B2 --> C["Display Menu (1: Park, 2: Exit, 3: Status, 4: Quit)"]
    C --> D{"Menu Choice"}
    D -->|"1"| E["parkVehicle() -> saveData()"]
    D -->|"2"| F["exitVehicle() -> saveData()"]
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
6. Call `saveData(slots, q, *next_ticket_id)` to persist the updated lot and queue to `parking_data.txt`.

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
8. Call `saveData(slots, q, *next_ticket_id)` to remove the exited vehicle and update `parking_data.txt`.

---

## 💾 Persistent File Storage (`save_to_files.c`)

All runtime state is stored in a single human-readable text file (`parking_data.txt`) without serializing raw memory addresses:

- **Header Line:** `next_ticket_id` and `parked_count`
- **Parked Vehicles (`parked_count` lines):** `slot_id plate_number type entry_time ticket_id`
- **Queue Count Line:** `q->count`
- **Waiting Queue (`q->count` lines):** `plate_number type` (in FIFO order from `front` to `rear`)

On startup, `load_Data()` reads `parking_data.txt`, allocates fresh `Vehicle` nodes on the heap, re-attaches parked vehicles to their exact `slot_id - 1` array index, and calls `enqueue()` to rebuild the waiting queue in arrival order.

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
├── save_to_files.c            # File persistence (saveData, load_Data)
├── parking_data.txt           # Persistent runtime data store (auto-generated)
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
| TC08 | Restart Persistence | Exiting (`4`) and restarting reloads parked slots, waiting queue, and `next_ticket_id` from `parking_data.txt` |

---

## 🛠️ Build & Execution Instructions (Makefile)

This repository uses a `makefile` to compile each `.c` module into an object file (`.o`) and link them into the final `parking_mgmt` executable.

### How the `makefile` Works
- **Incremental Compilation:** Each `.c` file (`main.c`, `Initializations.c`, `park_vehicle.c`, `exit_vehicle.c`, `Display_slot_Details.c`, `save_to_files.c`) is compiled separately with `gcc -c` into its corresponding `.o` object file.
- **Linking:** All six `.o` files are linked together into the final `parking_mgmt` binary. If you edit only one `.c` file later, running `make` recompiles only that modified file and re-links `parking_mgmt`.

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
| Pointer Persistence | Raw `parked_vehicle` and `next` pointers become invalid after program restart | Stored only scalar data fields in `parking_data.txt` and rebuilt heap nodes via `malloc()` + `enqueue()` in `load_Data()` |

---

## 🚀 Future Enhancements

- Log completed exit receipts into a separate append-only transaction history file.
- Add duplicate `plate_number` validation across occupied slots and the waiting queue.
- Add a `cleanup()` routine on exit and a `clean:` target in `makefile` for automated `valgrind` verification.

---

## 🏢 Applications

- Small-to-medium commercial parking garages and valet lots.
- Campus, hospital, and residential complex vehicle management.
- Systems programming reference for modular C, dynamic memory management, linked-list queues, and file I/O persistence.

---

## 👨‍💻 Author
**Name:** Narendra Machavarapu  
**E-Mail:** narendramachavarapu274@gmail.com

**Parking Lot Management System – Modular C Implementation**  
**Language:** C · **Compiler:** GCC · **Build System:** GNU Make (`makefile`)
