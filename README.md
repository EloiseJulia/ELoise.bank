
# Mini Banking System

A console-based application developed in C++ simulating a basic banking system. This project demonstrates object-oriented programming principles (encapsulation, inheritance, polymorphism), multi-file organization, headers, namespaces, and basic transaction handling and reporting.

## Personal Information
*   **English Name:** Eloise
*   **Chinese Name:** 张沈宁
*   **ID:** 2023900907

## Project Overview and Features

This application provides a command-line interface for users to interact with a simulated bank. Key features include:

*   **Customer Registration:** Create new customers, automatically generating associated Savings and Checking accounts with unique, Chinese-style account IDs.
*   **Account Identification:** Unique account IDs in the format `62XX-YYYY-ZZZZ-AAAA`, where `XX` indicates account type (21 for Savings, 22 for Checking) and the other parts are randomly generated unique identifiers.
*   **Customer & Account Access:** Access customer information by name and then access specific accounts (Savings or Checking) by selecting from the customer's accounts.
*   **Transaction Operations:** Perform Deposit, Withdraw, and Transfer operations on accounts.
*   **Transaction Rules:**
    *   Deposits and Withdrawals are only allowed for Checking accounts.
    *   Savings accounts can only transfer funds to the same customer's Checking account.
    *   Checking accounts can transfer funds to any account.
*   **Transaction Recording:** All successful transactions (Deposit, Withdraw, Transfer) are recorded with details including a unique ID, type, amount, timestamp, source/destination accounts, and an optional note.
*   **Transaction Reporting:** Generate reports of transactions:
    *   **Global Report:** Includes all transactions in the system.
    *   **Customer Report:** Includes all transactions across a specific customer's accounts.
    *   **Account Report:** Includes all transactions for a specific bank account.
    All reports are generated as text files sorted chronologically by transaction time.
*   **Display All Accounts:** View a list of all Savings and Checking accounts in the system, along with their owners and current balances, including a summary of total accounts, customers, and balance.
*   **Menu-Driven Interface:** Simple console menus guide the user through the available operations.

## Architecture and Design

The project is structured using several distinct C++ classes, promoting modularity and maintainability following Object-Oriented Design principles:

*   **`BankSystem`:** Acts as the central orchestrator. It manages the collections of `Customer`, `BankAccount` (using `std::unique_ptr` for ownership), and `Transaction` objects. It handles the main application loop, user input processing, and delegates operations to other classes.
*   **`Customer`:** Represents a bank customer, holding their name and the unique IDs of their associated Savings and Checking accounts.
*   **`BankAccount` (Abstract Base Class):** Defines the common interface and shared logic for all account types. It stores the account ID, owner name, and balance. It declares virtual functions for operations like `deposit`, `withdraw`, `transfer`, and `canTransferTo`, allowing specific account types to provide their own implementations.
*   **`SavingsAccount` / `CheckingAccount`:** These classes derive from `BankAccount` and implement the specific rules and behaviors for each account type, particularly regarding allowed transactions and transfer capabilities (`canTransferTo`).
*   **`Transaction`:** A simple data structure (struct-like class) used to record details of each banking operation. It includes information necessary for tracking and reporting.
*   **`ReportGenerator`:** A utility class containing static methods responsible for filtering, sorting, and writing transaction data to report files. It encapsulates the file output logic.
*   **`Utils`:** A utility class providing helper functions for common tasks such as retrieving and formatting dates/times and sanitizing strings for filenames.

This structure separates concerns: `BankSystem` manages the high-level flow and data collections, `Customer`/`BankAccount` hierarchies model the core banking entities and their rules, `Transaction` captures events, and `ReportGenerator`/`Utils` handle auxiliary tasks.

## Class Overview

*   **`BankSystem`:** Manages the banking system's state (customers, accounts, transactions) and controls the application flow and user interface interactions.
*   **`Customer`:** Represents a customer, linking their name to their account IDs.
*   **`BankAccount`:** The base class for accounts, defining common properties (ID, owner, balance) and virtual methods for operations.
*   **`SavingsAccount`:** Derived from `BankAccount`, implements specific rules for Savings accounts (e.g., transfer restrictions).
*   **`CheckingAccount`:** Derived from `BankAccount`, implements specific rules for Checking accounts (e.g., allowing deposits/withdrawals).
*   **`Transaction`:** Stores the details of a single banking transaction event.
*   **`ReportGenerator`:** Static class for generating and saving transaction reports to files.
*   **`Utils`:** Static class providing general helper functions (time, string manipulation).

## Building and Running

This project uses CMake for its build system. Please ensure you have CMake and a C++ compiler (like g++, clang++, or MSVC) installed on your system.

1.  **Clone the Repository**


2.  **Create and Enter a Build Directory:**
    ```bash
    mkdir build
    cd build
    ```

3.  **Configure CMake:**
    CMake will detect your compiler and generate build files.
    ```bash
    cmake ..
    ```
    (For specific generators, like Visual Studio, you might need to add `-G "..."`, e.g., `cmake .. -G "Visual Studio 16 2019"`)

4.  **Build the Project:**
    ```bash
    cmake --build .
    ```
    Alternatively, use your build tool directly (e.g., `make` on Unix-like systems, `MSBuild <solution_file>.sln` on Windows with Visual Studio).

5.  **Run the Application:**
    The executable will be located in the `build` directory or potentially a subdirectory like `build/Debug` or `build/Release`.

    ```bash
    # On Unix-like systems
    ./mini_banking

    # On Windows (example path)
    .\Debug\mini_banking.exe
    ```

The program will start and display the main menu in the console.

