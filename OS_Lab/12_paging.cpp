// Experiment 12: Paging technique (logical -> physical address)
#include <iostream>
using namespace std;

int main() {
    int pageSize, nPages;
    int frameOf[20];
    cout << "Page size: "; cin >> pageSize;
    cout << "Number of pages: "; cin >> nPages;
    cout << "Enter frame number for each page (page table):\n";
    for (int i = 0; i < nPages; i++) {
        cout << "Page " << i << " -> Frame: ";
        cin >> frameOf[i];
    }

    int logical;
    cout << "\nEnter logical address: "; cin >> logical;
    int page = logical / pageSize;
    int offset = logical % pageSize;

    if (page >= nPages) {
        cout << "Invalid logical address!\n";
        return 0;
    }
    int physical = frameOf[page] * pageSize + offset;
    cout << "Page number    = " << page << "\n";
    cout << "Offset         = " << offset << "\n";
    cout << "Frame number   = " << frameOf[page] << "\n";
    cout << "Physical addr  = " << physical << "\n";
    return 0;
}
