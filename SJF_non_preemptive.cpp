#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
    int completionTime;
    bool completed;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter Arrival Time and Burst Time for P" << p[i].id << ": ";
        cin >> p[i].arrivalTime >> p[i].burstTime;
        p[i].completed = false;
    }

    int currentTime = 0, completedCount = 0;
    double totalWT = 0, totalTAT = 0;

    while (completedCount < n) {
        int idx = -1;
        int minBT = INT_MAX;

        // Select shortest available job
        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].arrivalTime <= currentTime) {
                if (p[i].burstTime < minBT) {
                    minBT = p[i].burstTime;
                    idx = i;
                }
            }
        }

        // If no process has arrived yet
        if (idx == -1) {
            currentTime++;
            continue;
        }

        // Execute selected process fully
        currentTime += p[idx].burstTime;
        p[idx].completionTime = currentTime;
        p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
        p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;

        totalWT += p[idx].waitingTime;
        totalTAT += p[idx].turnaroundTime;

        p[idx].completed = true;
        completedCount++;
    }

    cout << "\nProcess  AT  BT  CT  WT  TAT\n";
    for (auto &proc : p) {
        cout << "P" << proc.id << "       "
             << proc.arrivalTime << "   "
             << proc.burstTime << "   "
             << proc.completionTime << "   "
             << proc.waitingTime << "   "
             << proc.turnaroundTime << endl;
    }

    cout << "\nAverage Waiting Time = " << totalWT / n;
    cout << "\nAverage Turnaround Time = " << totalTAT / n << endl;

    return 0;
}
