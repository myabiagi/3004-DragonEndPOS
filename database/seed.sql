-- default data, matching model/defaultDataLoader.cpp
--
-- runs once, in the same transaction as schema.sql, when the database is created.
-- keep this file in step with DefaultDataLoader until the app reads from the database.

-- users in the loader's insertion order
INSERT INTO users (user_id, name, username, role) VALUES
  ( 1, 'Mya Biagi',          'mya.biagi',          'CUSTOMER'),
  ( 2, 'Finnick Stormrider', 'finnick.stormrider', 'CUSTOMER'),
  ( 3, 'Mira Willowstep',    'mira.willowstep',    'CUSTOMER'),
  ( 4, 'Cedric Ashborne',    'cedric.ashborne',    'CUSTOMER'),
  ( 5, 'Lyra Moonwhisper',   'lyra.moonwhisper',   'CUSTOMER'),
  ( 6, 'Simon Siju',         'simon.siju',         'KITCHEN_STAFF'),
  ( 7, 'Rowan Emberpot',     'rowan.emberpot',     'KITCHEN_STAFF'),
  ( 8, 'Ishaan Bahl',        'ishaan.bahl',        'CASHIER'),
  ( 9, 'Nora Quicktill',     'nora.quicktill',     'CASHIER'),
  (10, 'Briar Stonekettle',  'briar.stonekettle',  'MANAGER'),
  (11, 'Sage Ledgerkeep',    'sage.ledgerkeep',    'ADMINISTRATOR');

-- balances are the loader's result after replaying the order history below:
-- every customer starts with 30 points and 500 cents of credit, then each
-- order's redemptions, earned points and (for order 2) cancellation refund apply
INSERT INTO customers
  (user_id, loyalty_number, email, home_address, loyalty_points, account_credit_cents)
VALUES
  (1, '0001', 'mya.biagi@hintonville.ca',          '14 Willow Lane, Hintonville',    33, 1178),
  (2, '0002', 'finnick.stormrider@hintonville.ca', '8 Ember Court, Hintonville',     32,  300),
  (3, '0003', 'mira.willowstep@hintonville.ca',    '27 Oakbridge Road, Hintonville', 33,  300),
  (4, '0004', 'cedric.ashborne@hintonville.ca',    '3 Stonekettle Way, Hintonville', 31,  300),
  (5, '0005', 'lyra.moonwhisper@hintonville.ca',   '19 Glacier Path, Hintonville',   31,  300);

INSERT INTO staff (user_id, role, staff_id) VALUES
  ( 6, 'KITCHEN_STAFF', 'K-1001'),
  ( 7, 'KITCHEN_STAFF', 'K-1002'),
  ( 8, 'CASHIER',       'C-2001'),
  ( 9, 'CASHIER',       'C-2002'),
  (10, 'MANAGER',       'M-3001'),
  (11, 'ADMINISTRATOR', 'A-4001');

INSERT INTO ingredients (ingredient_id, name) VALUES
  ( 1, 'Sourdough Bread'),
  ( 2, 'Aged Cheddar'),
  ( 3, 'Roasted Chicken'),
  ( 4, 'Garden Vegetables'),
  ( 5, 'Spring Water'),
  ( 6, 'Dark Roast Coffee'),
  ( 7, 'Black Tea Leaves'),
  ( 8, 'Steamed Milk'),
  ( 9, 'Cocoa Powder'),
  (10, 'Fresh Lemon'),
  (11, 'Crushed Ice');

INSERT INTO menu_items (menu_item_id, name, category, price_cents) VALUES
  ( 1, 'Mount Doom Melt',         'SANDWICH',      750),
  ( 2, 'Dragonfire Chicken Club', 'SANDWICH',      850),
  ( 3, 'Verdant Trail Veggie',    'SANDWICH',      800),
  ( 4, 'Hintonville Brew',        'HOT_BEVERAGE',  350),
  ( 5, 'Sorcerer''s Chai',        'HOT_BEVERAGE',  300),
  ( 6, 'Ember Cocoa',             'HOT_BEVERAGE',  425),
  ( 7, 'Adventurer''s Latte',     'HOT_BEVERAGE',  500),
  ( 8, 'Glacier Iced Coffee',     'COLD_BEVERAGE', 475),
  ( 9, 'Sunlit Lemonade',         'COLD_BEVERAGE', 450),
  (10, 'Shadowleaf Iced Tea',     'COLD_BEVERAGE', 425);

INSERT INTO menu_item_ingredients
  (menu_item_id, ingredient_id, sort_order, quantity, unit)
VALUES
  ( 1,  1, 1,   2, 'slices'),
  ( 1,  2, 2,   2, 'slices'),
  ( 2,  1, 1,   2, 'slices'),
  ( 2,  3, 2, 100, 'g'),
  ( 3,  1, 1,   2, 'slices'),
  ( 3,  4, 2,   1, 'portion'),
  ( 4,  6, 1,  18, 'g'),
  ( 4,  5, 2, 240, 'mL'),
  ( 5,  7, 1,   1, 'bag'),
  ( 5,  5, 2, 240, 'mL'),
  ( 6,  9, 1,  20, 'g'),
  ( 6,  8, 2, 240, 'mL'),
  ( 7,  6, 1,  18, 'g'),
  ( 7,  8, 2, 200, 'mL'),
  ( 8,  6, 1,  18, 'g'),
  ( 8,  8, 2, 180, 'mL'),
  ( 8, 11, 3,   4, 'cubes'),
  ( 9, 10, 1,   1, 'whole'),
  ( 9,  5, 2, 240, 'mL'),
  ( 9, 11, 3,   4, 'cubes'),
  (10,  7, 1,   1, 'bag'),
  (10,  5, 2, 240, 'mL'),
  (10, 11, 3,   4, 'cubes');

