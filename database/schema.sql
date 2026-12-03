-- dragonendpos sqlite schema, version 3
--
-- conventions
--   money       integer cents, columns end in _cents
--   dates       text YYYY-MM-DD; date and time as text YYYY-MM-DD:HH:MM (local time)
--   enums       upper snake case text checked against a fixed list
--
-- this file is not run by the app. build_default_db.sh uses it with seed.sql to
-- create the pre-populated database files. foreign keys are off by default in
-- sqlite, so DatabaseManager turns them on for every connection.

PRAGMA user_version = 3;

-- attributes shared by every user; role is the value returned by getRole()
CREATE TABLE users (
  user_id   INTEGER PRIMARY KEY,
  name      TEXT NOT NULL CHECK (length(trim(name)) > 0),
  username  TEXT NOT NULL COLLATE NOCASE UNIQUE
            CHECK (username = trim(username) AND length(username) > 0),
  role      TEXT NOT NULL CHECK (role IN
            ('CUSTOMER', 'KITCHEN_STAFF', 'CASHIER', 'MANAGER', 'ADMINISTRATOR')),

  -- target of the subtype foreign keys below
  UNIQUE (user_id, role)
);

-- customer account details; the (user_id, role) foreign key means a customer
-- row can only belong to a user whose role is CUSTOMER
CREATE TABLE customers (
  user_id               INTEGER PRIMARY KEY,
  role                  TEXT NOT NULL DEFAULT 'CUSTOMER' CHECK (role = 'CUSTOMER'),
  loyalty_number        TEXT NOT NULL UNIQUE,
  email                 TEXT NOT NULL CHECK (length(trim(email)) > 0),
  home_address          TEXT NOT NULL CHECK (length(trim(home_address)) > 0),
  loyalty_points        INTEGER NOT NULL DEFAULT 0 CHECK (loyalty_points >= 0),
  account_credit_cents  INTEGER NOT NULL DEFAULT 0 CHECK (account_credit_cents >= 0),

  FOREIGN KEY (user_id, role) REFERENCES users (user_id, role)
    ON DELETE CASCADE ON UPDATE CASCADE
);

-- kitchen staff, cashiers, managers and administrators; the subclasses add no
-- fields of their own, so users.role is enough to tell them apart
CREATE TABLE staff (
  user_id   INTEGER PRIMARY KEY,
  role      TEXT NOT NULL CHECK (role IN
            ('KITCHEN_STAFF', 'CASHIER', 'MANAGER', 'ADMINISTRATOR')),
  staff_id  TEXT NOT NULL COLLATE NOCASE UNIQUE
            CHECK (staff_id = trim(staff_id) AND length(staff_id) > 0),

  FOREIGN KEY (user_id, role) REFERENCES users (user_id, role)
    ON DELETE CASCADE ON UPDATE CASCADE
);

CREATE TABLE menu_items (
  menu_item_id  INTEGER PRIMARY KEY,
  name          TEXT NOT NULL UNIQUE CHECK (length(trim(name)) > 0),
  category      TEXT NOT NULL CHECK (category IN
                ('SANDWICH', 'HOT_BEVERAGE', 'COLD_BEVERAGE')),
  price_cents   INTEGER NOT NULL CHECK (price_cents > 0)
);

CREATE TABLE ingredients (
  ingredient_id  INTEGER PRIMARY KEY,
  name           TEXT NOT NULL UNIQUE CHECK (length(trim(name)) > 0)
);

-- IngredientRequirement; sort_order keeps the recipe order shown in order details
CREATE TABLE menu_item_ingredients (
  menu_item_id   INTEGER NOT NULL
                 REFERENCES menu_items (menu_item_id) ON DELETE CASCADE,
  ingredient_id  INTEGER NOT NULL
                 REFERENCES ingredients (ingredient_id) ON DELETE RESTRICT,
  sort_order     INTEGER NOT NULL CHECK (sort_order >= 1),
  quantity       REAL NOT NULL CHECK (quantity > 0),
  unit           TEXT NOT NULL CHECK (length(trim(unit)) > 0),

  PRIMARY KEY (menu_item_id, ingredient_id),
  UNIQUE (menu_item_id, sort_order)
) WITHOUT ROWID;

