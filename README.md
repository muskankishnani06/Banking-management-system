
video link :-  https://drive.google.com/file/d/1y_f_zI3XB5yFfsu364uDQFJ2NBptH_dL/view?usp=sharing

online GDB link :- https://onlinegdb.com/AwjD8bm6Q

# Banking System (C++)

A simple console-based banking management system written in C++ that demonstrates **object-oriented programming** concepts such as inheritance, polymorphism, abstraction, and encapsulation.

## Features

- Create and manage three types of bank accounts:
  - **Savings Account** – earns interest based on a configurable interest rate.
  - **Checking Account** – supports withdrawals beyond balance up to an overdraft limit.
  - **Fixed Deposit Account** – earns interest based on a fixed term (in months).
- Deposit and withdraw funds with input validation.
- Calculate interest for any account (logic varies by account type).
- Display detailed information for all accounts.
- Menu-driven console interface for easy interaction.

## Class Structure

```
BankAccount (abstract base class)
├── SavingsAccount
├── CheckingAccount
└── FixedDepositAccount
```

### `BankAccount` (Base Class)
Holds common account data and behavior:
- `accountNumber`, `accountHolderName`, `balance` (private members)
- `deposit(amount)` – adds funds, with validation
- `withdraw(amount)` – removes funds if sufficient balance exists
- `getBalance()` / `setBalance()` – accessors
- `calculateInterest()` – **pure virtual**, must be implemented by derived classes
- `displayAccountInfo()` – virtual, can be overridden for custom formatting

### `SavingsAccount`
- Adds an `interestRate` field.
- `calculateInterest()` computes simple interest based on the rate.

### `CheckingAccount`
- Adds an `overdraftLimit` field.
- `checkOverdraft(amount)` verifies a withdrawal doesn't exceed balance + overdraft limit.
- Overrides `withdraw()` to allow overdraft-based withdrawals.
- `calculateInterest()` is a no-op (checking accounts don't earn interest).

### `FixedDepositAccount`
- Adds a `term` field (in months).
- `calculateInterest()` computes interest using a fixed 8% annual rate, prorated by term.

## How It Works

The program uses a `vector<BankAccount*>` to store pointers to different account types, taking advantage of **polymorphism** — each account type implements `calculateInterest()` and `displayAccountInfo()` differently, but they're all accessed through the same base class interface.

On startup, three sample accounts are created:

| Index | Type                | Holder  | Balance | Extra Detail        |
|-------|---------------------|---------|---------|----------------------|
| 0     | Savings Account      | Muskan  | 10,000  | 5% interest rate     |
| 1     | Checking Account     | Riya    | 15,000  | 5,000 overdraft limit|
| 2     | Fixed Deposit Account| Priyal  | 20,000  | 12-month term        |

## Menu Options

```
1. Display All Accounts
2. Deposit
3. Withdraw
4. Calculate Interest
0. Exit
```

Select an option, then follow the prompts to choose an account (by index) and enter an amount where applicable.

## Building and Running

### Compile
```bash
g++ -o banking_system banking_system.cpp
```

### Run
```bash
./banking_system
```

> Replace `banking_system.cpp` with the actual filename if different.

## Example Session

```
========== BANKING SYSTEM ==========
1. Display All Accounts
2. Deposit
3. Withdraw
4. Calculate Interest
0. Exit
Enter Choice: 1

Account Index : 0

========== Savings Account ==========
Account Number : 101
Account Holder : Muskan
Balance        : 10000
Interest Rate  : 5%
```

## Memory Management

All accounts are dynamically allocated with `new` and stored as base class pointers. The destructor in `BankAccount` is declared `virtual` to ensure proper cleanup of derived class resources, and all allocated memory is freed with `delete` before the program exits.

## Possible Improvements

- Add input validation for non-numeric menu input.
- Support adding new accounts at runtime.
- Persist account data to a file between sessions.
- Replace raw pointers with smart pointers (`std::unique_ptr`) for safer memory management.
- Add unit tests for account operations.

## License

This project is provided as-is for educational purposes.