-- five historical orders per customer, one item each. amounts come from
-- PricingService with the requests the loader makes. like the loader, dates are
-- relative to seeding time: now - 30 days + (historyIndex * 5 + customerIndex) days
INSERT INTO orders
  (order_number, customer_user_id, placed_at,
   subtotal_cents, tax_cents, total_cents,
   loyalty_points_used, account_credit_used_cents, amount_charged_cents,
   loyalty_points_earned, is_paid, status, source)
VALUES
  ( 1, 1, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+0 days'),  750, 113, 863, 0,   0, 863, 2, 1, 'PICKED_UP', 'ONLINE'),
  ( 2, 1, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+5 days'),  850, 128, 978, 1, 100, 778, 0, 1, 'CANCELLED', 'ONLINE'),
  ( 3, 1, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+10 days'), 800, 120, 920, 1,   0, 820, 0, 1, 'PICKED_UP', 'ONLINE'),
  ( 4, 1, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+15 days'), 350,  53, 403, 0, 100, 303, 1, 1, 'PICKED_UP', 'IN_PERSON'),
  ( 5, 1, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+20 days'), 300,  45, 345, 0,   0, 345, 1, 1, 'PICKED_UP', 'ONLINE'),
  ( 6, 2, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+1 days'),  850, 128, 978, 0,   0, 978, 3, 1, 'PICKED_UP', 'ONLINE'),
  ( 7, 2, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+6 days'),  800, 120, 920, 1, 100, 720, 0, 1, 'PICKED_UP', 'IN_PERSON'),
  ( 8, 2, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+11 days'), 350,  53, 403, 1,   0, 303, 0, 1, 'PICKED_UP', 'ONLINE'),
  ( 9, 2, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+16 days'), 300,  45, 345, 0, 100, 245, 0, 1, 'PICKED_UP', 'IN_PERSON'),
  (10, 2, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+21 days'), 425,  64, 489, 0,   0, 489, 1, 1, 'PICKED_UP', 'ONLINE'),
  (11, 3, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+2 days'),  800, 120, 920, 0,   0, 920, 3, 1, 'PICKED_UP', 'ONLINE'),
  (12, 3, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+7 days'),  350,  53, 403, 1, 100, 203, 0, 1, 'PICKED_UP', 'IN_PERSON'),
  (13, 3, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+12 days'), 300,  45, 345, 1,   0, 245, 0, 1, 'PICKED_UP', 'ONLINE'),
  (14, 3, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+17 days'), 425,  64, 489, 0, 100, 389, 1, 1, 'PICKED_UP', 'IN_PERSON'),
  (15, 3, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+22 days'), 500,  75, 575, 0,   0, 575, 1, 1, 'PICKED_UP', 'ONLINE'),
  (16, 4, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+3 days'),  350,  53, 403, 0,   0, 403, 1, 1, 'PICKED_UP', 'ONLINE'),
  (17, 4, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+8 days'),  300,  45, 345, 1, 100, 145, 0, 1, 'PICKED_UP', 'IN_PERSON'),
  (18, 4, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+13 days'), 425,  64, 489, 1,   0, 389, 0, 1, 'PICKED_UP', 'ONLINE'),
  (19, 4, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+18 days'), 500,  75, 575, 0, 100, 475, 1, 1, 'PICKED_UP', 'IN_PERSON'),
  (20, 4, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+23 days'), 475,  71, 546, 0,   0, 546, 1, 1, 'PICKED_UP', 'ONLINE'),
  (21, 5, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+4 days'),  300,  45, 345, 0,   0, 345, 1, 1, 'PICKED_UP', 'ONLINE'),
  (22, 5, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+9 days'),  425,  64, 489, 1, 100, 289, 0, 1, 'PICKED_UP', 'IN_PERSON'),
  (23, 5, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+14 days'), 500,  75, 575, 1,   0, 475, 0, 1, 'PICKED_UP', 'ONLINE'),
  (24, 5, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+19 days'), 475,  71, 546, 0, 100, 446, 1, 1, 'PICKED_UP', 'IN_PERSON'),
  (25, 5, strftime('%Y-%m-%dT%H:%M:%fZ', 'now', '-30 days', '+24 days'), 450,  68, 518, 0,   0, 518, 1, 1, 'PICKED_UP', 'ONLINE');

INSERT INTO order_items
  (order_item_id, order_number, menu_item_id, quantity, unit_price_cents)
VALUES
  ( 1,  1,  1, 1, 750),
  ( 2,  2,  2, 1, 850),
  ( 3,  3,  3, 1, 800),
  ( 4,  4,  4, 1, 350),
  ( 5,  5,  5, 1, 300),
  ( 6,  6,  2, 1, 850),
  ( 7,  7,  3, 1, 800),
  ( 8,  8,  4, 1, 350),
  ( 9,  9,  5, 1, 300),
  (10, 10,  6, 1, 425),
  (11, 11,  3, 1, 800),
  (12, 12,  4, 1, 350),
  (13, 13,  5, 1, 300),
  (14, 14,  6, 1, 425),
  (15, 15,  7, 1, 500),
  (16, 16,  4, 1, 350),
  (17, 17,  5, 1, 300),
  (18, 18,  6, 1, 425),
  (19, 19,  7, 1, 500),
  (20, 20,  8, 1, 475),
  (21, 21,  5, 1, 300),
  (22, 22,  6, 1, 425),
  (23, 23,  7, 1, 500),
  (24, 24,  8, 1, 475),
  (25, 25,  9, 1, 450);
