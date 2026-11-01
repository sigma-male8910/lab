// Experiment 1: File operations (easy C++ version)
// Create, Delete, Copy, Move + Write, Read, Rename, Update, Hex dump, Binary dump
// Works with ANY file type (txt, jpg, pdf, mp3 ...) because files are opened in binary mode.
//
// Compile: g++ 01_file_operations.cpp -o file_ops
// Run    : ./file_ops

#include <iostream>
#include <fstream>
#include <cstdio>     // remove(), rename(), printf()
#include <bitset>     // to print a byte as 8 bits
using namespace std;

// 1. Create an empty file
void createFile() {
    string name;
    cout << "File name: ";
    cin >> name;

    ofstream f(name, ios::binary);
    if (f) cout << "File created.\n";
    else   cout << "Could not create the file.\n";
}

// 2. Write text at the end of the file (append)
void writeFile() {
    string name, text;
    cout << "File name: ";
    cin >> name;
    cin.ignore();                       // remove leftover newline
    cout << "Enter text: ";
    getline(cin, text);

    ofstream f(name, ios::binary | ios::app);
    if (!f) { cout << "Could not open the file.\n"; return; }
    f << text << "\n";
    cout << "Data written.\n";
}

// 3. Read a text file and show it on screen
void readFile() {
    string name;
    cout << "File name: ";
    cin >> name;

    ifstream f(name, ios::binary);
    if (!f) { cout << "File not found.\n"; return; }

    cout << "\n----- File Content -----\n";
    char c;
    while (f.get(c)) cout << c;
    cout << "\n------------------------\n";
}

// 4. Copy a file (byte by byte, so jpg/pdf/mp3 also copy correctly)
void copyFile() {
    string src, dest;
    cout << "Source file: ";
    cin >> src;
    cout << "Destination file: ";
    cin >> dest;

    ifstream in(src, ios::binary);
    if (!in) { cout << "Source file not found.\n"; return; }
    ofstream out(dest, ios::binary);
    if (!out) { cout << "Could not create destination file.\n"; return; }

    char c;
    while (in.get(c)) out.put(c);
    cout << "File copied.\n";
}

// 5. Rename a file
void renameFile() {
    string oldName, newName;
    cout << "Current file name: ";
    cin >> oldName;
    cout << "New file name: ";
    cin >> newName;

    if (rename(oldName.c_str(), newName.c_str()) == 0) cout << "File renamed.\n";
    else cout << "Rename failed.\n";
}

// 6. Delete a file
void deleteFile() {
    string name;
    cout << "File name: ";
    cin >> name;

    if (remove(name.c_str()) == 0) cout << "File deleted.\n";
    else cout << "Delete failed.\n";
}

// 7. Move a file (give a new path, e.g. folder/a.txt)
void moveFile() {
    string src, dest;
    cout << "Source file: ";
    cin >> src;
    cout << "Destination path: ";
    cin >> dest;

    if (rename(src.c_str(), dest.c_str()) == 0) cout << "File moved.\n";
    else cout << "Move failed. (Does the destination folder exist?)\n";
}

// 8. Update: delete old content and write new text
void updateFile() {
    string name, text;
    cout << "File name: ";
    cin >> name;
    cin.ignore();
    cout << "Enter new text: ";
    getline(cin, text);

    ofstream f(name, ios::binary | ios::trunc);   // trunc = clear old content
    if (!f) { cout << "Could not open the file.\n"; return; }
    f << text << "\n";
    cout << "File updated.\n";
}

// 9. Hex dump (safe for any file type, first 512 bytes)
void hexDump() {
    string name;
    cout << "File name: ";
    cin >> name;

    ifstream f(name, ios::binary);
    if (!f) { cout << "File not found.\n"; return; }

    char c;
    int count = 0;
    cout << "\n--- Hex dump (first 512 bytes) ---\n";
    while (f.get(c) && count < 512) {
        if (count % 16 == 0) printf("\n%06x: ", count);
        printf("%02x ", (unsigned char)c);
        count++;
    }
    cout << "\n\nBytes shown: " << count << "\n";
}

// 10. Binary dump (each byte as 8 bits, first 128 bytes)
void binaryDump() {
    string name;
    cout << "File name: ";
    cin >> name;

    ifstream f(name, ios::binary);
    if (!f) { cout << "File not found.\n"; return; }

    char c;
    int count = 0;
    cout << "\n--- Binary dump (first 128 bytes) ---\n";
    while (f.get(c) && count < 128) {
        if (count % 8 == 0) printf("\n%06x: ", count);
        cout << bitset<8>((unsigned char)c) << " ";
        count++;
    }
    cout << "\n\nBytes shown: " << count << "\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== FILE OPERATIONS =====\n";
        cout << "1. Create\n2. Write\n3. Read\n4. Copy\n5. Rename\n";
        cout << "6. Delete\n7. Move\n8. Update\n9. Hex dump\n10. Binary dump\n11. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:  createFile(); break;
            case 2:  writeFile();  break;
            case 3:  readFile();   break;
            case 4:  copyFile();   break;
            case 5:  renameFile(); break;
            case 6:  deleteFile(); break;
            case 7:  moveFile();   break;
            case 8:  updateFile(); break;
            case 9:  hexDump();    break;
            case 10: binaryDump(); break;
            case 11: cout << "Program terminated.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 11);

    return 0;
}
