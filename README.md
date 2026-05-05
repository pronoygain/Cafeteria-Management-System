# Cafeteria Management System
**OOP Lab Project | C++17**

## Overview
A console-based cafeteria management application demonstrating core OOP principles:
Encapsulation, Inheritance, Polymorphism, Abstraction, File I/O, STL, Templates, and Exception Handling.

## Files
| File | Purpose |
|------|---------|
| `main.cpp` | Entry point — login loop |
| `cafeteria.h` | All classes (Person, Admin, Staff, MenuItem, Order, Cafeteria, FileManager, AuthManager) |
| `menu.txt` | Pipe-delimited menu data (auto-created) |
| `orders.txt` | Pipe-delimited order data (auto-created) |
| `users.bin` | Binary user credentials (auto-seeded on first run) |

## Build & Run

### Linux / macOS
```bash
g++ -std=c++17 -o cafeteria main.cpp
./cafeteria
```

### Using Makefile
```bash
make        # build
make run    # build & run
make clean  # remove binary and users.bin
```

### Windows (MSVC)
```
cl /std:c++17 /EHsc main.cpp /Fe:cafeteria.exe
cafeteria.exe
```

## Default Credentials
| Role  | Username | Password  |
|-------|----------|-----------|
| Admin | admin    | admin123  |
| Staff | staff1   | staff123  |
| Staff | staff2   | staff456  |

> `users.bin` is auto-seeded on first run if the file is empty or missing.

## Admin Features
- View menu (sorted by price)
- Add / Remove menu items
- View all orders
- Track & update order status (Pending → Ready → Completed)
- Daily revenue report

## Staff Features
- View menu
- Place orders (stock-validated)
- View own orders

## OOP Concepts Used
- **Encapsulation** — private data, public getters/setters
- **Inheritance** — Admin & Staff inherit from abstract Person
- **Polymorphism** — virtual `showMenu()` / `getRole()`; operator overloading on MenuItem
- **Abstraction** — Cafeteria hides all file I/O via FileManager
- **Templates** — `findById<T>()` generic search
- **STL** — `vector`, `map`, `sort`, `find_if`
- **Exception Handling** — `runtime_error` for login failures and file errors
- **File Handling** — Binary (`users.bin`) and pipe-delimited text (`menu.txt`, `orders.txt`)
