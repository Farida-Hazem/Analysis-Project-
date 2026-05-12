/*
=========================================================
Warehouse Worker Assignment Dataset - C++ Starter Code V3
=========================================================

This program:
1. Reads workers from workers.csv
2. Reads orders from orders.csv
3. Reads order items from order_items.csv
4. Groups items by order
5. Checks which workers are compatible with each order
6. Displays all order information

---------------------------------------------------------
IMPORTANT CONCEPT:
---------------------------------------------------------
Each order can contain MULTIPLE item types.

Example:
Order O04 may contain:
- 1 dining table
- 6 dining chairs
- 1 display cabinet

This simulates realistic warehouse orders.
*/

#include <iostream>     // Used for cout and endl
#include <fstream>      // Used for file handling
#include <sstream>      // Used for stringstream
#include <vector>       // Used for dynamic arrays
#include <string>       // Used for strings
#include <map>          // Used for grouping items by order

using namespace std;

/*
=========================================================
WORKER STRUCTURE
=========================================================

Represents one warehouse worker and their capabilities.
*/
struct Worker {

    // Worker ID (example: W01)
    string id;

    // Worker name
    string name;

    // Full-time / Part-time / Temporary
    string contractType;

    // Maximum regular work hours per day
    int regularHoursPerDay;

    // Maximum overtime allowed
    int maxOvertimeHoursPerDay;

    // Worker speed multiplier
    // Higher = more efficient
    double efficiencyRate;

    // Cost per hour for this worker
    double hourlyCost;

    /*
    Skills
    1 = worker has the skill
    0 = worker does not have the skill
    */
    bool heavyItemLifting;
    bool packing;
    bool qualityInspection;
    bool labelingBeforeDelivery;
};

/*
=========================================================
ORDER STRUCTURE
=========================================================

Represents one customer order.
*/
struct Order {

    // Order ID (example: O01)
    string id;

    // Order name/description
    string name;

    // Low / Medium / High
    string complexity;

    // Number of workers needed
    int requiredWorkers;

    // Days remaining before shipment
    int deadlineDaysLeft;

    // Higher number = more important order
    int priority;

    // Total number of items in the order
    int totalItemQuantity;

    // Total estimated work hours
    double estimatedTotalProcessingTimeHours;

    /*
    Skills required to complete this order
    */
    bool requiresHeavyItemLifting;
    bool requiresPacking;
    bool requiresQualityInspection;
    bool requiresLabelingBeforeDelivery;

    // Used for testing different scenarios
    string testCaseLabel;
};

/*
=========================================================
ORDER ITEM STRUCTURE
=========================================================

Represents ONE ITEM TYPE inside an order.

Example:
Order O04 may have:
- dining table
- dining chairs
- cabinet

Each row in order_items.csv becomes one OrderItem.
*/
struct OrderItem {

    // Which order this item belongs to
    string orderId;

    // Item name
    string itemName;

    // Quantity of this item
    int itemQuantity;

    // Time needed per item
    double processingTimePerItemHours;

    /*
    Skills needed for this item
    */
    bool requiresHeavyItemLifting;
    bool requiresPacking;
    bool requiresQualityInspection;
    bool requiresLabelingBeforeDelivery;
};

/*
=========================================================
FUNCTION: splitCSVLine
=========================================================

Purpose:
Takes one CSV row and splits it into columns.

Example:
Input:
"W01,Ahmed,Full-time"

Output vector:
[W01]
[Ahmed]
[Full-time]
*/
vector<string> splitCSVLine(const string& line) {

    vector<string> result;

    string item;

    // Convert string into stream for splitting
    stringstream ss(line);

    // Split by comma
    while (getline(ss, item, ',')) {
        result.push_back(item);
    }

    return result;
}

/*
=========================================================
FUNCTION: toBool
=========================================================

Converts CSV values into boolean.

"1" -> true
Anything else -> false
*/
bool toBool(const string& value) {
    return value == "1";
}

/*
=========================================================
FUNCTION: readWorkers
=========================================================

Reads workers.csv and stores all workers
inside a vector.
*/
vector<Worker> readWorkers(const string& filename) {

    vector<Worker> workers;

    ifstream file(filename);

    string line;

    // Check if file opened successfully
    if (!file.is_open()) {

        cout << "Error: Could not open "
             << filename << endl;

        return workers;
    }

    // Skip CSV header row
    getline(file, line);

    // Read file line by line
    while (getline(file, line)) {

        // Split line into columns
        vector<string> c = splitCSVLine(line);

        Worker w;

        // Assign CSV columns into structure fields
        w.id = c[0];
        w.name = c[1];
        w.contractType = c[2];

        w.regularHoursPerDay = stoi(c[3]);
        w.maxOvertimeHoursPerDay = stoi(c[4]);

        w.efficiencyRate = stod(c[5]);
        w.hourlyCost = stod(c[6]);

        w.heavyItemLifting = toBool(c[7]);
        w.packing = toBool(c[8]);
        w.qualityInspection = toBool(c[9]);
        w.labelingBeforeDelivery = toBool(c[10]);

        // Add worker to vector
        workers.push_back(w);
    }

    return workers;
}

