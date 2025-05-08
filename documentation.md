Okay, here is the detailed documentation based strictly on the provided C++ code snippets for your Mini Banking System.

## Mini Banking System Documentation

This document describes the classes, their attributes, and methods for the Mini Banking System, a console-based application developed in C++ simulating basic banking operations.

---

**Overall Project Structure:**

The system is organized into several C++ classes, managed within the `MiniBanking` namespace. Key components include:

*   **Core Entities:** `Customer`, `BankAccount` (and its derived classes `SavingsAccount`, `CheckingAccount`), `Transaction`.
*   **System Management:** `BankSystem` orchestrates user interactions and core banking logic.
*   **Utilities:** `ReportGenerator` for creating transaction reports, and `Utils` for common helper functions.

---

### 1. `MiniBanking::Transaction`
(from `Transaction.cpp`)

Represents a single financial transaction within the banking system.

**Attributes:**
*   `std::string transactionID_`: A unique identifier for the transaction.
*   `TransactionType type_`: The type of transaction (e.g., DEPOSIT, WITHDRAW, TRANSFER). (Note: `TransactionType` enum definition is implied, not shown in `.cpp`).
*   `double amount_`: The monetary amount of the transaction.
*   `std::chrono::system_clock::time_point timestamp_`: The date and time when the transaction occurred.
*   `std::string sourceAccountID_`: The ID of the account from which funds are moved (if applicable).
*   `std::string destinationAccountID_`: The ID of the account to which funds are moved (if applicable).
*   `std::string note_`: An optional note or description for the transaction.

**Methods:**
*   **`Transaction(std::string id, TransactionType type, double amount, std::chrono::system_clock::time_point timestamp, std::string sourceID, std::string destID, std::string note)`**:
    Constructor to initialize a new transaction.
*   **`const std::string& getID() const`**:
    Returns the transaction's unique ID.
*   **`TransactionType getType() const`**:
    Returns the type of the transaction.
*   **`double getAmount() const`**:
    Returns the monetary amount of the transaction.
*   **`std::chrono::system_clock::time_point getTimestamp() const`**:
    Returns the timestamp of the transaction.
*   **`const std::string& getSourceAccountID() const`**:
    Returns the ID of the source account.
*   **`const std::string& getDestinationAccountID() const`**:
    Returns the ID of the destination account.
*   **`const std::string& getNote() const`**:
    Returns the note associated with the transaction.
*   **`bool operator<(const Transaction& other) const`**:
    Comparison operator to sort transactions primarily by timestamp.

**Non-Member Helper Function:**
*   **`std::string transactionTypeToString(TransactionType type)`**:
    (Defined in `Transaction.cpp`, likely declared in `Transaction.h`)
    Converts a `TransactionType` enum value to its string representation.

---

### 2. `MiniBanking::BankAccount`
(from `BankAccount.cpp`)

A base class representing a generic bank account.

**Attributes:**
*   `std::string accountID_`: A unique identifier for the bank account.
*   `std::string ownerName_`: The name of the customer who owns the account.
*   `double balance_`: The current monetary balance of the account.

**Methods:**
*   **`BankAccount(std::string accountID, std::string ownerName, double initialBalance = 0.0)`**:
    Constructor to initialize a new bank account. Throws `std::invalid_argument` if `initialBalance` is negative, or if `accountID` or `ownerName` is empty.
*   **`const std::string& getAccountID() const`**:
    Returns the account's unique ID.
*   **`const std::string& getOwnerName() const`**:
    Returns the name of the account owner.
*   **`double getBalance() const`**:
    Returns the current balance of the account.

**Protected Methods (for derived classes):**
*   **`bool decreaseBalance(double amount)`**:
    Decreases the account balance by the specified amount. Returns `true` if successful (amount is positive and sufficient funds exist), `false` otherwise.
*   **`void increaseBalance(double amount)`**:
    Increases the account balance by the specified amount. Does nothing if the amount is not positive.

**Virtual Methods (intended for override by derived classes):**
*   **`virtual bool deposit(double amount)`**:
    Default implementation: returns `false`. Meant to be overridden by account types that allow deposits.
*   **`virtual bool withdraw(double amount)`**:
    Default implementation: returns `false`. Meant to be overridden by account types that allow withdrawals.
*   **`virtual bool initiateTransferOut(double amount)`**:
    Attempts to decrease the balance for an outgoing transfer. Returns `true` if funds were sufficient and balance decreased, `false` otherwise. Derived classes should implement `canTransferTo` logic before calling or reimplementing.
*   **`virtual bool receiveTransfer(double amount)`**:
    Increases the balance for an incoming transfer. Returns `true` if successful (amount is positive), `false` otherwise.

*(Note: `getAccountType()` is not a virtual method of `BankAccount` itself but is implemented in derived classes like `CheckingAccount` and `SavingsAccount`.)*

---

### 3. `MiniBanking::CheckingAccount`
(from `CheckingAccount.cpp`)

Represents a checking bank account, inheriting from `BankAccount`.

