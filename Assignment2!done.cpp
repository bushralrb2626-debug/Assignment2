#include <iostream>
#include <string>
using namespace std;

class Employee {
private:
    string name;
    int id;
    double salary;
    const string companyName; //constant member
    static int empCount;//static member

public:
    // Parameterized Constructor
    Employee(string empName, int empId, double empSalary, string compName = "TechSolutions")
        : name(empName), id(empId), salary(empSalary), companyName(compName) {
        empCount++;
    }

    // Copy Constructor
    Employee(const Employee& other)
        : name(other.name), id(other.id), salary(other.salary), companyName(other.companyName) {
        empCount++;
        cout << "Copy constructor called for: " << name << endl;
    }

    // Destructor
    ~Employee() {}

    // Assignment Operator
    Employee& operator=(const Employee& other) {
        name = other.name;
        id = other.id;
        salary = other.salary;
        return *this;
    }

    // Display Employee info
    void show() const {
        cout << "Company: " << companyName << endl;
        cout << "Employee ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Salary: $" << salary << endl;
        cout << "-----------------------------" << endl;
    }

    // Getters
    string getName() const { return name; }
    int getId() const { return id; }
    double getSalary() const { return salary; }

    // Setters
    void setName(string name) { this->name = name; }
    void setId(int id) { this->id = id; }
    void setSalary(double salary) { this->salary = salary; }

    // Static function
    static void showCount() {
        cout << "Total employees in TechSolutions: " << empCount << endl;
    }
};

// Static member initialization
int Employee::empCount = 0;

// Function prototypes
void inputEmployees();
void demoDynamic();
void demoCopy();
void demoFunctions();
Employee makeEmployee();
void demoCopyDifference();
int main() {
    cout << "=== TECHSOLUTIONS EMPLOYEE MANAGEMENT SYSTEM ===" << endl;

    int choice;
    do {
        cout << "\n1. Add Employees"
            << "\n2. Dynamic Allocation Demo"
            << "\n3. Copy Constructor Demo"
            << "\n4. Function Demo"
            << "\n5. Show Employee Count"
            << "\n6. Deep vs Shallow Copy Demo"
            << "\n7.    Exit"
            << "\nEnter choice (1-7): ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: inputEmployees(); break;
        case 2: demoDynamic(); break;
        case 3: demoCopy(); break;
        case 4: demoFunctions(); break;
        case 5: Employee::showCount(); break;
        case 6: demoCopyDifference(); break;
        case 7: cout << "Thank you for using TechSolutions System!" << endl; break;
        default: cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 7);
}

// Function to input and display employees
void inputEmployees() {
    cout << "\n=== ENTER EMPLOYEE DATA ===" << endl;
    int n;
    cout << "How many employees? (1–10): ";
    cin >> n;
    cin.ignore();

    if (n < 1 || n > 10) {
        cout << "Invalid number!" << endl;
        return;
    }

    Employee* list[10];
    for (int i = 0; i < n; i++) {
        string name;
        int id;
        double salary;

        cout << "\n--- Employee " << i + 1 << " ---" << endl;
        cout << "Name: "; getline(cin, name);
        cout << "ID: "; cin >> id;
        cout << "Salary: $"; cin >> salary;
        cin.ignore();

        list[i] = new Employee(name, id, salary);
    }

    cout << "\n=== ALL EMPLOYEES ===" << endl;
    for (int i = 0; i < n; i++) {
        list[i]->show();
        delete list[i];
    }

    Employee::showCount();
}

// Demonstrate dynamic allocation
void demoDynamic() {
    cout << "\n=== DYNAMIC ALLOCATION ===" << endl;

    string name;
    int id;
    double salary;

    cout << "Name: "; getline(cin, name);
    cout << "ID: "; cin >> id;
    cout << "Salary: $"; cin >> salary;
    cin.ignore();

    Employee* emp = new Employee(name, id, salary);
    emp->show();
    delete emp;
    cout << "Dynamic object deleted.\n";
}

// Demonstrate copy constructor
void demoCopy() {
    cout << "\n=== COPY CONSTRUCTOR DEMO ===" << endl;

    string name;
    int id;
    double salary;

    cout << "Name: "; getline(cin, name);
    cout << "ID: "; cin >> id;
    cout << "Salary: $"; cin >> salary;
    cin.ignore();

    Employee original(name, id, salary);
    Employee copy = original;

    cout << "\nOriginal Employee:" << endl;
    original.show();

    cout << "Copy of Employee:" << endl;
    copy.show();
}

// Function that takes object (by value)
void showByValue(Employee emp) {
    cout << "\n=== DISPLAY EMPLOYEE (BY VALUE) ===" << endl;
    emp.show();
}

// Function that modifies employee (by reference)
void updateSalary(Employee& emp, double newSalary) {
    cout << "\n=== MODIFY SALARY (BY REFERENCE) ===" << endl;
    emp.setSalary(newSalary);
    cout << "Salary updated successfully.\n";
}

// Function that returns an Employee
Employee makeEmployee() {
    cout << "\n=== CREATE EMPLOYEE (RETURN OBJECT) ===" << endl;
    string name;
    int id;
    double salary;

    cout << "Name: "; getline(cin, name);
    cout << "ID: "; cin >> id;
    cout << "Salary: $"; cin >> salary;
    cin.ignore();

    return Employee(name, id, salary);
}

// Demonstrate function calls
void demoFunctions() {
    cout << "\n=== FUNCTION CALL DEMO ===" << endl;

    string name;
    int id;
    double salary;

    cout << "Name: "; getline(cin, name);
    cout << "ID: "; cin >> id;
    cout << "Salary: $"; cin >> salary;
    cin.ignore();

    Employee emp1(name, id, salary);
    emp1.show();

    showByValue(emp1); // pass by value

    double newSalary;
    cout << "Enter new salary: $";
    cin >> newSalary;
    cin.ignore();

    updateSalary(emp1, newSalary); // pass by reference
    emp1.show();

    Employee emp2 = makeEmployee(); // return object
    emp2.show();
}
void demoCopyDifference() {
    cout << "\n=== SHALLOW vs DEEP COPY DEMONSTRATION ===" << endl;

    // Original employee
    Employee e1("Ali", 101, 50000);
    cout << "\nOriginal Employee:" << endl;
    e1.show();

    // Copy of employee using copy constructor (deep copy)
    Employee e2 = e1;
          
    cout << "Copied Employee:" << endl;
    e2.show();

    // Modify original
    cout << "\nNow modifying the original employee’s name and salary..." << endl;
    e1.setName("Changed Ali");
    e1.setSalary(99999);

    // Show both after modification
    cout << "\nAfter modification:" << endl;
    cout << "Original Employee:" << endl;
    e1.show();

    cout << "Copied Employee (Remains Unchanged — Deep Copy Proof):" << endl;
    e2.show();

    cout << "\nNote: If this were a shallow copy, both objects would have changed together!" << endl;
}