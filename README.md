# Hotel Reservation Management System (C-Based)

[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Project Type](https://img.shields.io/badge/Course-Capstone_Project-orange.svg)](#)
[![University](https://img.shields.io/badge/Institution-Daffodil_International_University-green.svg)](https://daffodilvarsity.edu.bd/)

A robust, terminal-based **Hotel Reservation Management System** built in C for storing, managing, and booking hotel rooms. This project was developed as a Capstone project for Daffodil International University (DIU). It employs structured programming concepts, custom data structures (structures), dynamic file I/O operations for data persistence, and a dual-panel dashboard interface for Admins and Guests.

---

## 📖 Table of Contents
1. [Key Features](#-key-features)
2. [Pricing & Billing Logic](#-pricing--billing-logic)
3. [System Architecture](#-system-architecture)
4. [File Handling Details](#-file-handling-details)
5. [Getting Started & Installation](#-getting-started--installation)
6. [Usage Guide](#-usage-guide)
7. [Future Roadmap](#-future-roadmap)
8. [License](#-license)

---

## ✨ Key Features

The application is structured into two main roles: **Admin Panel** and **Guest Panel**.

### 🔐 1. Admin Panel
Secured by password authorization (`admin123`), the Admin Panel allows management of the hotel's inventory:
* **Add Room:** Create new rooms with a unique room number, type (e.g., Deluxe, Suite, Single), and price per night.
* **Update Room:** Modify room pricing information on the fly.
* **Delete Room:** Permanently remove a room from the inventory.
* **View Rooms:** List all configured rooms along with their current availability status (Available/Booked).
* **View Bookings:** Display details of all reservation transactions stored in the system.
* **Revenue Report:** Review total transaction counts and the gross revenue generated.

### 🛎️ 2. Guest Panel
An intuitive portal for customers to view and book accommodations:
* **Search Available Rooms:** Instantly filter and display rooms that are currently vacant.
* **Book a Room:** Guide the user through booking a vacant room by acquiring guest details (Name, Phone, Stays in Days) and generating a custom printed invoice with a dynamic Booking ID.
* **Cancel Booking:** Cancel a reservation using the Booking ID, automatically making the room available again.
* **Check Booking Status:** Look up live booking information using a specific Booking ID.

---

## 💸 Pricing & Billing Logic

The billing subsystem calculates pricing dynamically based on room rates, local taxes, and booking durations:
* **Tax Rate:** A flat $15\%$ service tax is applied to all invoices.
* **Duration Discount:** To incentivize longer stays, bookings of **5 days or more** receive a $5\%$ discount on the subtotal.
* **Billing Formula:**
  $$\text{Subtotal} = \text{Price Per Night} \times \text{Days}$$
  $$\text{Total Bill (before discount)} = \text{Subtotal} + (\text{Subtotal} \times 0.15)$$
  $$\text{Final Bill} = \text{Total Bill} \times 0.95 \quad (\text{if Days} \ge 5)$$

---

## 🏗️ System Architecture

The project is modularized into structs and self-contained utility functions:

### Data Structures

```c
typedef struct {
    int roomNo;
    char type[20];
    float price;
    int available; // 1 = available, 0 = booked
} Room;

typedef struct {
    int bookingID;
    char name[50];
    char phone[20];
    int roomNo;
    int days;
    float total;
} Booking;
```

### Key Functions
| Function | Description |
| :--- | :--- |
| `adminLogin()` | Validates admin credentials. |
| `addRoom()`, `updateRoom()`, `deleteRoom()` | Manages room additions, pricing adjustments, and removals. |
| `viewRooms()`, `viewBookings()` | Reads and formats database content for display. |
| `revenueReport()` | Sums all booking totals to output financial stats. |
| `makeBooking()` | Reserves rooms, registers guest details, calculates bill, and issues invoice. |
| `cancelBooking()` | Resets room status and removes reservation data. |
| `calculateBill()` | Calculates subtotal, applies tax, and applies multi-day discount. |

---

## 💾 File Handling Details

To persist data between application runs, the project stores state inside simple text-based databases:
* **`rooms.txt`**: Stores room records using comma-separated format:
  `[Room No],[Type],[Price per Night],[Availability Status]`
* **`bookings.txt`**: Stores booking records:
  `[Booking ID],[Guest Name],[Phone Number],[Room No],[Days Booked],[Total Bill]`
* **`temp.txt`**: A temporary swap file used during delete, update, and booking cancellations to write back fresh records safely.

---

## 🚀 Getting Started & Installation

### Prerequisites
You need a C compiler installed on your system.
* **Windows:** GCC (via MinGW), Code::Blocks, or MSVC.
* **macOS:** Xcode Command Line Tools (`clang`).
* **Linux:** GCC compiler package.

### Build and Run Instructions

1. **Clone the repository:**
   ```bash
   git clone https://github.com/NafisUlAmanSaadman/Hotel-management-C-capstone-for-DIU.git
   cd Hotel-management-C-capstone-for-DIU
   ```

2. **Compile the source code:**
   Using GCC:
   ```bash
   gcc Capstone.c -o hotel_management
   ```

3. **Execute the binary:**
   * **Windows:**
     ```bash
     hotel_management.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./hotel_management
     ```

---

## 🛠️ Usage Guide

1. On starting the application, choose between **Admin Panel (1)**, **Guest Panel (2)**, or **Exit (3)**.
2. Enter password `admin123` to enter the Admin Panel.
3. Add a few rooms to initialize the room database (`rooms.txt`).
4. Switch to the Guest Panel to browse available rooms, book a room, or check reservation details.

---

## 📈 Future Roadmap
* **Validation checks (Implemented):** Added robust input safety wrappers, buffer overflow protections, and numeric validation to prevent infinite console loops.
* **Check-Out Flow (Implemented):** Guests can now check out, which archives their stay details to `history.txt` and marks the room as available.
* **Database Integration:** Port file-based system to SQLite or MySQL for scalability.
* **GUI Frontend:** Design a graphical desktop layout using GTK, Qt, or Raylib.
* **Authentication Enhancements:** Support multiple admin accounts and password hashing.

---

## 👥 Development Team & Contributors

This project was developed as a collaborative Capstone project by:
* **Nafis Ul Aman Saadman** ([@NafisUlAmanSaadman](https://github.com/NafisUlAmanSaadman))
* **Mahodi Anjum** ([@mahodianjum](https://github.com/mahodianjum))
* **Sanjida Shemonti** ([@sanjidashemonti](https://github.com/sanjidashemonti))

Developed for the **Capstone Course** at **Daffodil International University (DIU)**.

