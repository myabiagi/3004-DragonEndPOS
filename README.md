# DragonEndPOS — Deliverable 2

## Requirements

- Course Ubuntu virtual machine (or OpenStack environment)
- Qt Creator 6.0.2 with the provided Qt development kit and qmake

## Installation, Build, and Launch Instructions

1. Extract the submission ZIP into a folder on the course VM.
2. Open Qt Creator and select File > Open File or Project.
3. Open `DragonEndCafePOS.pro` and select the Desktop kit.
4. Select Build > Build Project (Ctrl+B).
5. Select Build > Run (Ctrl+R).

## Database Setup (Option A)

The pre-populated `dragonEndPOS.sqlite3` file is included alongside `DragonEndCafePOS.pro`. It is automatically copied into the build directory if it does not already exist. No manual database setup is required.

To reset the database, close the application, delete the database from the build directory, and rebuild the project.

## Default Account Identifiers

The system uses user identification rather than true authentication. Users enter their username, loyalty points number, or staff ID. Passwords are not required.

### Customers (Username, Loyalty Points Number)
- `mya.biagi`, `0001`
- `finnick.stormrider`, `0002`
- `mira.willowstep`, `0003`
- `cedric.ashborne`, `0004`
- `lyra.moonwhisper`, `0005`

### Kitchen Staff (Username, Staff ID)
- `simon.siju`, `K-1001`
- `rowan.emberpot`, `K-1002`

### Cashiers (Username, Staff ID)
- `ishaan.bahl`, `C-2001`
- `nora.quicktill`, `C-2002`

### Manager (Username, Staff ID)
- `briar.stonekettle`, `M-3001`

### Administrator (Username, Staff ID)
- `sage.ledgerkeep`, `A-4001`

## Features excluded from the Deliverable 2 prototype

- External payment authorization (orders are automatically recorded as paid)
- In-person cashier ordering or redemption
- Inventory quantities, sold-out handling, ingredient stock deduction or return, and vendor orders
- Manager menu changes other than price
- Administrator account creation and reports
- Audit logs and session timeout
- AODA accessibility compliance
