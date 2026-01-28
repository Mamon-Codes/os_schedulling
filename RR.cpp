#include <iostream>
using namespace std;

// waiting time for all
void findWaitingTime(int processes[], int n, int bt[], int wt[], int quantum)
{
    int rem_bt[n];
    for (int i = 0; i < n; i++)
        rem_bt[i] = bt[i];

    int t = 0; 

    while (1)
    {
        bool done = true;

        for (int i = 0; i < n; i++)
        {
            if (rem_bt[i] > 0)
            {
                done = false; 

                if (rem_bt[i] > quantum)
                {
                    t += quantum;
                    rem_bt[i] -= quantum;
                }

                else
                {
                    t = t + rem_bt[i];

                    wt[i] = t - bt[i];

                    rem_bt[i] = 0;
                }
            }
        }

        if (done == true)
            break;
    }
}

void findTurnAroundTime(int processes[], int n, int bt[], int wt[], int tat[])
{

    for (int i = 0; i < n; i++)
        tat[i] = bt[i] + wt[i];
}

void findavgTime(int processes[], int n, int bt[], int quantum)
{
    int wt[n], tat[n], total_wt = 0, total_tat = 0;

    findWaitingTime(processes, n, bt, wt, quantum);

    findTurnAroundTime(processes, n, bt, wt, tat);

    cout << "PN\t "
         << " \tBT "
         << "  WT "
         << " \tTAT\n";

    for (int i = 0; i < n; i++)
    {
        total_wt = total_wt + wt[i];
        total_tat = total_tat + tat[i];
        cout << " " << i + 1 << "\t\t" << bt[i] << "\t " << wt[i] << "\t\t " << tat[i] << endl;
    }

    cout << "Average waiting time = " << (float)total_wt / (float)n;
    cout << "\nAverage turn around time = " << (float)total_tat / (float)n;
}

int main()
{
    // // process id's
    // int processes[] = {1, 2, 3};
    // int n = sizeof processes / sizeof processes[0];

    // // Burst time of all processes
    // int burst_time[] = {10, 5, 8};

    // // Time quantum
    // int quantum = 2;
    // findavgTime(processes, n, burst_time, quantum);
    // return 0;



    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int processes[n], burst_time[n];

    for (int i = 0; i < n; i++)
    {
        processes[i] = i + 1;
        cout << "Enter Burst Time for P" << processes[i] << ": ";
        cin >> burst_time[i];
    }

    int quantum;
    cout << "Enter Time Quantum: ";
    cin >> quantum;

    findavgTime(processes, n, burst_time, quantum);
    return 0;
}