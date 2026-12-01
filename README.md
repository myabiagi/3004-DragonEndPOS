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

Customers:
- `mya.biagi`
- `finnick.stormrider`
- `mira.willowstep`
- `cedric.ashborne`
- `lyra.moonwhisper`

Kitchen staff:
- `simon.siju`
- `rowan.emberpot`

Cashiers:
- `ishaan.bahl`
- `nora.quicktill`

Manager:
- `briar.stonekettle`

Administrator:
- `sage.ledgerkeep`

## Database

The schema is in `database/schema.sql` and the default data is in `database/seed.sql`. Both are compiled into the app as Qt resources and need the Qt SQLite driver (`QSQLITE`).

On first launch, `DatabaseManager` creates `dragonend.db` in the application data folder. On Ubuntu this is `~/.local/share/DragonEndCafePOS/`, and on macOS it is `~/Library/Application Support/DragonEndCafePOS/`. The schema and default data are written in one transaction, and the schema version is recorded in `PRAGMA user_version`. Later launches use the existing file.

At startup, `DatabaseLoader` reads the saved users, menu and orders into the model. `SqlDataStore` saves each change before the model applies it: placing an online order, completing an order in the kitchen, and editing a customer's email or home address. If a save fails, the model is left unchanged and the user sees an error.

To reset the app to its default data, close it and delete `dragonend.db`. This is also the way to clear a completed order: D1 has no pickup step, so a customer with a completed order cannot place another until the file is reset.

If the database cannot be opened (for example, the SQLite driver is missing), the app logs a warning and falls back to the in-memory data from `DefaultDataLoader`, and changes are not saved. Keep `seed.sql` and `DefaultDataLoader` in step.

## Deliverable 1 scope / not implemented

The following full-project features are excluded from the Deliverable 1 prototype:

- External payment authorization (D1 orders are automatically recorded as paid)
- Online order cancellation and refunds
- In-person cashier ordering and pickup transitions
- Inventory quantities, sold-out handling, and ingredient stock deduction
- Manager menu/inventory editing and vendor orders
- Administrator account creation and reports
- Audit logs, session timeout, and database/file persistence
- AODA accessibility compliance