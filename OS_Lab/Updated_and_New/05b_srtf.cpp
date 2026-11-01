// Extra: SRTF (Shortest Remaining Time First = preemptive SJF) with arrival time and Gantt chart
// Compile: g++ 05b_srtf.cpp -o srtf
#include <iostream>
#include <iomanip>
using namespace std;

int gp[1000], gs[1000], ge[1000], gm = 0;

void addSeg(int pid, int start, int end) {
    if (gm > 0 && gp[gm - 1] == pid && ge[gm - 1] == start) ge[gm - 1] = end;
    else { gp[gm] = pid; gs[gm] = start; ge[gm] = end; gm++; }
}

int main() {
    int n;
    cout << "Number of processes: "; cin >> n;
    int at[20], bt[20], rt[20], wt[20], tat[20];

    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << " arrival time and burst time: ";
        cin >> at[i] >> bt[i];
        rt[i] = bt[i];
    }

    int time = 0, done = 0;
    while (done < n) {
        int idx = -1, minRem = 999999;
        for (int i = 0; i < n; i++)            // shortest remaining time among arrived processes
            if (at[i] <= time && rt[i] > 0 && rt[i] < minRem) { minRem = rt[i]; idx = i; }

        if (idx == -1) { addSeg(0, time, time + 1); time++; continue; }   // CPU idle

        rt[idx]--;                             // run 1 time unit
        addSeg(idx + 1, time, time + 1);
        time++;

        if (rt[idx] == 0) {
            tat[idx] = time - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            done++;
        }
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        totalWT += wt[i]; totalTAT += tat[i];
        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage waiting time    = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";

    cout << "\nGantt Chart:\n|";
    for (int i = 0; i < gm; i++) { if (gp[i] == 0) cout << " -- |"; else cout << " P" << gp[i] << " |"; }
    cout << "\n" << gs[0];
    for (int i = 0; i < gm; i++) cout << setw(5) << ge[i];
    cout << "\n";
    return 0;
}
