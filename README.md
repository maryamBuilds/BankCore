# BankCore — Banking Management System

BankCore is a C++17 console-based banking simulation developed as an extension of a university Object-Oriented Programming group assignment. It models basic savings and checking accounts, account operations, monthly processing, and transaction records.

> **Educational project only.** This is not production banking software. It does not connect to a bank, process real money, or implement production-grade authentication, encryption, audit controls, or regulatory safeguards. Do not enter real personal or financial information.

## Project Background

BankCore originated as a group academic project developed for the Object-Oriented Programming (OOP) course at MNS University of Agriculture, Multan.

The original project was presented to the course instructor on 20 May 2026. It was subsequently used as the foundation for an extended version, incorporating improvements in code architecture, functionality, maintainability, and software design.

## Features

- Create Savings and Checking accounts with automatically generated account numbers.
- List accounts and inspect account details.
- Deposit, withdraw, and transfer simulated funds.
- View per-account transaction history with timestamps.
- Update account-holder names and annual interest rates.
- Apply monthly interest and account-specific service charges.
- Close an account after its balance reaches zero.
- Persist account data and transaction history between runs.
- Validate amounts and handle failed operations with exceptions.

## Account rules in this version

| Rule | Savings | Checking |
|---|---:|---:|
| Interest | Annual rate / 12, applied monthly | Annual rate / 12, applied monthly |
| Withdrawals | First 4 per month are free; each additional withdrawal costs 1 unit | Each withdrawal is counted for monthly fee calculation |
| Monthly service fee | 1 unit for each withdrawal beyond the first 4 | 5 units + 0.10 units per withdrawal |
| Overdraft | Not allowed | Not allowed |

Rates are entered as decimal values: enter `0.05` for 5%. Amounts are generic simulated currency units; no real currency is implied.

## Project structure

```text
BankCore/
├── include/                 # Class declarations
│   ├── BankAccount.h
│   ├── SavingsAccount.h
│   ├── CheckingAccount.h
│   └── BankManager.h
├── src/                     # Implementations and application entry point
│   ├── BankAccount.cpp
│   ├── SavingsAccount.cpp
│   ├── CheckingAccount.cpp
│   ├── BankManager.cpp
│   └── main.cpp
├── data/                    # Runtime data files (created/updated by the app)
├── docs/
├── .gitignore
├── CMakeLists.txt
└── README.md
```

## Build and run

### Windows (MinGW-w64 / g++)

Open a terminal in the project root and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o BankCore.exe
./BankCore.exe
```

In Windows Command Prompt, run `BankCore.exe` instead of `./BankCore.exe`.

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o BankCore
./BankCore
```

### CMake

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the project root so that the relative `data/` paths resolve correctly.

## Data files

The application creates `data/accounts.txt` and `data/transactions.txt` when it saves. These are local plain-text simulation files and are intentionally excluded from version control. The `data/` directory includes a `.gitkeep` file so the folder remains in the repository.

## OOP concepts demonstrated

- **Encapsulation:** account state is maintained inside account objects and exposed through controlled methods.
- **Inheritance:** `SavingsAccount` and `CheckingAccount` derive from the abstract `BankAccount` base class.
- **Abstraction:** `BankAccount` defines a common interface for account operations.
- **Runtime polymorphism:** account-specific withdrawal and monthly-processing rules are selected through virtual functions.
- **Composition and ownership:** `BankManager` owns account objects using `std::unique_ptr`.
- **Exception handling:** invalid operations are reported without terminating the application.

## Scope and limitations

BankCore is a learning project, not a real banking platform. Account data is stored in local plain-text files, so it is not encrypted and should not contain real customer information. There is no user login or secure PIN management. The monthly-processing option is manually triggered by the operator; the program does not infer calendar months or run scheduled jobs. Monetary calculations use `double`, which is acceptable for this educational simulation but not appropriate for real financial systems.

## Academic context

The original version was assigned as a group project for an Object-Oriented Programming course. This repository is a subsequent refactor and extension for learning and portfolio purposes. Credit the original group contributors in the repository history or project acknowledgements, and describe your own later changes accurately.

## License

This project is released under the MIT License. See [LICENSE](LICENSE).
