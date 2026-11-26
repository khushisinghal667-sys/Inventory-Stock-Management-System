# Inventory and Stock Management System (C++)

## Project details
- Language: C++ (C++17)
- Interface: Console-based
- Level: Moderate
- Main storage: `vector<Item>`
- Persistence: `inventory.txt` (created automatically in the working directory)

## Modules
1. Item addition, update, deletion and display
2. Stock In and Stock Out
3. Linear search, name search, binary search and low-stock alerts
4. Bubble sort by name, price or quantity; inventory report

## DSA concepts
- `struct Item`: groups product attributes.
- `vector<Item>`: dynamically stores product records.
- Linear search: finds an ID by scanning the vector.
- Binary search: searches an ID after sorting a temporary copy by ID.
- Bubble sort: sorts a temporary inventory copy.
- File handling: loads and saves records in `inventory.txt`.

## Compile and run

### Windows (MinGW / g++)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic inventory.cpp -o inventory.exe
inventory.exe
```

### Linux / macOS
```bash
g++ -std=c++17 -Wall -Wextra -pedantic inventory.cpp -o inventory
./inventory
```

Keep `inventory.txt` in the same working directory as the executable. If it does not exist, the program starts with an empty inventory and creates the file when data is saved.

## Data format
Each line in `inventory.txt` stores:
`id|name|category|price|quantity|minimum_stock`

Do not use the `|` character in item names or categories.

## Notes
- Item IDs must be unique and positive.
- Price, quantity and minimum stock cannot be negative.
- Stock Out cannot exceed available quantity.
- Update changes item details and minimum stock but preserves current quantity.
- Sorting and binary search operate on temporary copies, so the original inventory order is not changed.
