Warehouse Worker Assignment Dataset - Version 3

This version supports orders with multiple item types and item quantities.

Files included:
1. workers.csv
   Worker information and certified skills in the same file.

2. orders.csv
   One row per customer order.
   Includes order-level deadline, priority, required workers, total item quantity,
   estimated total processing time, skill requirements, and test case label.

3. order_items.csv
   Multiple rows per order.
   Each row represents one item type inside an order, including quantity and
   processing time per item.

4. warehouse_assignment.cpp
   Starter C++ code that reads all three CSV files and prints:
   - Orders
   - Items inside each order
   - Compatible workers for each order

Important fields:
- deadline_days_left: number of days left before the order must be sent for delivery.
- total_item_quantity: total number of physical items inside the order.
- estimated_total_processing_time_hours: overall estimated processing time for the order.
- item_quantity: quantity of a specific item type inside an order.
- processing_time_per_item_hours: estimated packing/handling time for each item unit.
- test_case_label: replaces a separate test_cases.csv file.

Skills:
- Heavy item lifting
- Packing
- Quality inspection
- Labeling before delivery
