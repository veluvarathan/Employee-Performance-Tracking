#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <memory>
#include <sstream>
#include <iomanip>
#include <algorithm> // Required for std::find_if and std::find

using namespace std;

// ======================= BASE CLASS ===========================
class Employee {
private:
    string name;
    int id;
    string position;
    string department;
    double salary;
    double performanceScore;

public:
    Employee(string n = "", int i = 0, string pos = "", string dept = "", double sal = 0.0, double perf = 0.0) {
        name = n;
        id = i;
        position = pos;
        department = dept;
        salary = sal;
        performanceScore = perf;
    }

    virtual ~Employee() {}

    string getName() const { return name; }
    int getId() const { return id; }
    string getPosition() const { return position; }
    string getDepartment() const { return department; }
    double getSalary() const { return salary; }
    double getPerformanceScore() const { return performanceScore; }

    virtual string getType() const { return "Employee"; }

    virtual void displayInfo() const {
        cout << "Employee ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Position: " << position << endl;
        cout << "Department: " << department << endl;
        cout << "Salary: " << salary << endl;
        cout << "Performance Score: " << performanceScore << endl;
    }
};

// ======================= FRIEND FUNCTION ===========================
double calculateBonus(const Employee& emp) {
    double baseBonus = emp.getSalary() * 0.1;
    return baseBonus + (emp.getPerformanceScore() * 100);
}

// ======================= DERIVED CLASS ===========================
class Manager : public Employee {
private:
    int teamSize;
    double budget;

public:
    Manager(string n = "", int i = 0, string pos = "", string dept = "",
            double sal = 0.0, double perf = 0.0,
            int team = 0, double bud = 0.0)
        : Employee(n, i, pos, dept, sal, perf) {
        teamSize = team;
        budget = bud;
    }

    int getTeamSize() const { return teamSize; }
    double getBudget() const { return budget; }

    string getType() const override { return "Manager"; }

    void displayInfo() const override {
        Employee::displayInfo();
        cout << "Team Size: " << teamSize << endl;
        cout << "Budget: " << budget << endl;
    }
};

// ======================= TEMPLATE CLASS ===========================
template <typename T>
class PerformanceTracker {
private:
    vector<T> employees;

public:
    void add(const T& emp) {
        employees.push_back(emp);
    }

    double calculateAveragePerformance() {
        if (employees.empty()) return 0;
        double total = 0;
        for (const auto& emp : employees)
            total += emp.getPerformanceScore();
        return total / employees.size();
    }
};

// ======================= FILE HANDLING ===========================

// SAVE
void saveAll(vector<shared_ptr<Employee>>& list) {
    ofstream out("employees.txt");

    // EMPLOYEES
    out << "EMPLOYEES\n";
    out << "--------------------------------------------------------------------------------\n";

    out << "Type ";
    out << left << setw(5) << "ID"
        << setw(15) << "Name"
        << setw(15) << "Position"
        << setw(15) << "Department"
        << setw(10) << "Salary"
        << setw(10) << "Performance"
        << setw(10) << "Bonus" << "\n";

    out << "--------------------------------------------------------------------------------\n";

    for (auto& emp : list) {
        if (emp->getType() == "Employee") {
            out << "E    "
                << left << setw(5) << emp->getId()
                << setw(15) << emp->getName()
                << setw(15) << emp->getPosition()
                << setw(15) << emp->getDepartment()
                << setw(10) << emp->getSalary()
                << setw(10) << emp->getPerformanceScore()
                << setw(10) << calculateBonus(*emp)
                << "\n";
        }
    }

    out << "--------------------------------------------------------------------------------\n\n";

    // MANAGERS
    out << "MANAGERS\n";
    out << "--------------------------------------------------------------------------------\n";

    out << "Type ";
    out << left << setw(5) << "ID"
        << setw(15) << "Name"
        << setw(15) << "Position"
        << setw(15) << "Department"
        << setw(10) << "Salary"
        << setw(10) << "Performance"
        << setw(10) << "Team"
        << setw(10) << "Budget"
        << setw(10) << "Bonus" << "\n";

    out << "--------------------------------------------------------------------------------\n";

    for (auto& emp : list) {
        if (emp->getType() == "Manager") {
            Manager* mgr = dynamic_cast<Manager*>(emp.get());

            out << "M    "
                << left << setw(5) << mgr->getId()
                << setw(15) << mgr->getName()
                << setw(15) << mgr->getPosition()
                << setw(15) << mgr->getDepartment()
                << setw(10) << mgr->getSalary()
                << setw(10) << mgr->getPerformanceScore()
                << setw(10) << mgr->getTeamSize()
                << setw(10) << mgr->getBudget()
                << setw(10) << calculateBonus(*mgr)
                << "\n";
        }
    }

    out << "--------------------------------------------------------------------------------\n";

    // Average
    double total = 0;
    int count = 0;
    for (auto& emp : list) {
        total += emp->getPerformanceScore();
        count++;
    }

    out << "\nAverage Performance: ";
    if (count > 0) out << total / count;

    out.close();

    cout << "----------------------------------------\n";
    cout << "Saved in full table format.\n";
    cout << "----------------------------------------\n";
}

