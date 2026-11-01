// Experiment 18: Two level directory (each user has own directory)
#include <iostream>
using namespace std;

struct User {
    string name;
    string files[20];
    int count = 0;
};

int main() {
    User users[10];
    int userCount = 0, choice;
    string uname, fname;

    do {
        cout << "\n1.Create user dir 2.Create file 3.Delete file 4.Search file 5.Display all 6.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "User directory name: "; cin >> uname;
            users[userCount++].name = uname;
            cout << "Directory created.\n";
        } else if (choice >= 2 && choice <= 4) {
            cout << "User directory name: "; cin >> uname;
            int u = -1;
            for (int i = 0; i < userCount; i++) if (users[i].name == uname) u = i;
            if (u == -1) { cout << "Directory not found.\n"; continue; }
            cout << "File name: "; cin >> fname;

            if (choice == 2) {
                users[u].files[users[u].count++] = fname;
                cout << "File created.\n";
            } else if (choice == 3) {
                int pos = -1;
                for (int i = 0; i < users[u].count; i++) if (users[u].files[i] == fname) pos = i;
                if (pos == -1) cout << "File not found.\n";
                else {
                    for (int i = pos; i < users[u].count - 1; i++)
                        users[u].files[i] = users[u].files[i + 1];
                    users[u].count--;
                    cout << "File deleted.\n";
                }
            } else {
                bool found = false;
                for (int i = 0; i < users[u].count; i++) if (users[u].files[i] == fname) found = true;
                cout << (found ? "File found.\n" : "File not found.\n");
            }
        } else if (choice == 5) {
            if (userCount == 0) cout << "No directories.\n";
            for (int i = 0; i < userCount; i++) {
                cout << users[i].name << "/\n";
                for (int j = 0; j < users[i].count; j++)
                    cout << "    " << users[i].files[j] << "\n";
            }
        }
    } while (choice != 6);
    return 0;
}
