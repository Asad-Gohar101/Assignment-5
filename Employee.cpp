#include "employee.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void inputEmployees(vector<Employee>& employees) {
    int count;
    cout << "How many employees? ";
    cin >> count;

    while (count <= 0) {
        cout << "Enter a valid number: ";
        cin >> count;
    }

    for (int i = 0; i < count; i++) {
        Employee emp;

        cout << "\nEmployee " << i + 1 << endl;
        cout << "ID: ";
        cin >> emp.id;

        cin.ignore();
        cout << "Name: ";
        getline(cin, emp.name);

        cout << "Monthly Salary: ";
        cin >> emp.monthlySalary;

        while (emp.monthlySalary < 0) {
            cout << "Salary cannot be negative. Enter again: ";
            cin >> emp.monthlySalary;
        }

        employees.push_back(emp);
    }
}

double calculateYearlySalary(double monthlySalary) {
    return monthlySalary * 12;
}

void saveHighSalaryEmployees(const vector<Employee>& employees, double threshold) {
    ofstream file("high_salary.txt");

    if (!file) {
        cout << "File error.\n";
        return;
    }

    int saved = 0;

    for (int i = 0; i < employees.size(); i++) {
        double yearly = calculateYearlySalary(employees[i].monthlySalary);

        if (yearly > threshold) {
            file << employees[i].id << " "
                 << employees[i].name << " "
                 << yearly << endl;
            saved++;
        }
    }

    file.close();
    cout << saved << " employee(s) saved to file.\n";
}

void displayHighSalaryEmployees() {
    ifstream file("high_salary.txt");

    if (!file) {
        cout << "No saved employee file found.\n";
        return;
    }

    int id;
    string name;
    double salary;

    cout << "\nHigh Salary Employees:\n";

    while (file >> id >> name >> salary) {
        cout << "ID: " << id
             << ", Name: " << name
             << ", Yearly Salary: Rs "
             << fixed << setprecision(2) << salary << endl;
    }

    file.close();
}
