#include "cafeteria.h"

int main() {
    try {
        FileManager::seedUsers();   

        Cafeteria cafe;             

        cout <<"CAFETERIA MANAGEMENT SYSTEM \n";

        while (true) {
            cout <<"1. Login\n"
                    "0. Exit\n"
                    "  Choice: ";

            int ch;
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (ch == 0) {
                cout << "  Goodbye!\n\n";
                break;
            }

            if (ch == 1) {
                try {
                    Person* user = AuthManager::login(cafe);
                    cout << "\n  Welcome, " << user->getName()
                         << " (" << user->getRole() << ")\n";

                    user->showMenu();

                    delete user;
                } catch (runtime_error& e) {
                    cout << "  Login failed: " << e.what() << "\n";
                }
            } else {
                cout << "  Invalid choice.\n";
            }
        }

    } catch (exception& e) {
        cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