**Attributes:**
*   (Inherits all attributes from `BankAccount`)

**Methods:**
*   **`CheckingAccount(const std::string& accountID, const std::string& ownerName, double initialBalance = 0.0)`**:
    Constructor, calls the base class `BankAccount` constructor.
*   **`std::string getAccountType() const` (Overrides conceptually, if base had it as virtual)**:
    Returns the string "Checking Account".
*   **`bool canTransferTo(const BankAccount& destination) const` (Overrides conceptually, if base had it as virtual)**:
    Determines if this checking account can transfer funds to the specified destination account. Always returns `true` as per current implementation (checking accounts can transfer to any type).
*   **`bool deposit(double amount)` (Overrides `BankAccount::deposit`)**:
    Deposits the specified amount into the account. Returns `true` if successful (amount is positive), `false` otherwise.
*   **`bool withdraw(double amount)` (Overrides `BankAccount::withdraw`)**:
    Withdraws the specified amount from the account. Returns `true` if successful (amount is positive and sufficient funds exist), `false` otherwise.

---

### 4. `MiniBanking::SavingsAccount`
(from `SavingsAccount.cpp`)

Represents a savings bank account, inheriting from `BankAccount`.

**Attributes:**
*   (Inherits all attributes from `BankAccount`)

**Methods:**
*   **`SavingsAccount(const std::string& accountID, const std::string& ownerName, double initialBalance = 0.0)`**:
    Constructor, calls the base class `BankAccount` constructor.
*   **`std::string getAccountType() const` (Overrides conceptually, if base had it as virtual)**:
    Returns the string "Savings Account".
*   **`bool canTransferTo(const BankAccount& destination) const` (Overrides conceptually, if base had it as virtual)**:
    Determines if this savings account can transfer funds to the specified destination account. Returns `true` if the destination account belongs to the same owner AND is a `CheckingAccount`, `false` otherwise.

*(Note: `SavingsAccount` does not override `deposit` or `withdraw` from `BankAccount`, so instances of `SavingsAccount` will use the base class implementations which return `false`, effectively disallowing direct deposits or withdrawals for savings accounts through these methods.)*

---

### 5. `MiniBanking::Customer`
(from `Customer.cpp`)

Represents a bank customer.

**Attributes:**
*   `std::string name_`: The name of the customer.
*   `std::string savingsAccountID_`: The ID of the customer's savings account (can be empty if not yet set).
*   `std::string checkingAccountID_`: The ID of the customer's checking account (can be empty if not yet set).

**Methods:**
*   **`Customer(const std::string& name)`**:
    Constructor to initialize a new customer with a given name. Account IDs are initially empty.
*   **`const std::string& getName() const`**:
    Returns the customer's name.
*   **`const std::string& getSavingsAccountID() const`**:
    Returns the ID of the customer's savings account.
*   **`const std::string& getCheckingAccountID() const`**:
    Returns the ID of the customer's checking account.
*   **`void setSavingsAccountID(const std::string& id)`**:
    Sets the ID for the customer's savings account.
*   **`void setCheckingAccountID(const std::string& id)`**:
    Sets the ID for the customer's checking account.

---

### 6. `MiniBanking::BankSystem`
(from `BankSystem.cpp`)

The main class that manages the banking system's operations and user interface.

**Attributes:**
*   `std::map<std::string, Customer> customers_`: Stores customers, keyed by customer name.
*   `std::map<std::string, std::unique_ptr<BankAccount>> accounts_`: Stores bank accounts (polymorphically), keyed by account ID.
*   `std::vector<Transaction> transactions_`: Stores a log of all transactions.
*   `std::mt19937 randomEngine_`: A random number generator engine.
*   `int nextTransactionIDCounter_`: A counter to generate unique transaction IDs.

**Public Methods:**
*   **`BankSystem()`**:
    Constructor. Seeds the random number generator and initializes `nextTransactionIDCounter_`.
*   **`void run()`**:
    Starts the main application loop, displaying menus and handling user choices.

**Private/Helper Methods (inferred from usage, responsible for internal logic and UI):**

*   **UI Display Methods:**
    *   `void displayMainMenu() const`: Displays the main menu options.
    *   `void displayCustomerMenu(const Customer& customer) const`: Displays options for a specific customer.
    *   `void displayAccountMenu(const BankAccount& account) const`: Displays options for a specific bank account.
    *   `void clearScreen() const`: Clears the console screen (platform-dependent).
    *   `void pause() const`: Pauses execution and waits for user to press Enter.
*   **User Input Prompts:**
    *   `std::string promptForString(const std::string& prompt) const`: Prompts user for string input.
    *   `double promptForDouble(const std::string& prompt) const`: Prompts user for a non-negative double input.
    *   `int promptForInt(const std::string& prompt, int minVal, int maxVal) const`: Prompts user for an integer input within a specified range.
