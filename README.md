# DragonEndPOS — Deliverable 2

## Requirements

- Course Ubuntu virtual machine (or OpenStack environment) with Qt Creator 6.0.2 and the provided Qt Widgets development kit
- qmake build system included with the course Qt installation

## Installation and launch in Qt Creator

1. Extract the submission ZIP into a folder on the course VM. Keep the directory structure unchanged.
2. Open Qt Creator. Select "File > Open File or Project", then open `DragonEndCafePOS.pro` from the extracted folder.
3. Select the installed "Desktop" kit when prompted.
4. Select "Build > Build Project" (or press Ctrl+B).
5. Select "Build > Run" (or press Ctrl+R).
6. The Dragon's End Café identification window appears.

## Default account identifiers

The system uses user identification rather than true authentication. Users enter their username, loyalty points number, or staff ID. Passwords are not required.

Customers (username, loyalty points number):
- `mya.biagi`, `0001`
- `finnick.stormrider`, `0002`
- `mira.willowstep`, `0003`
- `cedric.ashborne`, `0004`
- `lyra.moonwhisper`, `0005`

Kitchen staff (username, staff ID):
- `simon.siju`, `K-1001`
- `rowan.emberpot`, `K-1002`

Cashiers:
- `ishaan.bahl`, `C-2001`
- `nora.quicktill`, `C-2002`

Manager:
- `briar.stonekettle`, `M-3001`

Administrator:
- `sage.ledgerkeep`, `A-4001`

## Database (Option A)

The source folder contains a pre-populated `dragonEndPOS.sqlite3` alongside `DragonEndCafePOS.pro`. The qmake project copies it into the build directory only if the runtime copy does not exist. The application opens the database beside its executable. The Qt SQLite driver (`QSQLITE`) must be available in the existing kit.

- **What is saved:** users, customer balances, menu prices and recipes, orders and purchased items, cancellation and pickup timestamps. Queue membership is derived from saved order statuses. SQL views and an index represent the kitchen and pickup queues without duplicating membership records. Past orders keep their purchased unit prices.
- **Dates:** saved and displayed as `YYYY-MM-DD:HH:MM` (local time).
- **Resetting:** close the program and delete only the runtime `dragonEndPOS.sqlite3` from the separate build directory, then rebuild. This copies the clean source database. Do not delete or modify the source database when testing. Use a shadow build directory, not an in-source build.
- **Changing the schema or default data:** edit `database/schema.sql` or `database/seed.sql`, then run `bash database/build_default_db.sh` (requires the `sqlite3` command for development only). This replaces the source database, not the runtime database. After an incompatible schema change, back up any development runtime database and regenerate it by rebuilding. Do not reset a user's saved data automatically.
- **Mapping:** `DatabaseLoader` reconstructs domain objects from saved records at startup. `UserDirectory`, `MenuCatalog` and `OrderRepository` save changes through the same `DataStore`. `SqlDataStore` uses transactions and prepared SQL statements to save before applying model changes.

## Current implementation status

- Existing customer and kitchen interfaces remain in place.
- The Model and Controller code for cancellation, cashier pickup and manager price changes is present, but the D2 Views and navigation are not yet integrated.
- Final Qt build, runtime and persistence tests are required after integration.

## Features excluded from the Deliverable 2 prototype

- External payment authorization (orders are automatically recorded as paid)
- In-person cashier ordering or redemption
- Inventory quantities, sold-out handling, ingredient stock deduction or return, and vendor orders
- Manager menu changes other than price
- Administrator account creation and reports
- Audit logs and session timeout
- AODA accessibility compliance
