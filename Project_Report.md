# PROJECT REPORT
## Inventory and Stock Management System

### 1. Introduction
The Inventory and Stock Management System is a menu-driven C++ application designed to maintain product records and monitor stock movement. It helps a user add, update, delete, search and sort products, identify low-stock items, and calculate the total value of available inventory.

### 2. Objectives
- Maintain item details such as ID, name, category, price, quantity and minimum stock level.
- Record stock additions and removals.
- Search products using searching algorithms.
- Generate low-stock alerts.
- Sort products using Bubble Sort.
- Prepare a summary report of inventory.
- Preserve records between program runs using file handling.

### 3. Software Requirements
- Language: C++
- Standard: C++17
- Compiler: GCC / MinGW g++
- IDE: VS Code, Code::Blocks or any C++ IDE
- Interface: Console

### 4. Data Structure
The program defines an `Item` structure containing:
- `id`: unique product identifier
- `name`: product name
- `category`: product category
- `price`: unit price
- `quantity`: available units
- `minStock`: low-stock threshold

A `vector<Item>` stores the records and can grow or shrink dynamically.

### 5. Module Description
#### Module 1: Item Addition and Update
Allows adding a new product, updating its descriptive details and minimum stock level, deleting a product, and displaying all records. Duplicate IDs are rejected.

#### Module 2: Stock In / Stock Out
Stock In increases the available quantity. Stock Out decreases it only when sufficient stock is available. The program rejects zero or negative transaction quantities and prevents stock from becoming negative.

#### Module 3: Search and Low-Stock Alert
Linear search locates an ID by checking records one by one. Name search performs a case-insensitive partial match. Binary search first sorts a temporary copy by ID and then searches the sorted copy. The low-stock module flags items where quantity is less than or equal to the minimum stock level.

#### Module 4: Sorting and Inventory Report
Bubble Sort arranges a temporary copy by name, price or quantity in ascending order. The report displays the number of distinct products, total stock units and total inventory value.

### 6. File Handling
At startup, the program reads `inventory.txt`. After a successful add, update, delete or stock transaction, it saves the current records. Each line uses pipe-separated fields:
`id|name|category|price|quantity|minStock`

### 7. Algorithms and Time Complexity
Let n be the number of products.

| Operation | Time complexity | Explanation |
|---|---:|---|
| Find item by ID | O(n) | Linear scan |
| Add item | O(n) | Duplicate-ID check, then vector append |
| Update item | O(n) | Find item, then update fields |
| Delete item | O(n) | Find item and erase from vector |
| Stock In / Out | O(n) | Find item, then update quantity |
| Linear search | O(n) | Checks records sequentially |
| Binary search | O(log n) after sorting | Temporary sort costs O(n log n) |
| Bubble Sort | O(n²) worst case | Adjacent comparisons and swaps |
| Low-stock alert | O(n) | Checks every product |
| Inventory report | O(n) | Calculates totals in one traversal |

### 8. Test Cases
1. Add a product with a new positive ID: should be accepted.
2. Add another product with the same ID: should be rejected.
3. Update an existing product: details should change and quantity should remain unchanged.
4. Stock In with a positive amount: quantity should increase.
5. Stock Out within available quantity: quantity should decrease.
6. Stock Out beyond available quantity: transaction should be rejected.
7. Search for an existing and a missing ID: correct result should be displayed.
8. Set quantity at or below minimum stock: low-stock alert should display the item.
9. Sort by price: items should appear in ascending price order.
10. Exit and reopen: saved inventory should load again.

### 9. Limitations
- This is a single-user console application.
- It does not maintain a separate transaction history.
- Data is stored in a plain text file and is not encrypted.
- Binary search sorts a temporary copy each time it is run.

### 10. Future Scope
- Add a stack to undo the most recent stock transaction.
- Maintain a transaction history with date and time.
- Add user login and role-based access.
- Use a database such as SQLite or MySQL.
- Develop a graphical user interface.

### 11. Conclusion
The project demonstrates practical use of C++ structures, vectors, searching, sorting, functions and file handling. It provides a basic but functional system for managing product information and stock levels while illustrating the role of DSA in a real-world inventory application.