*   **Core Logic Helpers:**
    *   `Customer* findCustomerByName(const std::string& name)`: Finds a customer by name.
    *   `const Customer* findCustomerByName(const std::string& name) const`: Const version of `findCustomerByName`.
    *   `BankAccount* findAccountByID(const std::string& id)`: Finds a bank account by ID.
    *   `const BankAccount* findAccountByID(const std::string& id) const`: Const version of `findAccountByID`.
    *   `std::string generateUniqueAccountID(bool isSavings)`: Generates a unique ID for a new bank account.
    *   `std::string generateUniqueTransactionID()`: Generates a unique ID for a new transaction.
    *   `void addTransaction(TransactionType type, double amount, const std::string& sourceID, const std::string& destID, const std::string& note)`: Creates and records a new transaction.
*   **Main Menu Action Handlers:**
    *   `void handleRegisterNewCustomer()`: Handles the process of registering a new customer and creating their accounts.
    *   `void handleAccessCustomerAccounts()`: Handles navigating to a specific customer's accounts and options.
    *   `void handleDisplayAllAccounts() const`: Displays a summary of all accounts in the system.
    *   `void handleGenerateGlobalReport() const`: Initiates the generation of a global transaction report.
*   **Customer Menu Action Handlers:**
    *   `void handleAccessSpecificAccount(Customer& customer, bool accessSavings)`: Navigates to a specific account (savings or checking) of a customer.
    *   `void handleViewCustomerTransactions(const Customer& customer) const`: Displays all transactions related to a customer's accounts.
    *   `void handleGenerateCustomerReport(const Customer& customer) const`: Initiates the generation of a transaction report for a specific customer.
*   **Account Menu Action Handlers:**
    *   `void handleDeposit(BankAccount* account)`: Handles depositing funds into a (checking) account.
    *   `void handleWithdraw(BankAccount* account)`: Handles withdrawing funds from a (checking) account.
    *   `void handleTransfer(BankAccount* sourceAccount)`: Handles transferring funds from one account to another.
    *   `void handleViewAccountHistory(const BankAccount& account) const`: Displays the transaction history for a specific account.
    *   `void handleGenerateAccountReport(const BankAccount& account) const`: Initiates the generation of a transaction report for a specific account.

---

### 7. `MiniBanking::ReportGenerator`
(from `ReportGenerator.cpp`)

A utility class with static methods for generating various transaction reports as text files.

**Static Public Methods:**
*   **`std::string generateGlobalReport(const std::vector<Transaction>& allTransactions)`**:
    Generates a report containing all transactions in the system, sorted chronologically.
    Returns the filename of the generated report, or an empty string on failure.
*   **`std::string generateCustomerReport(const Customer& customer, const std::vector<Transaction>& allTransactions)`**:
    Generates a report containing all transactions related to a specific customer's accounts, sorted chronologically.
    Returns the filename of the generated report, or an empty string on failure.
*   **`std::string generateAccountReport(const BankAccount& account, const std::vector<Transaction>& allTransactions)`**:
    Generates a report containing all transactions involving a specific bank account, sorted chronologically.
    Returns the filename of the generated report, or an empty string on failure.

**Static Private Helper Method:**
*   **`bool writeTransactionsToFile(const std::string& filename, const std::string& reportTitle, const std::vector<Transaction>& transactions)`**:
    A helper function that takes a list of transactions and writes them to a specified file with a given title. Returns `true` on success, `false` on failure.

---

### 8. `MiniBanking::Utils`
(from `Utils.cpp`)

A utility class providing various static helper functions, primarily for date/time formatting and string manipulation.

**Static Public Methods:**
*   **`std::string getCurrentDateString()`**:
    Returns the current date as a string in "YYYY-MM-DD" format.
*   **`std::string getCurrentDateTimeString()`**:
    Returns the current date and time as a string in "YYYY-MM-DD HH:MM:SS" format.
*   **`std::string sanitizeFilenamePart(const std::string& input)`**:
    Sanitizes a string to be safely used as part of a filename (e.g., replaces spaces with underscores).
*   **`std::string formatTimestamp(const std::chrono::system_clock::time_point& timePoint)`**:
    Formats a `std::chrono::system_clock::time_point` into a string representation "YYYY-MM-DD HH:MM:SS".

**Static Private Helper Method:**
*   **`static std::tm getCurrentLocalTime()`**:
    A helper function to get the current local time as an `std::tm` struct.

---

### `main.cpp`

The entry point of the application.

**Functionality:**
*   Creates an instance of `MiniBanking::BankSystem`.
*   Calls the `run()` method on the `BankSystem` instance to start the application.
*   Includes basic error handling for exceptions that might occur during `BankSystem` initialization or execution.
*   Prints "¥" to the console at the beginning.

---

### Interface, Operator Overloading and Function Overloading
**Interface**: The `BankAccount` class defines some basic methods that must be implemented by its subclasses (such as `CheckingAccount` and `SavingsAccount`).

**Operator Overloading**: The `Transaction` class overloads the `<` operator to compare the timestamps of two `Transaction` objects.

**Function Overloading**: The `findCustomerByName` method in the `BankSystem` class has two versions with different return types (`Customer*` and `const Customer*`).