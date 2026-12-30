# PAK AIRLINE — Flight Reservation & Management System (C++)

A console-based **Airline Reservation & Management System** built in C++ utilizing `struct` data modeling, modular procedural functions, and multi-file text persistence (`fstream`) to manage flight schedules, passenger bookings, seat availability, and administrative reporting.

---

## Features

### Authentication & Role-Based Menus
* **Passenger Portal**: Supports new account registration (`pessengerlogin.txt`) and user authentication.
* **Admin Portal**: Protected login (`admin.txt`) with 3-attempt lockout security and credential update support.

### Admin Portal
* **Flight Management**: Add new flights (with duplicate ID validation), view schedules, and remove flights (automatically cascading deletions to associated bookings).
* **Passenger & Booking Management**: Register passengers onto flights, view passenger manifests grouped by flight, update passenger names or travel dates/flights, and cancel bookings.
* **Inventory & Financial Reporting**:
  * **Passenger Report**: Generates per-passenger booking histories and calculates cumulative fare expenditure.
  * **Flight Inventory Report**: Checks real-time seat availability (`Available` vs. `Full`) by Flight ID or city-to-city route on a given date.

### Passenger Portal
* **Book a Flight**: Browse available flights, select a travel date, and reserve a seat (enforces seat capacity limits and prevents duplicate bookings for the same passenger on the same date).
* **Cancel Booking**: Remove an existing reservation by Passenger ID and travel date, freeing up seat capacity.
* **View Flights & Seat Availability**: Inspect all routes, timings, cabin classes (`Economy`, `Business`, `First`), fares, and live seat counts for a chosen date.
* **My Report**: View personal flight history and total spending.

---

## Technical Design & C++ Concepts

* **Structured Data Modeling (`struct`)**:
  * `flight`: Stores `flightid`, `fromcity`, `tocity`, `fare`, `totalseat`, `starttime`, `endtime`, and `classtype`.
  * `booked`: Links `flightid`, `pessengerid`, `date`, and `classtype`.
  * `passenger`: Maps `pessengerid` and `name`.
* **Multi-File Persistence (`<fstream>`)**:
  * `admin.txt`: Stores administrator login credentials.
  * `pessengerlogin.txt`: Stores passenger login credentials.
  * `flight.txt`: Stores flight schedules, fares, and seat capacities.
  * `pessenger.txt`: Stores pipe-delimited (`|`) passenger IDs and names.
  * `booking.txt`: Stores active flight reservations by date.
* **Safe Record Updates & Deletions**: Implements temporary-file rewriting (`temp.txt` / `tempBooking.txt`) with `remove()` and `rename()` for atomic updates and deletions across flat files.

---

## Project Structure

```text
├── main.cpp                # Complete source code (structs, file I/O, admin & passenger workflows)
├── admin.txt               # Admin credentials file (create before first admin login)
├── pessengerlogin.txt      # Auto-generated passenger login credentials
├── flight.txt              # Auto-generated flight schedule records
├── pessenger.txt           # Auto-generated passenger records (ID|Name)
└── booking.txt             # Auto-generated reservation records
```

---

## Getting Started

### Prerequisites
* A C++ compiler (`g++`, `clang++`, or MSVC). *(Note: Uses Windows `system("color ...")` console styling; compiles cleanly on Windows or with standard compilers.)*

### Setup & Execution

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/Saleh561/pak-airline-reservation-system.git](https://github.com/Saleh561/pak-airline-reservation-system.git)
   cd pak-airline-reservation-system
   ```

2. **Create the initial `admin.txt` file** in the project root with a default ID and password separated by a space:
   ```text
   admin 1234
   ```

3. **Compile and run:**
   ```bash
   g++ main.cpp -o pak_airline
   ./pak_airline
   ```
