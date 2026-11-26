#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

const string FILE_NAME = "users.txt";

// शिकण्यासाठी साधा hash. वास्तविक सुरक्षित password hashing नाही.
string hashPassword(const string& password) {
    unsigned long long hash = 14695981039346656037ULL;

    for (unsigned char ch : password) {
        hash ^= ch;
        hash *= 1099511628211ULL;
    }

    return to_string(hash);
}

bool usernameExists(const string& username) {
    ifstream file(FILE_NAME);
    string savedUsername, savedHash;

    while (file >> savedUsername >> savedHash) {
        if (savedUsername == username) {
            return true;
        }
    }

    return false;
}

void registerUser() {
    string username, password;

    cout << "Create username: ";
    cin >> username;

    if (usernameExists(username)) {
        cout << "This username is already registered.\n";
        return;
    }

    cout << "Create password (at least 6 characters): ";
    cin >> password;

    if (password.length() < 6) {
        cout << "Password must have at least 6 characters.\n";
        return;
    }

    ofstream file(FILE_NAME, ios::app);

    if (!file) {
        cout << "Could not open the user file.\n";
        return;
    }

    file << username << " " << hashPassword(password) << '\n';
    cout << "Registration successful!\n";
}

void loginUser() {
    string username, password;
    string savedUsername, savedHash;

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    ifstream file(FILE_NAME);

    while (file >> savedUsername >> savedHash) {
        if (savedUsername == username &&
            savedHash == hashPassword(password)) {
            cout << "Login successful. Welcome, " << username << "!\n";
            return;
        }
    }

    cout << "Login failed. Username or password is incorrect.\n";
}

int main() {
    int choice;

    do {
        cout << "\n=== Login and Registration System ===\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cout << "Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Choose 1, 2, or 3.\n";
        }
    } while (choice != 3);

    return 0;
}