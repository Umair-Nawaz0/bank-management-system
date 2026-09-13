# International Banking Management System (C++)

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://isocpp.org/)
[![Build](https://img.shields.io/badge/Build-Makefile%20%7C%20CMake-brightgreen.svg)]()
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20POSIX-orange.svg)]()

A robust, feature-rich terminal-based **Banking Management System** developed in modern C++ (C++17). Built around object-oriented software engineering principles, the application simulates core real-world banking operations including automated account creation, secure credential authentication, inter-account fund transfers, audit-trail logging, and persistent data storage using CSV records.

---

## Table of Contents

- [Overview](#overview)
- [Key Features](#key-features)
- [Architecture & OOP Design](#architecture--oop-design)
- [Project Directory Structure](#project-directory-structure)
- [Prerequisites](#prerequisites)
- [Installation & Build Instructions](#installation--build-instructions)
- [Usage & Menu Navigation](#usage--menu-navigation)
- [Data Storage & Persistence](#data-storage--persistence)
- [Security & Validation Policies](#security--validation-policies)
- [License](#license)
- [Author](#author)

---

## Overview

The **International Banking Management System** provides a complete banking portal via an interactive command-line interface. It demonstrates advanced concepts in C++, including:
- **Object-Oriented Programming (OOP)**: Encapsulation, Inheritance, Polymorphism, and Abstract Interfaces.
- **File I/O & Serialization**: Persistent account tracking and transaction ledger generation using CSV and formatted text files.
- **Console UX Design**: Colored ANSI styling, custom typewriter text rendering (`slowPrint`), and animated progress indicators for authentication and logout sequences.
- **Strict Data Integrity**: Rigorous validation loops for Pakistani CNIC formatting, password entropy, account IDs, and balance thresholds.

---

## Key Features

### 1. User & Account Management
- **Account Registration**: Create a new account with validated personal credentials (Name, CNIC, unique username, strong password, and minimum initial deposit of PKR 5,000).
- **Automated IBAN Generation**: Automatically issues an authentic-style IBAN identifier (`PK01-IBAN-0000XXXXXXXX`) with an 8-digit collision-resistant unique account number.
- **Account Information Viewer**: Displays masked CNIC and protected credentials with real-time timestamps.
- **Password Modification**: Self-service password change workflow enforcing complex security policies.

### 2. Banking Operations & Transactions
- **Balance Inquiry**: Check current account balances formatted to two decimal places.
- **Cash Deposit**: Deposit funds into the account with real-time balance recalculation and receipt output.
- **Cash Withdrawal**: Withdraw funds with immediate overdraft protection and balance deduction.
- **Inter-Account Money Transfer**: Transfer funds directly to another account by IBAN / Account ID. Includes recipient validation, identity confirmation prompt, and simultaneous debit/credit processing.
- **Full Transaction Ledger**: Maintains a reverse-chronological transaction log for every account (`<username>_Transactions.txt`), allowing users to inspect complete audit statements.

### 3. Interactive Terminal Experience
- **ANSI Color Coding**: Intuitive visual hierarchy using color-coded alerts (green for success, red for errors, yellow for prompts, cyan/magenta for headers).
- **Animated Typewriter Effect**: Engaging terminal presentation using microsecond delay printing.
- **Terminal Spinners**: Realistic loading bars and spinners during user login and session termination.

---

## Architecture & OOP Design

The system is architected around clean object-oriented design principles:

```mermaid
classDiagram
    class User {
        -string name
        -string cnic
        -string username
        -string account_number
        -double balance
        -string passwd
        +static vector~string~ USER_NAME
        +static vector~int~ account_IDs
        +User()
        +User(name, cnic, username, initial_balance, passwd)
        +modifypasswd() void
        +viewAccountDetails(date, time) void
        +getName() string
        +getBalance() double
        +setbalance(amount) void
        +getAccount_number() string
        +getUser_name() string
        +static loadAccount_ids() vector~int~
        +static LoadUser_names() vector~string~
    }

    class Transactions {
        <<abstract>>
        +virtual execute(User& user, string date, string time) void*
        +showTransactions_History(username) void
        +virtual ~Transactions()
    }

    class Check_balance {
        +execute(User& user, string date, string time) void
    }

    class Deposit {
        -double deposit_amount
        +Deposit(amount)
        +execute(User& user, string date, string time) void
    }

    class Withdraw {
        -double withdraw_amount
        +Withdraw(amount)
        +execute(User& user, string date, string time) void
    }

    class Transfer {
        -double transfer_amount
        -string name
        +Transfer(amount, name)
        +execute(User& user, string date, string time) void
    }

    Transactions <|-- Check_balance : inherits
    Transactions <|-- Deposit : inherits
    Transactions <|-- Withdraw : inherits
    Transactions <|-- Transfer : inherits
    Transactions ..> User : executes on
```

- **Abstraction & Polymorphism**: An abstract base class `Transactions` specifies a pure virtual `execute(...)` interface. The derived classes (`Check_balance`, `Deposit`, `Withdraw`, `Transfer`) encapsulate their specific financial rules and receipt formatting.
- **Encapsulation**: Critical user data attributes are kept private within the `User` class, accessible strictly through validated mutators and accessors.
- **Friend Functions**: High-performance persistence helpers (`saveAccount_details`, `loadAccount_details`, `verify_login`) interact with private state without exposing internal fields to global scope.

---

## Project Directory Structure

```plaintext
bank-management-system/
├── CMakeLists.txt              # CMake build configuration
├── Makefile                    # Standard Makefile build configuration
├── README.md                   # Project documentation
├── LICENSE                     # MIT License
├── .gitignore                  # Git ignore rules for binaries and user logs
├── src/
│   └── bank_management_system.cpp  # Core source code
├── data/
│   ├── Accounts.csv.example    # Example account database template
│   ├── Account_Ids.csv.example # Example account IDs list template
│   └── User_names.csv.example  # Example usernames list template
├── Accounts.csv                # Primary user account storage
├── Account_Ids.csv             # Registered account ID registry
└── User_names.csv              # Registered username registry
```

---

## Prerequisites

- **C++ Compiler**: `g++` (GCC) 7.0+ or `clang++` with C++17 support
- **Build Utilities**: `make` or `cmake` (version 3.10+)
- **Operating System**: Linux, macOS, or any POSIX-compliant terminal (relies on `usleep` and ANSI escape sequences)

---

## Installation & Build Instructions

### Method 1: Using Make (Recommended)

1. Clone the repository:
   ```bash
   git clone https://github.com/Umair-Nawaz0/bank-management-system.git
   cd bank-management-system
   ```

2. Compile the project:
   ```bash
   make
   ```

3. Run the executable:
   ```bash
   make run
   # or directly:
   ./bank_management_system
   ```

4. Clean build artifacts:
   ```bash
   make clean
   ```

---

### Method 2: Using CMake

```bash
mkdir build && cd build
cmake ..
cmake --build .
./bank_management_system
```

---

### Method 3: Direct Compilation with g++

```bash
g++ -std=c++17 -Wall -Wextra -O2 src/bank_management_system.cpp -o bank_management_system
./bank_management_system
```

---

## Usage & Menu Navigation

When running the application, you are presented with the primary authentication portal:

```plaintext
---------------Welcome to International Bank---------------

1-Create account
2-Login
3-Exit
```

### Account Portal Menu
Once logged in, the user dashboard provides 8 core functions:

1. **View Account Details**: Displays registered holder name, masked CNIC (`XXXXX-XXXXXXX-X`), username, and IBAN.
2. **Check Balance**: Displays current account balance in PKR.
3. **Deposit Money**: Enter deposit amount; instantly reflects on account balance.
4. **Withdraw Money**: Enter withdrawal amount; verifies sufficient funds before deduction.
5. **Transfer Money to Another Account**:
   - Prompts for receiver's 8-digit Account ID.
   - Verifies target account exists and displays recipient name for confirmation (`y/n`).
   - Transfers the requested amount and updates both parties' records.
6. **Change Password**: Validates current password and enforces new password requirements.
7. **Transaction History**: Displays complete reverse-chronological transaction statements.
8. **Logout**: Safely flushes session data and logs out with animated spinner.

---

## Data Storage & Persistence

The application employs flat-file persistence:

| File | Purpose |
| :--- | :--- |
| `Accounts.csv` | Comma-delimited table storing name, CNIC, username, password, IBAN, and balance. |
| `Account_Ids.csv` | Set of issued 8-digit IDs ensuring new accounts never receive duplicates. |
| `User_names.csv` | Registry of taken usernames for fast collision checks during registration. |
| `<username>_Transactions.txt` | Per-user detailed transaction journal recording all operations with timestamps. |

---

## Security & Validation Policies

- **Name Validation**: Must begin with an uppercase letter; numbers and special symbols are rejected.
- **CNIC Validation**: Strict adherence to the `XXXXX-XXXXXXX-X` format (15 characters total, digits only with hyphens at indices 5 and 13).
- **Username Validation**: Minimum 6 characters, lowercase letters only, no spaces, strictly unique.
- **Password Strength Policy**:
  - Minimum 8 characters in length.
  - At least 1 uppercase letter (`A-Z`).
  - At least 1 lowercase letter (`a-z`).
  - At least 1 numeric digit (`0-9`).
  - At least 1 special character (`!@#$%^&*...`).
  - No whitespace characters permitted.
- **Overdraft Protection**: Prohibits withdrawals or transfers exceeding the available balance.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## Author

**Umair Nawaz**  
- GitHub: [@Umair-Nawaz0](https://github.com/Umair-Nawaz0)
- Email: sardarumairnawazkhan@gmail.com
