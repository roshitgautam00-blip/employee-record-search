Employee Record Searching System (C)

A menu-driven Employee Record Management and Searching System developed using the C programming language. This project uses a Binary Search Tree (BST) and Binary Search Algorithm to efficiently store, search, delete, and manage employee records.

📌 Project Overview

The Employee Record Searching System is designed to manage employee information such as Employee ID, Name, Department, and Salary.

It demonstrates the practical implementation of Data Structures and Algorithms, including Binary Search Trees, Binary Search, Tree Traversal, and File Handling in C.

Employee records are stored in a text file (employees.txt) so that data can be preserved between program executions.

✨ Features
Add Employee: Add new employee records with unique Employee IDs.
Search by ID (BST): Find employees using Binary Search Tree searching.
Search by ID (Binary Search): Search employee records using Binary Search on a sorted array.
Search by Name: Search employees using full or partial names (case-insensitive).
Delete Employee: Remove employee records using BST deletion.
Display All Employees: Display all employee records sorted by Employee ID.
Show Statistics: Display the total number of employees and the height of the BST.
File Handling: Save and load employee records using employees.txt.
Duplicate ID Prevention: Prevents adding employees with an existing ID.
Input Validation: Handles invalid numeric input.
🛠️ Technologies Used
C Programming Language
Data Structures
Binary Search Tree (BST)
Binary Search Algorithm
File Handling
Dynamic Memory Allocation
Standard C Libraries
📂 Project Structure
text
Employee-Record-Search/
│
├── main.c              # Main C source code
├── employees.txt       # Employee data storage (created automatically)
└── README.md           # Project documentation

⚙️ Requirements

To run this project, you need:

GCC Compiler
Terminal / Command Prompt
Windows, Linux, or macOS
🚀 How to Run
1. Clone the Repository
bash
git clone https://github.com/roshitgautam00-blip/employee-record-search.git

2. Navigate to the Project Directory
bash
cd employee-record-search

3. Compile the Program
bash
gcc main.c -o employee

4. Run the Program

Windows:

bash
employee.exe


Linux / macOS:

bash
./employee

📋 Main Menu

When you run the program, the following menu appears:

text
=====================================
   EMPLOYEE RECORD SEARCHING SYSTEM
   (BST + Binary Search)
=====================================

---------------- MENU ----------------
 1. Add Employee
 2. Search by ID (BST)
 3. Search by ID (Binary Search on sorted array)
 4. Search by Name
 5. Delete Employee
 6. Display All (sorted by ID)
 7. Show Statistics
 8. Save to File
 0. Exit

Enter your choice:

🧠 Data Structures and Algorithms
1. Binary Search Tree (BST)

The Binary Search Tree is used to store employee records based on their unique Employee IDs.

Left subtree contains smaller IDs.
Right subtree contains larger IDs.
Duplicate Employee IDs are not allowed.

Average Time Complexity:

Insertion: O(log n)
Searching: O(log n)
Deletion: O(log n)

Worst Case Time Complexity: O(n) when the tree becomes skewed.

2. Binary Search

The BST records are converted into a sorted array using inorder traversal. Binary Search is then performed on this sorted array to find an employee by ID.

Time Complexity: O(log n) for searching.

3. Searching by Name

Employee names are searched using tree traversal and case-insensitive string matching.

Time Complexity: O(n)

4. File Handling

Employee information is stored in employees.txt using file operations.

fopen() – Opens the file.
fprintf() – Writes employee records.
fgets() – Reads records.
fclose() – Closes the file.
📊 Time Complexity Analysis
Operation	Average Time Complexity	Worst Case
Insert Employee (BST)	O(log n)	O(n)
Search by ID (BST)	O(log n)	O(n)
Delete Employee (BST)	O(log n)	O(n)
Search by ID (Binary Search)	O(log n)	O(log n)
Search by Name	O(n)	O(n)
Display All Employees	O(n)	O(n)
Count Employees	O(n)	O(n)

Note: Binary Search requires O(n) time to convert the BST into a sorted array before searching.

💾 Data Storage Format

Employee records are stored in employees.txt in the following format:

text
101|Rahul Sharma|IT|45000.00
102|Priya Singh|HR|38000.00
103|Amit Kumar|Finance|50000.00


Each record contains:

Employee ID
Employee Name
Department
Salary
🎯 Learning Outcomes

Through this project, I learned:

Implementation of Binary Search Trees.
Insertion, searching, and deletion in BST.
Implementation of Binary Search.
Tree traversal techniques (Inorder Traversal).
Dynamic memory allocation using malloc() and free().
File handling in C.
Time complexity analysis of searching algorithms.
Managing employee records using data structures.
🔮 Future Improvements
Update existing employee records.
Search employees by department.
Sort employees by salary.
Implement a graphical user interface.
Add password-based authentication.
Improve input validation and file error handling.
👨‍💻 Author

Roshit Gautam

GitHub: @roshitgautam00-blip

📜 License

This project is open-source and available for educational purposes.