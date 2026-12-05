-- default system data from deliverable 1
--
-- not run by the app. build_default_db.sh runs schema.sql and then this file to
-- create the pre-populated database file shipped with the program.

-- users in deliverable 1 order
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

-- balances are consistent with the order history below: every customer starts
-- with 30 points and 500 cents of credit, then each order's redemptions, earned
-- points and (for order 2) cancellation refund apply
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
-- PricingService with the requests deliverable 1 made. orders are placed at
-- 12:00, one customer per day, five days apart (2026-11-01 to 2026-11-25).
-- order 2 was cancelled five minutes after it was placed: the 778 charged and
-- the 100 credit used came back as 878 credit, and the 1 point used was restored
-- the picked-up default orders have example pickup times ten minutes after placement
INSERT INTO orders
  (order_number, customer_user_id, placed_at,
   subtotal_cents, tax_cents, total_cents,
   loyalty_points_used, account_credit_used_cents, amount_charged_cents,
   loyalty_points_earned, is_paid, status, source,
   cancelled_at, credit_refunded_cents, points_reversed, picked_up_at)
VALUES
  ( 1, 1, '2026-11-01:12:00',  750, 113, 863, 0,   0, 863, 2, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-01:12:10'),
  ( 2, 1, '2026-11-06:12:00',  850, 128, 978, 1, 100, 778, 0, 1, 'CANCELLED', 'ONLINE', '2026-11-06:12:05', 878, 0, NULL),
  ( 3, 1, '2026-11-11:12:00', 800, 120, 920, 1,   0, 820, 0, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-11:12:10'),
  ( 4, 1, '2026-11-16:12:00', 350,  53, 403, 0, 100, 303, 1, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-16:12:10'),
  ( 5, 1, '2026-11-21:12:00', 300,  45, 345, 0,   0, 345, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-21:12:10'),
  ( 6, 2, '2026-11-02:12:00',  850, 128, 978, 0,   0, 978, 3, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-02:12:10'),
  ( 7, 2, '2026-11-07:12:00',  800, 120, 920, 1, 100, 720, 0, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-07:12:10'),
  ( 8, 2, '2026-11-12:12:00', 350,  53, 403, 1,   0, 303, 0, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-12:12:10'),
  ( 9, 2, '2026-11-17:12:00', 300,  45, 345, 0, 100, 245, 0, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-17:12:10'),
  (10, 2, '2026-11-22:12:00', 425,  64, 489, 0,   0, 489, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-22:12:10'),
  (11, 3, '2026-11-03:12:00',  800, 120, 920, 0,   0, 920, 3, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-03:12:10'),
  (12, 3, '2026-11-08:12:00',  350,  53, 403, 1, 100, 203, 0, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-08:12:10'),
  (13, 3, '2026-11-13:12:00', 300,  45, 345, 1,   0, 245, 0, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-13:12:10'),
  (14, 3, '2026-11-18:12:00', 425,  64, 489, 0, 100, 389, 1, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-18:12:10'),
  (15, 3, '2026-11-23:12:00', 500,  75, 575, 0,   0, 575, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-23:12:10'),
  (16, 4, '2026-11-04:12:00',  350,  53, 403, 0,   0, 403, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-04:12:10'),
  (17, 4, '2026-11-09:12:00',  300,  45, 345, 1, 100, 145, 0, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-09:12:10'),
  (18, 4, '2026-11-14:12:00', 425,  64, 489, 1,   0, 389, 0, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-14:12:10'),
  (19, 4, '2026-11-19:12:00', 500,  75, 575, 0, 100, 475, 1, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-19:12:10'),
  (20, 4, '2026-11-24:12:00', 475,  71, 546, 0,   0, 546, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-24:12:10'),
  (21, 5, '2026-11-05:12:00',  300,  45, 345, 0,   0, 345, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-05:12:10'),
  (22, 5, '2026-11-10:12:00',  425,  64, 489, 1, 100, 289, 0, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-10:12:10'),
  (23, 5, '2026-11-15:12:00', 500,  75, 575, 1,   0, 475, 0, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-15:12:10'),
  (24, 5, '2026-11-20:12:00', 475,  71, 546, 0, 100, 446, 1, 1, 'PICKED_UP', 'IN_PERSON', NULL, 0, 0, '2026-11-20:12:10'),
  (25, 5, '2026-11-25:12:00', 450,  68, 518, 0,   0, 518, 1, 1, 'PICKED_UP', 'ONLINE', NULL, 0, 0, '2026-11-25:12:10');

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
