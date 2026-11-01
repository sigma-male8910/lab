// Experiment 1: create, delete, copy, move file operations
#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

int main() {
    int choice;
    string a, b;
    do {
        cout << "\n1.Create 2.Delete 3.Copy 4.Move 5.Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            cout << "File name: "; cin >> a;
            ofstream f(a);
            f << "Hello from OS Lab\n";
            cout << "File created.\n";
        } else if (choice == 2) {
            cout << "File name: "; cin >> a;
            if (remove(a.c_str()) == 0) cout << "File deleted.\n";
            else cout << "File not found.\n";
        } else if (choice == 3) {
            cout << "Source file: "; cin >> a;
            cout << "Destination file: "; cin >> b;
            ifstream in(a);
            if (!in) { cout << "Source not found.\n"; continue; }
            ofstream out(b);
            string line;
            while (getline(in, line)) out << line << "\n";
            cout << "File copied.\n";
        } else if (choice == 4) {
            cout << "Source file: "; cin >> a;
            cout << "Destination file: "; cin >> b;
            if (rename(a.c_str(), b.c_str()) == 0) cout << "File moved.\n";
            else cout << "Move failed.\n";
        }
    } while (choice != 5);
    return 0;
}
