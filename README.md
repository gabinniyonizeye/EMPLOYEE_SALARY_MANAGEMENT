# Employee Salary Management System

A C-based employee salary management system that allows users to manage employee records with sorting and searching capabilities.

## Features

- **Record Management**: Add employee records (minimum 10 required)
- **Display**: View all employee records in a formatted table
- **Sorting**: 
  - Ascending order by salary (Bubble Sort)
  - Descending order by salary (Selection Sort)
- **Search**: Find employee records by ID
- **Re-sort**: Reapply the last sorting operation

## Menu Options

1. Enter Records (Minimum 10 Required)
2. Display All Records
3. Sort Records in Ascending Order (Bubble Sort)
4. Sort Records in Descending Order (Selection Sort)
5. Search for a Record by ID
6. Re-sort Records (Reapply Last Sorting Option)
7. Exit

## Compilation and Usage

### Prerequisites
- C compiler (GCC, Visual Studio, etc.)

### Compilation
```bash
gcc employee_salary_management.c -o employee_salary_management
```

### Running the Program
```bash
./employee_salary_management
```

## Data Structure

The system uses an array-based approach with the following employee structure:
- **ID**: Unique integer identifier
- **Name**: Employee name (up to 100 characters)
- **Salary**: Employee salary (double precision)

## Technical Details

- **Maximum Records**: 500 employees
- **Sorting Algorithms**: 
  - Bubble Sort for ascending order
  - Selection Sort for descending order
- **Input Validation**: Ensures unique IDs and valid salary values
- **Memory Management**: Static array allocation for simplicity

## Author

Data Structure & Algorithm Course Project