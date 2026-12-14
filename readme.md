# Parking Lot Management System

[https://img.shields.io/badge/Language-C11-blue.svg]
[https://img.shields.io/badge/Compiler-GCC-green.svg]
[https://img.shields.io/badge/Memory-Dynamic%20(malloc%2Ffree]-orange.svg)
[https://img.shields.io/badge/License-MIT-lightgrey.svg]

A lightweight, real-time CLI application written in C (C99/C11) that automates categorized parking slot allocation, FIFO waiting queue management, duration-based billing, and itemized ticket/receipt generation.

### Key Features
- **Categorized Slot Management:** Fixed 10-slot lot partitioned by vehicle type—4 Bike slots (`$2.00/hr`), 4 Car slots (`$5.00/hr`), and 2 Truck slots (`$10.00/hr`).
- **Automated Slot Allocation:** Scans and assigns the first open slot matching the incoming vehicle's category, issuing sequential ticket IDs starting at `1001`.
- **FIFO Waiting Queue:** Dynamically enqueues vehicles in a linked list when their category reaches full capacity and tracks their queue position.
- **Category-Matched Auto-Assignment:** On vehicle exit, dequeues the earliest waiting vehicle matching the newly vacated slot's category and parks it with a fresh timestamp and ticket ID.
- **Real-Time Duration Billing:** Computes elapsed seconds via `difftime()`, applies ceiling rounding to the next full hour (minimum 1 hour), and prints an itemized exit receipt.
- **Live Status Reporting:** Displays real-time occupancy across all 10 slots alongside the current waiting queue.

### Real-World Use Cases
- Small-to-medium commercial garages, campus lots, and gated residential complexes needing deterministic category enforcement and automated waitlists.
- Educational reference for combining fixed-size struct arrays with dynamic linked-list queues and POSIX/C `<time.h>` billing in systems programming.

---

## System Architecture

```mermaid
flowchart TB
    CLI["CLI Menu Loop (main.c)"] --> Park["parkVehicle()"]
    CLI --> Exit["exitVehicle()"]
    CLI --> Status["DisplayStatus()"]
    CLI --> Clean["cleanup()"]

    subgraph CoreData["In-Memory Data Structures"]
        Slots["ParkingSlot[10] Fixed Array"]
        Queue["FIFO Queue (front, rear, count)"]
        Heap["Vehicle Nodes (malloc / free)"]
    end

    subgraph StdLib["C Standard Library"]
        Time["<time.h> (time, difftime, ctime)"]
        IO["<stdio.h> / <stdlib.h> / <string.h>"]
    end

    Park --> Slots
    Park --> Queue
    Exit --> Slots
    Exit --> Queue
    Status --> Slots
    Status --> Queue
    Clean --> Heap
    Slots -.->|"parked_vehicle pointer"| Heap
    Queue -.->|"linked list nodes"| Heap
    Park --> Time
    Exit --> Time
```

---

## End-to-End Flowcharts

### Vehicle Entry & Exit Workflow

```mermaid
flowchart TD
    Start(["User Selects Action"]) --> Choice{"Menu Choice"}

    Choice -->|"1: Park Vehicle"| ReadIn["Read Plate & Category (1-3)"]
    ReadIn --> ValidCat{"Valid Category?"}
    ValidCat -->|"No"| ErrCat["Print Invalid Category & Return"]
    ValidCat -->|"Yes"| Alloc["malloc(sizeof(Vehicle))"]
    Alloc --> Scan["Scan ParkingSlot[0..9] for Open Match"]
    Scan --> SlotFound{"Open Slot Found?"}
    SlotFound -->|"Yes"| ParkNode["Assign Slot, Set time(NULL), Ticket >= 1001"]
    ParkNode --> PrintTicket["Print Entry Ticket"]
    SlotFound -->|"No"| Enq["enqueue() to FIFO Waiting Queue"]
    Enq --> PrintPos["Print Queue Position"]

    Choice -->|"2: Exit Vehicle"| ReadTkt["Read Ticket ID"]
    ReadTkt --> FindTkt{"Active Ticket Found?"}
    FindTkt -->|"No"| ErrTkt["Print Inactive Ticket ID & Return"]
    FindTkt -->|"Yes"| Bill["difftime() -> Ceiling Hours (min 1 hr) * Rate"]
    Bill --> Receipt["Print Exit Receipt & free(Vehicle)"]
    Receipt --> Vacate["Mark Slot Vacant (NULL)"]
    Vacate --> Deq["dequeueByCategory() for Vacated Category"]
    Deq --> WaitFound{"Waiting Match Found?"}
    WaitFound -->|"Yes"| AutoPark["Park in Vacated Slot + Fresh Timestamp/Ticket"]
    WaitFound -->|"No"| Done(["Return to Menu"])
```

---

## Project Structure

```text
parking-lot-management/
├── main.c          # Complete C11 source (structs, queue, billing, CLI menu)
├── parking_mgmt    # Compiled executable binary (generated via gcc)
└── README.md       # Project documentation and usage guide
```

---

## Getting Started

### Prerequisites
- **Compiler:** GCC (or Clang) supporting C99/C11
- **Standard Libraries:** `stdio.h`, `stdlib.h`, `string.h`, `time.h` (no external dependencies or `.env` configuration required)
- **Optional:** `valgrind` for heap leak verification

### Build & Run Locally

```bash
# Compile with warnings enabled
gcc -Wall -Wextra -std=c11 -o parking_mgmt main.c

# Run the application
./parking_mgmt
```

### Configuration (Compile-Time Constants)
All lot capacities and billing rates are defined directly in `main.c`:

| Parameter | Configuration | Value / Rate |
| :--- | :--- | :--- |
| Total Capacity | `MAX_SLOTS` | `10` (4 Bike, 4 Car, 2 Truck) |
| Bike Rate | `BIKE = 1` (Slots 1–4) | `$2.00 / hour` |
| Car Rate | `CAR = 2` (Slots 5–8) | `$5.00 / hour` |
| Truck Rate | `TRUCK = 3` (Slots 9–10) | `$10.00 / hour` |
| Ticket Seed | `next_ticket_id` | Starts at `1001` |
| Billing Policy | Duration Rounding | Ceiling to next full hour (min `1 hr`) |

---

## Usage Example

```text
1.Park Vehicle, 2.Exit Vehicle, 3.View Live Status, 4.Exit Program
Enter your choice: 1
enter plate number of vehicle
TS09AB1234
enter category(1,2,3) 1.BIKE, 2.CAR, 3.TRUCK:
2
Ticket ID: 1001
Slot ID: 5
Plate Number: TS09AB1234
Vehicle Type: CAR
Entry Time: Mon Dec 14 23:50:12 2026
```

---

## Testing & Verification

1. **Category Isolation & Overflow:** Fill all 2 Truck slots (Slots 9–10), then park a 3rd Truck to verify it enters the waiting queue at position `1` while Bike/Car slots remain available.
2. **Middle-of-Queue Dequeue:** Queue a Truck first, then fill Cars and queue a Car behind the Truck. Exit one Car and verify the queued Car is auto-assigned without disturbing the waiting Truck.
3. **Minimum Billing:** Park and exit a vehicle immediately (under 1 minute) to verify the 1-hour minimum charge applies.
4. **Memory Leak Check:**
   ```bash
   valgrind --leak-check=full ./parking_mgmt
   ```

---

## Reliability & Safety Notes
- **Buffer Overflow Protection:** Plate input is bounded with `scanf("%19s", plate_num)` for the 20-byte `plate_number` buffer.
- **Input Validation:** Guard menu reads (`scanf("%d", &choice) != 1`) and flush invalid characters from `stdin` to prevent infinite loops on non-numeric input.
- **Heap Safety:** Every `malloc()` call checks for `NULL`, and `cleanup()` frees any remaining parked or queued nodes on exit.

---

## Roadmap
- [ ] Prevent duplicate `plate_number` entries across active slots and the waiting queue
- [ ] Persist active slots and receipts to a local CSV/binary log file across restarts
- [ ] Split `main.c` into modular header/source files (`lot.h`, `queue.h`, `billing.h`)

---

## License

This project is licensed under the **MIT License**.
