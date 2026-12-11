
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <algorithm>
using namespace std;

struct Claim {
    int id;
    string employeeId, employeeName, category, date, description, status;
    double amount, eligibleAmount;
};

const string FILE_NAME = "claims.txt";

double categoryLimit(const string& category) {
    if (category == "Travel") return 5000;
    if (category == "Food") return 1500;
    if (category == "Medical") return 10000;
    if (category == "Accommodation") return 4000;
    if (category == "Other") return 1000;
    return 0;
}

string getText(const string& prompt) {
    string value;
    do {
        cout << prompt;
        getline(cin, value);
        if (value.empty())
            cout << "This field is required. Try again.\n";
    } while (value.empty());
    return value;
}

int getInteger(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid choice. Enter " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double getAmount() {
    double amount;
    while (true) {
        cout << "Enter claim amount (Rs.): ";
        if (cin >> amount && amount > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return amount;
        }
        cout << "Enter a valid positive amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string selectCategory() {
    cout << "\n1. Travel (5000)  2. Food (1500)\n";
    cout << "3. Medical (10000)  4. Accommodation (4000)\n";
    cout << "5. Other (1000)\n";
    int choice = getInteger("Select category: ", 1, 5);
    if (choice == 1) return "Travel";
    if (choice == 2) return "Food";
    if (choice == 3) return "Medical";
    if (choice == 4) return "Accommodation";
    return "Other";
}

void saveClaims(const vector<Claim>& claims) {
    ofstream file(FILE_NAME);
    if (!file) {
        cout << "Error: Unable to save records.\n";
        return;
    }
    for (const Claim& c : claims) {
        file << c.id << '|' << c.employeeId << '|'
             << c.employeeName << '|' << c.category << '|'
             << c.amount << '|' << c.date << '|'
             << c.description << '|' << c.status << '|'
             << c.eligibleAmount << '\n';
    }
}

void loadClaims(vector<Claim>& claims, int& nextId) {
    ifstream file(FILE_NAME);
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream stream(line);
        vector<string> data;
        string item;
        while (getline(stream, item, '|'))
            data.push_back(item);
        if (data.size() != 9) continue;
        try {
            Claim c;
            c.id = stoi(data[0]);
            c.employeeId = data[1];
            c.employeeName = data[2];
            c.category = data[3];
            c.amount = stod(data[4]);
            c.date = data[5];
            c.description = data[6];
            c.status = data[7];
            c.eligibleAmount = stod(data[8]);
            claims.push_back(c);
            nextId = max(nextId, c.id + 1);
        }
        catch (...) {
            cout << "A damaged record was skipped.\n";
        }
    }
}

void submitClaim(vector<Claim>& claims, int& nextId) {
    Claim c;
    c.id = nextId++;
    cout << "\n===== Submit New Expense Claim =====\n";
    c.employeeId = getText("Enter employee ID: ");
    c.employeeName = getText("Enter employee name: ");
    c.category = selectCategory();
    c.amount = getAmount();
    c.date = getText("Enter date (DD-MM-YYYY): ");
    c.description = getText("Enter expense description: ");
    double limit = categoryLimit(c.category);
    if (c.amount > limit) {
        c.status = "Invalid";
        c.eligibleAmount = 0;
        cout << "Validation failed. Category limit: Rs. " << limit << '\n';
    } else {
        c.status = "Pending";
        c.eligibleAmount = c.amount;
        cout << "Validation successful. Eligible amount: Rs. "
             << fixed << setprecision(2) << c.eligibleAmount << '\n';
        cout << "Claim is pending approval.\n";
    }
    claims.push_back(c);
    saveClaims(claims);
    cout << "Your Claim ID is: " << c.id << '\n';
}