/*
=========================================================
FUNCTION: readOrders
=========================================================

Reads orders.csv and stores all orders.
*/
vector<Order> readOrders(const string& filename) {

    vector<Order> orders;

    ifstream file(filename);

    string line;

    if (!file.is_open()) {

        cout << "Error: Could not open "
             << filename << endl;

        return orders;
    }

    // Skip header row
    getline(file, line);

    while (getline(file, line)) {

        vector<string> c = splitCSVLine(line);

        Order o;

        // Store CSV data into order structure
        o.id = c[0];
        o.name = c[1];
        o.complexity = c[2];

        o.requiredWorkers = stoi(c[3]);
        o.deadlineDaysLeft = stoi(c[4]);
        o.priority = stoi(c[5]);

        o.totalItemQuantity = stoi(c[6]);

        o.estimatedTotalProcessingTimeHours =
            stod(c[7]);

        o.requiresHeavyItemLifting =
            toBool(c[8]);

        o.requiresPacking =
            toBool(c[9]);

        o.requiresQualityInspection =
            toBool(c[10]);

        o.requiresLabelingBeforeDelivery =
            toBool(c[11]);

        o.testCaseLabel = c[12];

        orders.push_back(o);
    }

    return orders;
}

/*
=========================================================
FUNCTION: readOrderItems
=========================================================

Reads order_items.csv.

Each row represents ONE ITEM TYPE
inside an order.
*/
vector<OrderItem> readOrderItems(
    const string& filename) {

    vector<OrderItem> items;

    ifstream file(filename);

    string line;

    if (!file.is_open()) {

        cout << "Error: Could not open "
             << filename << endl;

        return items;
    }

    // Skip header
    getline(file, line);

    while (getline(file, line)) {

        vector<string> c = splitCSVLine(line);

        OrderItem item;

        item.orderId = c[0];
        item.itemName = c[1];

        item.itemQuantity = stoi(c[2]);

        item.processingTimePerItemHours =
            stod(c[3]);

        item.requiresHeavyItemLifting =
            toBool(c[4]);

        item.requiresPacking =
            toBool(c[5]);

        item.requiresQualityInspection =
            toBool(c[6]);

        item.requiresLabelingBeforeDelivery =
            toBool(c[7]);

        items.push_back(item);
    }

    return items;
}

/*
=========================================================
FUNCTION: workerCanDoOrder
=========================================================

Checks if a worker satisfies ALL required
skills for an order.

Returns:
true  -> worker is compatible
false -> worker cannot do the order
*/
bool workerCanDoOrder(
    const Worker& w,
    const Order& o) {

    // If order needs heavy lifting
    // but worker does NOT have the skill
    if (o.requiresHeavyItemLifting &&
        !w.heavyItemLifting)
        return false;

    // Packing check
    if (o.requiresPacking &&
        !w.packing)
        return false;

    // Quality inspection check
    if (o.requiresQualityInspection &&
        !w.qualityInspection)
        return false;

    // Labeling check
    if (o.requiresLabelingBeforeDelivery &&
        !w.labelingBeforeDelivery)
        return false;

    // Worker passed all checks
    return true;
}

/*
=========================================================
MAIN FUNCTION
=========================================================
*/
int main() {

    /*
    -----------------------------------------------------
    READ DATA FILES
    -----------------------------------------------------
    */

    vector<Worker> workers =
        readWorkers("workers.csv");

    vector<Order> orders =
        readOrders("orders.csv");

    vector<OrderItem> orderItems =
        readOrderItems("order_items.csv");

    /*
    -----------------------------------------------------
    GROUP ITEMS BY ORDER
    -----------------------------------------------------

    Example:
    itemsByOrder["O04"]
    will contain ALL items belonging to O04.
    */

    map<string, vector<OrderItem>> itemsByOrder;

    for (const OrderItem& item : orderItems) {

        itemsByOrder[item.orderId]
            .push_back(item);
    }

    /*
    -----------------------------------------------------
    DISPLAY BASIC DATA COUNTS
    -----------------------------------------------------
    */

    cout << "Workers loaded: "
         << workers.size() << endl;

    cout << "Orders loaded: "
         << orders.size() << endl;

    cout << "Order item rows loaded: "
         << orderItems.size() << endl;

    cout << "----------------------------------------"
         << endl;

    /*
    -----------------------------------------------------
    LOOP THROUGH ALL ORDERS
    -----------------------------------------------------
    */

    for (const Order& order : orders) {

        // Print order info
        cout << order.id
             << " - "
             << order.name << endl;

        cout << "Complexity: "
             << order.complexity << endl;

        cout << "Required workers: "
             << order.requiredWorkers << endl;

        cout << "Deadline days left: "
             << order.deadlineDaysLeft << endl;

        cout << "Total item quantity: "
             << order.totalItemQuantity << endl;

        cout << "Estimated total processing time: "
             << order.estimatedTotalProcessingTimeHours
             << " hours" << endl;

        /*
        -------------------------------------------------
        PRINT ITEMS INSIDE THE ORDER
        -------------------------------------------------
        */

        cout << "Items:" << endl;

        for (const OrderItem& item :
             itemsByOrder[order.id]) {

            cout << "  - "
                 << item.itemQuantity
                 << " x "
                 << item.itemName
                 << " ("
                 << item.processingTimePerItemHours
                 << " hrs/item)"
                 << endl;
        }

        /*
        -------------------------------------------------
        FIND COMPATIBLE WORKERS
        -------------------------------------------------
        */

        cout << "Compatible workers: ";

        int compatibleCount = 0;

        for (const Worker& worker : workers) {

            // Check if worker can do the order
            if (workerCanDoOrder(worker, order)) {

                cout << worker.id << " ";

                compatibleCount++;
            }
        }

        // If no compatible workers found
        if (compatibleCount == 0) {
            cout << "None";
        }

        cout << endl;

        /*
        -------------------------------------------------
        DISPLAY TEST CASE LABEL
        -------------------------------------------------
        */

        cout << "Test case label: "
             << order.testCaseLabel << endl;

        cout << "----------------------------------------"
             << endl;
    }

    return 0;
}
