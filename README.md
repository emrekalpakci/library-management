# Library Management System (C++)

A console-based library management application. It demonstrates object-oriented
programming (OOP), STL containers, and text-file based persistent storage.

## Features

- Add, remove, list, and keyword-search books (by title / author)
- Add and list members
- Borrow and return books (with availability checks)
- Data is automatically saved to text files on exit and restored on startup

## Architecture

The project separates responsibilities into distinct classes:

| File | Responsibility |
|------|----------------|
| `Book` | Data and serialization of a single book |
| `Member` | Member information and the list of borrowed books |
| `Library` | All business logic (add/remove/search/borrow/return) and file operations |
| `main` | Menu-based user interface and input validation |

## Concepts used

- Classes, encapsulation, header/implementation separation
- `std::vector`, `std::string`, STL algorithms (`std::find`, `std::remove_if`, `std::transform`)
- File I/O (`std::ifstream` / `std::ofstream`) with simple serialization
- Safe user input reading (retry on invalid input)
- C++17 standard

## Build

With CMake:

```bash
mkdir build && cd build
cmake ..
make
./library
```

Or directly with the Makefile:

```bash
make
./library
```

## Usage

Once the program starts, you select an operation from the numbered menu. Data is
stored in the `books.txt` and `members.txt` files inside the `data/` folder;
these files are created automatically on the first save if they do not exist.

## Possible improvements

- Borrow dates for late-return / penalty tracking
- Support for multiple copies (stock count)
- A simple user login / authorization layer
