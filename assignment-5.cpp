#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <iomanip>   
#include <cstdlib>   
using namespace std;

struct employee {
    string name;
    int ID;
    int monthsalary;
};

// Function to clear console
void clearConsole() {
    system("cls");   
}

void enterData(vector<employee>& emp) {
    int NoOfEmpl;
    cout << "=============================================\n";
    cout << "         EMPLOYEE DATA ENTRY PORTAL          \n";
    cout << "=============================================\n";
    cout << "Enter Number of Employees: ";
    cin >> NoOfEmpl;

    clearConsole();

    for (int i = 1; i <= NoOfEmpl; i++) {
        employee empl;
        cout << "---------------------------------------------\n";
        cout << "Entering details for Employee #" << i << "\n";
        cout << "---------------------------------------------\n";

        cout << "Enter Employee Name: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, empl.name);

        cout << "Enter Employee ID: ";
        cin >> empl.ID;

        cout << "Enter Monthly Salary: ";
        cin >> empl.monthsalary;

        emp.push_back(empl);

        clearConsole();
    }
}

void condition(const vector<employee>& employees) {
    ofstream high("high_salary.txt");
    if (!high) {
        cout << "Error: Could not open file!" << endl;
        return;
    }

    // Header for file
    high << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(20) << "Monthly Salary"
         << setw(20) << "Yearly Salary" << "\n";
    high << string(70, '-') << "\n";

    int count = 0;

    cout << "=============================================\n";
    cout << "          ALL EMPLOYEES ENTERED              \n";
    cout << "=============================================\n";
    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(20) << "Monthly Salary"
         << setw(20) << "Yearly Salary" << "\n";
    cout << string(70, '-') << "\n";

    for (const auto& emp : employees) {
        int yearly = emp.monthsalary * 12;

        cout << left << setw(10) << emp.ID
             << setw(20) << emp.name
             << setw(20) << emp.monthsalary
             << setw(20) << yearly << "\n";

        if (yearly >= 240000) {
            high << left << setw(10) << emp.ID
                 << setw(20) << emp.name
                 << setw(20) << emp.monthsalary
                 << setw(20) << yearly << "\n";
            count++;
        }
    }

    high.close();

    cout << "=============================================\n";
    if (count > 0) {
        cout << "Saved " << count << " employees to high_salary.txt\n";
    } else {
        cout << "No employees found above threshold.\n";
    }
    cout << "=============================================\n";
}

void dispalyReadfile() {
    ifstream printFile("high_salary.txt");
    if (!printFile) {
        cout << "\nNo File Found" << endl;
        return;
    }

    string readLine;
    bool textFound = false;

    cout << "=============================================\n";
    cout << "         HIGH SALARY EMPLOYEES REPORT        \n";
    cout << "=============================================\n";

    while (getline(printFile, readLine)) {
        cout << readLine << endl;
        textFound = true;
    }
    printFile.close();

    if (!textFound) {
        cout << "The File is Empty" << endl;
    }

    cout << "=============================================\n";
}

int main() {
    vector<employee> emp;
    enterData(emp);
    condition(emp);
    dispalyReadfile();
    return 0;
}