-- money and points are a snapshot of PricingService at the time of the order;
-- autoincrement keeps order numbers from ever being reused.
-- a cancelled order keeps its original payment figures and records what was
-- returned: credit_refunded_cents (amount charged plus credit used) and
-- points_reversed (earned points taken back from a completed order)
CREATE TABLE orders (
  order_number               INTEGER PRIMARY KEY AUTOINCREMENT,
  customer_user_id           INTEGER NOT NULL
                             REFERENCES customers (user_id) ON DELETE RESTRICT,
  placed_at                  TEXT NOT NULL CHECK (placed_at GLOB
    '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]'),
  subtotal_cents             INTEGER NOT NULL CHECK (subtotal_cents > 0),
  tax_cents                  INTEGER NOT NULL CHECK (tax_cents >= 0),
  total_cents                INTEGER NOT NULL,
  loyalty_points_used        INTEGER NOT NULL DEFAULT 0 CHECK (loyalty_points_used >= 0),
  account_credit_used_cents  INTEGER NOT NULL DEFAULT 0 CHECK (account_credit_used_cents >= 0),
  amount_charged_cents       INTEGER NOT NULL CHECK (amount_charged_cents >= 0),
  loyalty_points_earned      INTEGER NOT NULL DEFAULT 0 CHECK (loyalty_points_earned >= 0),
  is_paid                    INTEGER NOT NULL DEFAULT 1 CHECK (is_paid IN (0, 1)),
  status                     TEXT NOT NULL CHECK (status IN
                             ('IN_PROGRESS', 'COMPLETED', 'PICKED_UP', 'CANCELLED')),
  source                     TEXT NOT NULL CHECK (source IN ('ONLINE', 'IN_PERSON')),
  cancelled_at               TEXT CHECK (cancelled_at GLOB
    '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]'),
  credit_refunded_cents      INTEGER NOT NULL DEFAULT 0 CHECK (credit_refunded_cents >= 0),
  points_reversed            INTEGER NOT NULL DEFAULT 0 CHECK (points_reversed >= 0),
  -- set when the cashier marks the order picked up; empty for older history
  picked_up_at               TEXT CHECK (picked_up_at GLOB
    '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]'),

  CHECK (total_cents = subtotal_cents + tax_cents),
  CHECK (account_credit_used_cents + amount_charged_cents <= total_cents),
  CHECK ((status = 'CANCELLED') = (cancelled_at IS NOT NULL)),
  CHECK (picked_up_at IS NULL OR status = 'PICKED_UP')
);

-- unit_price_cents is copied from the menu when the order is placed so later
-- price changes never alter historical orders
CREATE TABLE order_items (
  order_item_id     INTEGER PRIMARY KEY,
  order_number      INTEGER NOT NULL
                    REFERENCES orders (order_number) ON DELETE CASCADE,
  menu_item_id      INTEGER NOT NULL
                    REFERENCES menu_items (menu_item_id) ON DELETE RESTRICT,
  quantity          INTEGER NOT NULL CHECK (quantity > 0),
  unit_price_cents  INTEGER NOT NULL CHECK (unit_price_cents > 0)
);

-- OrderQueue: in-progress orders waiting for the kitchen, first in first out
CREATE TABLE order_queue (
  queue_position  INTEGER PRIMARY KEY AUTOINCREMENT,
  order_number    INTEGER NOT NULL UNIQUE
                  REFERENCES orders (order_number) ON DELETE CASCADE
);

-- PickupQueue: completed orders waiting for the customer to collect them
CREATE TABLE pickup_queue (
  queue_position  INTEGER PRIMARY KEY AUTOINCREMENT,
  order_number    INTEGER NOT NULL UNIQUE
                  REFERENCES orders (order_number) ON DELETE CASCADE
);

-- only an in-progress order may join the kitchen queue
CREATE TRIGGER order_queue_in_progress_only
BEFORE INSERT ON order_queue
WHEN (SELECT status FROM orders WHERE order_number = NEW.order_number) IS NOT 'IN_PROGRESS'
BEGIN
  SELECT RAISE(ABORT, 'only in-progress orders can join the kitchen queue');
END;

-- only a completed order may join the pickup queue
CREATE TRIGGER pickup_queue_completed_only
BEFORE INSERT ON pickup_queue
WHEN (SELECT status FROM orders WHERE order_number = NEW.order_number) IS NOT 'COMPLETED'
BEGIN
  SELECT RAISE(ABORT, 'only completed orders can join the pickup queue');
END;

-- a customer may have only one current (in progress or completed) order
CREATE UNIQUE INDEX ux_orders_one_current_per_customer
  ON orders (customer_user_id) WHERE status IN ('IN_PROGRESS', 'COMPLETED');

CREATE INDEX ix_orders_customer_placed
  ON orders (customer_user_id, placed_at DESC, order_number DESC);
CREATE INDEX ix_order_items_order ON order_items (order_number);
CREATE INDEX ix_order_items_menu_item ON order_items (menu_item_id);
CREATE INDEX ix_menu_item_ingredients_ingredient ON menu_item_ingredients (ingredient_id);
CREATE INDEX ix_menu_items_category ON menu_items (category, menu_item_id);
CREATE INDEX ix_users_name_nocase ON users (name COLLATE NOCASE);
