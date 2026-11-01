// Extra: Multilevel Feedback Queue (MLFQ) scheduling with Gantt chart (all arrive at time 0)
// Queue 1: Round Robin, quantum 2
// Queue 2: Round Robin, quantum 4
// Queue 3: FCFS
// A process that does not finish in its quantum moves DOWN to the next queue.
// Compile: g++ 03c_mlfq.cpp -o mlfq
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
    int bt[20], rt[20], level[20], wt[20], tat[20];

    for (int i = 0; i < n; i++) {
        cout << "Burst time of P" << i + 1 << ": ";
        cin >> bt[i];
        rt[i] = bt[i];
        level[i] = 1;                 // everyone starts in Queue 1
    }

    int quantum[4] = {0, 2, 4, 100000};   // index = queue number; Queue 3 behaves like FCFS
    int time = 0, done = 0;

    while (done < n) {
        for (int lv = 1; lv <= 3; lv++) {          // serve Queue 1, then 2, then 3
            for (int i = 0; i < n; i++) {
                if (level[i] == lv && rt[i] > 0) {
                    int run = (rt[i] > quantum[lv]) ? quantum[lv] : rt[i];
                    addSeg(i + 1, time, time + run);
                    time += run;
                    rt[i] -= run;
                    if (rt[i] == 0) { tat[i] = time; wt[i] = tat[i] - bt[i]; done++; }
                    else level[i]++;               // not finished -> move to lower queue
                }
            }
        }
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        totalWT += wt[i]; totalTAT += tat[i];
        cout << "P" << i + 1 << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage waiting time    = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";

    cout << "\nGantt Chart:\n|";
    for (int i = 0; i < gm; i++) cout << " P" << gp[i] << " |";
    cout << "\n" << gs[0];
    for (int i = 0; i < gm; i++) cout << setw(5) << ge[i];
    cout << "\n";
    return 0;
}
