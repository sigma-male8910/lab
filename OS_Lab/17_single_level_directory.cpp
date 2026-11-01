// Experiment 17: Single level directory
#include <iostream>
using namespace std;

int main() {
    string files[50];
    int count = 0, choice;
    string name;
    cout << "Directory name: ";
    string dir; cin >> dir;

    do {
        cout << "\n1.Create file 2.Delete file 3.Search file 4.Display 5.Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            cout << "File name: "; cin >> name;
            bool exists = false;
            for (int i = 0; i < count; i++) if (files[i] == name) exists = true;
            if (exists) cout << "File already exists.\n";
            else { files[count++] = name; cout << "File created.\n"; }
        } else if (choice == 2) {
            cout << "File name: "; cin >> name;
            int pos = -1;
            for (int i = 0; i < count; i++) if (files[i] == name) pos = i;
            if (pos == -1) cout << "File not found.\n";
            else {
                for (int i = pos; i < count - 1; i++) files[i] = files[i + 1];
                count--;
                cout << "File deleted.\n";
            }
        } else if (choice == 3) {
            cout << "File name: "; cin >> name;
            bool found = false;
            for (int i = 0; i < count; i++) if (files[i] == name) found = true;
            cout << (found ? "File found.\n" : "File not found.\n");
        } else if (choice == 4) {
            if (count == 0) cout << "Directory is empty.\n";
            else {
                cout << "Files in " << dir << ":\n";
                for (int i = 0; i < count; i++) cout << "  " << files[i] << "\n";
            }
        }
    } while (choice != 5);
    return 0;
}
