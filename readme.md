# Guru4 Copy

A simple client-server application written in C with a CSV-based database backend. This project demonstrates socket programming, network communication, and basic database operations.

## Features

- **Client-Server Architecture**: TCP socket-based communication
- **Database Operations**: Add, update, list, and save records
- **CSV Storage**: Persistent data storage in CSV format
- **Network Commands**: Structured command protocol between client and server

## Getting Started

### Prerequisites

- GCC compiler
- Make utility
- Unix-like operating system (Linux, macOS)

### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/guru4_copy.git
cd guru4_copy
```

### 2. Build the Project

Use the provided `Makefile` to build the server and client:

```
make
```

This will compile the `server` and `client` binaries.

### 3. Run the Server

Start the server in the project directory:

```
./server
```

### 4. Run the Client

In a new terminal, run the client:

```
./client
```

## Usage

- The server must be running before starting the client.
- The client will connect to the server and allow you to interact with the service.
- The database is stored in `db.csv`.

## Project Structure

- `server.c` - Server source code
- `client.c` - Client source code
- `database.c`, `database.h` - Database logic
- `db.csv` - Database file
- `Makefile` - Build instructions

## Cleaning Up

To clean up compiled binaries:

```
make clean
```

---

Feel free to open issues or contribute!