// LOAD
void loadAll(vector<shared_ptr<Employee>>& list) {
    ifstream in("employees.txt");

    if (!in) {
        cout << "No file found.\n";
        return;
    }

    list.clear();

    string line;
    while (getline(in, line)) {

        if (line.empty() || line.find("EMPLOYEES") != string::npos || line.find("MANAGERS") != string::npos)
            continue;

        if (line.find("ID") != string::npos || line.find("---") != string::npos || line.find("Average") != string::npos)
            continue;

        stringstream ss(line);
        char type;
        ss >> type;

        if (type == 'E') {
            int id;
            string name, pos, dept;
            double sal, perf, bonus;

            ss >> id >> name >> pos >> dept >> sal >> perf >> bonus;

            list.push_back(make_shared<Employee>(name, id, pos, dept, sal, perf));
        }
        else if (type == 'M') {
            int id, team;
            string name, pos, dept;
            double sal, perf, budget, bonus;

            ss >> id >> name >> pos >> dept >> sal >> perf >> team >> budget >> bonus;

            list.push_back(make_shared<Manager>(name, id, pos, dept, sal, perf, team, budget));
        }
    }

    in.close();

    cout << "----------------------------------------\n";
    cout << "Loaded successfully (Employees + Managers).\n";
    cout << "----------------------------------------\n";
}

// ======================= CRUD OPERATIONS ===========================

// Helper function to search for an employee by ID
shared_ptr<Employee> findEmployeeById(const vector<shared_ptr<Employee>>& list, int id) {
    auto it = find_if(list.begin(), list.end(), [id](const shared_ptr<Employee>& emp) {
        return emp->getId() == id;
    });

    if (it != list.end()) {
        return *it;
    }
    return nullptr;
}

// SEARCH
void searchEmployee(const vector<shared_ptr<Employee>>& list) {
    int id;
    cout << "Enter Employee ID to search: ";
    cin >> id;

    auto emp = findEmployeeById(list, id);
    if (emp) {
        cout << "\n--- Employee Found ---\n";
        emp->displayInfo();
    } else {
        cout << "Employee with ID " << id << " not found.\n";
    }
}

// DELETE
void deleteEmployee(vector<shared_ptr<Employee>>& list) {
    int id;
    cout << "Enter Employee ID to delete: ";
    cin >> id;

    auto it = find_if(list.begin(), list.end(), [id](const shared_ptr<Employee>& emp) {
        return emp->getId() == id;
    });

    if (it != list.end()) {
        cout << "Removing " << (*it)->getName() << " (ID: " << id << ")...\n";
        list.erase(it);
        cout << "Employee deleted successfully.\n";
    } else {
        cout << "Employee with ID " << id << " not found.\n";
    }
}

