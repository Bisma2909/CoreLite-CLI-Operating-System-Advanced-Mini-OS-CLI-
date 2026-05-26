# Advanced Mini OS CLI

A lightweight educational Command-Line Operating System simulator developed in C language.  
This project demonstrates core operating system concepts such as process scheduling, memory management, file handling, encryption/decryption, interrupt handling, and command execution through a terminal-based interface.

---

## Features

- File Listing
- File Reading
- File Encryption & Decryption
- Process Management Simulation
- Memory Management Simulation
- Round Robin Scheduling
- Interrupt Handling using Signals
- Date & Time Utility
- Simple Calculator
- Command-Based Interface

---

## Technologies Used

- C Programming Language
- GCC Compiler
- Linux/Unix System Calls
- Signal Handling
- File Handling

---

## Available Commands

| Command | Description |
|--------|-------------|
| list | Lists files in current directory |
| read | Reads file contents |
| encrypt | Encrypts a file |
| decrypt | Decrypts a file |
| process | Simulates process scheduling |
| memory | Simulates memory allocation |
| datetime | Shows current date and time |
| calculator | Performs arithmetic operations |
| exit | Exits the CLI |

---

## Operating System Concepts Implemented

### Static Memory Allocation
Simulates memory handling using predefined memory blocks.

### Round Robin Scheduling
Implements simple CPU scheduling using time slicing.

### Context Switching
Processes commands sequentially to mimic task switching.

### Interrupt Handling
Handles user interrupts using SIGINT signals.

### Synchronization
Single-threaded execution avoids resource conflicts.

### Message Queue
Commands are processed sequentially like messages in a queue.

---

## Hardware Requirements

- Minimum 1 GHz Processor
- 256 MB RAM
- 10 MB Storage

---

## Software Requirements

- Linux/Unix or Windows
- GCC Compiler

---

## How to Run

### Step 1: Clone Repository

```bash
git clone https://github.com/YOUR_USERNAME/Advanced-Mini-OS-CLI.git
