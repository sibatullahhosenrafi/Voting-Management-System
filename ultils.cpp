
#include "utils.h"

string getHiddenPassword(const string& prompt) {
    string password = "";
    cout << prompt;
    cout.flush();

    // Windows implementation using _getch()
    char ch;
    while (true) {
        ch = _getch();

        if (ch == '\r' || ch == '\n') {
            break;
        }

        if (ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
                cout.flush();
            }
        } else {
            password += ch;
            cout << '*';
            cout.flush();
        }
    }
    cout << endl;
    return password;
}