// EDIT
void editEmployee(vector<shared_ptr<Employee>>& list) {
    int id;
    cout << "Enter Employee ID to edit: ";
    cin >> id;

    auto emp = findEmployeeById(list, id);
    if (!emp) {
        cout << "Employee with ID " << id << " not found.\n";
        return;
    }

    cout << "\nEditing details for " << emp->getName() << " (ID: " << id << ")\n";
    cout << "Current Position: " << emp->getPosition() << " | Current Department: " << emp->getDepartment() << "\n";

    // Since the Employee class doesn't have setter functions, we recreate the object
    string name = emp->getName();
    string pos, dept;
    double sal, perf;

    cout << "Enter New Position: "; cin >> pos;
    cout << "Enter New Department: "; cin >> dept;
    cout << "Enter New Salary: "; cin >> sal;
    cout << "Enter New Performance Score: "; cin >> perf;

    // Find exact position in the vector to replace
    auto it = find(list.begin(), list.end(), emp);

    if (emp->getType() == "Manager") {
        int team;
        double budget;
        cout << "Enter New Team Size: "; cin >> team;
        cout << "Enter New Budget: "; cin >> budget;

        *it = make_shared<Manager>(name, id, pos, dept, sal, perf, team, budget);
    } else {
        *it = make_shared<Employee>(name, id, pos, dept, sal, perf);
    }

    cout << "Employee details updated successfully!\n";
}

// ======================= MAIN ===========================
int main() {
    vector<shared_ptr<Employee>> employees;
    PerformanceTracker<Employee> tracker;
    int choice;

    do {
        cout << "\n----------------------------------------\n";
        cout << "===== MENU =====\n";
        cout << "----------------------------------------\n";
        cout << "1. Add Employee\n";
        cout << "2. Add Manager\n";
        cout << "3. Display All\n";
        cout << "4. Calculate Bonus\n";
        cout << "5. Performance Tracker\n";
        cout << "6. Save\n";
        cout << "7. Load\n";
        cout << "8. Search Employee by ID\n";
        cout << "9. Edit Employee by ID\n";
        cout << "10. Delete Employee by ID\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int n;
            cout << "How many employees? ";
            cin >> n;

            for (int i = 0; i < n; i++) {
                string name, pos, dept;
                int id;
                double sal, perf;

                cout << "\nEmployee " << i + 1 << ":\n";
                cout << "Name: "; cin >> name;
                cout << "ID: "; cin >> id;
                cout << "Position: "; cin >> pos;
                cout << "Department: "; cin >> dept;
                cout << "Salary: "; cin >> sal;
                cout << "Performance: "; cin >> perf;

                employees.push_back(make_shared<Employee>(name, id, pos, dept, sal, perf));
                tracker.add(*employees.back());
            }
        }
        else if (choice == 2) {
            int n;
            cout << "How many managers? ";
            cin >> n;

            for (int i = 0; i < n; i++) {
                string name, pos, dept;
                int id, team;
                double sal, perf, budget;

                cout << "\nManager " << i + 1 << ":\n";
                cout << "Name: "; cin >> name;
                cout << "ID: "; cin >> id;
                cout << "Position: "; cin >> pos;
                cout << "Department: "; cin >> dept;
                cout << "Salary: "; cin >> sal;
                cout << "Performance: "; cin >> perf;
                cout << "Team Size: "; cin >> team;
                cout << "Budget: "; cin >> budget;

                employees.push_back(make_shared<Manager>(name, id, pos, dept, sal, perf, team, budget));
                tracker.add(*employees.back());
            }
        }
        else if (choice == 3) {
            for (auto& e : employees) {
                e->displayInfo();
                cout << "----------------------\n";
            }
        }
        else if (choice == 4) {
            for (auto& e : employees) {
                cout << "Name: " << e->getName()
                     << " Bonus: " << calculateBonus(*e) << endl;
            }
        }
        else if (choice == 5) {
            cout << "Average Performance: "
                 << tracker.calculateAveragePerformance() << endl;
        }
        else if (choice == 6) saveAll(employees);
        else if (choice == 7) loadAll(employees);
        else if (choice == 8) searchEmployee(employees);
        else if (choice == 9) editEmployee(employees);
        else if (choice == 10) deleteEmployee(employees);

    } while (choice != 0);

    return 0;
}
