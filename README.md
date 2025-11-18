# ECLAT Algorithm -- C++ Implementation

This project provides a complete implementation of the **ECLAT
(Equivalence Class Transformation)** algorithm in C++.\
The program reads a dataset from a CSV file, converts it from horizontal
format to vertical format, generates **frequent itemsets**, and produces
**association rules** based on minimum support and minimum confidence.

## 📌 Features

-   Reads transactional data from `data.csv`
-   Converts horizontal dataset → vertical dataset
-   Generates:
    -   Frequent 1-itemsets
    -   Frequent k-itemsets (k ≥ 2)
-   Creates association rules from all frequent itemsets
-   Outputs:
    -   Support
    -   Confidence
    -   Lift
    -   Whether the rule is **Strong** or **Not Strong**

## 📁 Project Structure

    Source.cpp
    data.csv
    README.md

## 📥 Input File Format (`data.csv`)

Your CSV must be in this format:

    TID, Items
    1, A,B,C
    2, A,C
    3, B,C
    4, A,B

### Notes:

-   `TID` must be an integer.
-   Items must be **single characters** (e.g., A, B, C).
-   Items must be comma-separated.

## ▶️ How to Compile and Run

### **1. Compile**

``` bash
g++ Source.cpp -o eclat
```

### **2. Run**

``` bash
./eclat
```

### **3. Enter parameters**

Example:

    Enter the minimum support count : 3
    Enter the minimum confidence : 0.8

## 🔄 Program Workflow

### **1. Read horizontal data**

Reads `TID → [Items]`.

### **2. Convert to vertical data**

The program transforms the dataset into:

    Item → {Transaction IDs}

### **3. Generate frequent itemsets**

Using ECLAT: - Computes intersections of transaction ID sets -
Eliminates itemsets with support \< min_support - Recursively merges
itemsets to build k-itemsets

### **4. Generate association rules**

For each frequent itemset X ∪ Y: - Creates rules:\
`X  ⇒  Y` - Calculates:\
- Support\
- Confidence\
- Lift\
- Labels rule as **\[Strong\]** if confidence ≥ min_confidence

## 🧮 Example Output (Simplified)

    Vertical Data Set:
    A -> 1 2 4
    B -> 1 3 4
    C -> 1 2 3

    2 - Frequent Item Sets:
    {A C} -> 1 2
    {B C} -> 1 3

    ================================= ASSOCIATION RULES =================================
    [Strong] { A } ==> { C } | Support = 0.50  Confidence = 0.75  Lift = 1.20

## ⚙️ Requirements

-   C++11 or higher
-   `data.csv` in the same directory
-   Items must be single characters

## 📌 Notes

-   Minimum support is a **count**, not a percentage.
-   Minimum confidence is a **decimal** (e.g., 0.7).
-   The program stores all frequent itemsets globally to generate rules
    at the end.