void displayClaim(const Claim& c) {
    cout << "\n----------------------------------------\n";
    cout << "Claim ID         : " << c.id << '\n';
    cout << "Employee ID      : " << c.employeeId << '\n';
    cout << "Employee Name    : " << c.employeeName << '\n';
    cout << "Category         : " << c.category << '\n';
    cout << "Claim Amount     : Rs. " << fixed << setprecision(2) << c.amount << '\n';
    cout << "Expense Date     : " << c.date << '\n';
    cout << "Description      : " << c.description << '\n';
    cout << "Eligible Amount  : Rs. " << c.eligibleAmount << '\n';
    cout << "Status           : " << c.status << '\n';
    cout << "----------------------------------------\n";
}

void viewAllClaims(const vector<Claim>& claims) {
    if (claims.empty()) {
        cout << "No claims are available.\n";
        return;
    }
    cout << "\n========== All Expense Claims ==========\n";
    for (const Claim& c : claims)
        displayClaim(c);
}

void searchClaim(const vector<Claim>& claims) {
    if (claims.empty()) {
        cout << "No claims available to search.\n";
        return;
    }
    int id = getInteger("Enter claim ID: ", 1, 100000000);
    for (const Claim& c : claims) {
        if (c.id == id) {
            displayClaim(c);
            return;
        }
    }
    cout << "Claim ID not found.\n";
}

void reviewClaim(vector<Claim>& claims) {
    if (claims.empty()) {
        cout << "No claims available for review.\n";
        return;
    }
    int id = getInteger("Enter claim ID to review: ", 1, 100000000);
    for (Claim& c : claims) {
        if (c.id == id) {
            displayClaim(c);
            if (c.status != "Pending") {
                cout << "Only pending claims can be reviewed.\n";
                return;
            }
            cout << "1. Approve claim\n2. Reject claim\n";
            int decision = getInteger("Enter decision: ", 1, 2);
            if (decision == 1) {
                c.status = "Approved";
                cout << "Claim approved successfully.\n";
            } else {
                c.status = "Rejected";
                c.eligibleAmount = 0;
                cout << "Claim rejected successfully.\n";
            }
            saveClaims(claims);
            return;
        }
    }
    cout << "Claim ID not found.\n";
}

void showSummary(const vector<Claim>& claims) {
    int pending = 0, approved = 0, rejected = 0, invalid = 0;
    double approvedAmount = 0;
    for (const Claim& c : claims) {
        if (c.status == "Pending") pending++;
        else if (c.status == "Approved") {
            approved++;
            approvedAmount += c.eligibleAmount;
        } else if (c.status == "Rejected") rejected++;
        else if (c.status == "Invalid") invalid++;
    }
    cout << "\n========== Claim Summary ==========\n";
    cout << "Total claims       : " << claims.size() << '\n';
    cout << "Pending claims     : " << pending << '\n';
    cout << "Approved claims    : " << approved << '\n';
    cout << "Rejected claims    : " << rejected << '\n';
    cout << "Invalid claims     : " << invalid << '\n';
    cout << "Approved amount    : Rs. " << fixed << setprecision(2)
         << approvedAmount << '\n';
}

void showMenu() {
    cout << "\n========================================\n";
    cout << " EXPENSE CLAIM REIMBURSEMENT VALIDATOR\n";
    cout << "========================================\n";
    cout << "1. Submit New Expense Claim\n";
    cout << "2. View All Claims\n";
    cout << "3. Search Claim by ID\n";
    cout << "4. Approve or Reject Claim\n";
    cout << "5. View Claim Summary\n";
    cout << "6. Exit\n";
}

int main() {
    vector<Claim> claims;
    int nextId = 1001;
    loadClaims(claims, nextId);
    cout << "Welcome to Expense Claim Reimbursement Validator!\n";
    int choice;
    do {
        showMenu();
        choice = getInteger("Enter your choice: ", 1, 6);
        switch (choice) {
            case 1: submitClaim(claims, nextId); break;
            case 2: viewAllClaims(claims); break;
            case 3: searchClaim(claims); break;
            case 4: reviewClaim(claims); break;
            case 5: showSummary(claims); break;
            case 6:
                saveClaims(claims);
                cout << "Thank you for using the system!\n";
                break;
        }
    } while (choice != 6);
    return 0;
}
