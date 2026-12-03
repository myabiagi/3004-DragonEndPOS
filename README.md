# DragonEndPOS — Deliverable 1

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

Log in with a full name, username, loyalty number (customers) or staff ID (staff).

Customers (username, loyalty number):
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

## Database

The program uses the pre-populated SQLite database `database/dragonend.db` in this folder. No setup is needed: build and run. The project file builds the file's full path into the program, so it is found wherever Qt Creator puts the build. The Qt SQLite driver (`QSQLITE`) must be installed.

- **What is saved:** users, customer balances, the menu with prices and recipes (including manager price changes), all orders and order items with their cancellation and pickup times, and the kitchen and pickup queues (`order_queue` and `pickup_queue` tables). Each change is saved as soon as it happens, and changes that touch several records (placing, completing, picking up or cancelling an order) are saved in one transaction. Past orders keep the price they were charged. Restarting the program restores everything as it was.
- **Dates** are stored and shown as `YYYY-MM-DD:HH:MM`.
- **Resetting:** the program never resets the data on its own. To restore the default data, close the program and delete `database/dragonend.db`; the next start recreates it from a clean copy built into the program (`database/default/dragonend_default.db`). Running the program changes `database/dragonend.db`, so in git use `git checkout database/dragonend.db` to undo test changes before committing.
- **Changing the schema or default data:** edit `database/schema.sql` or `database/seed.sql`, then run `database/build_default_db.sh` (needs the `sqlite3` command) to rebuild both database files. This replaces `database/dragonend.db`.
- **Mapping:** `DatabaseLoader` builds every object from its query records at startup (a `users` row and its `customers` or `staff` row become a `Customer` or `Staff` subclass, a `menu_items` row becomes a `MenuItem`, and so on). `SqlDataStore` saves each change before the model applies it, so a failed save leaves both unchanged.

## Deliverable 1 scope / not implemented

The following full-project features are excluded from the Deliverable 1 prototype:

- External payment authorization (D1 orders are automatically recorded as paid)
- In-person cashier ordering
- Inventory quantities, sold-out handling, and ingredient stock deduction
- Manager menu/inventory editing and vendor orders
- Administrator account creation and reports
- Audit logs and session timeout
- AODA accessibility compliance