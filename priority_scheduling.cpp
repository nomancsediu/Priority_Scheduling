#include <bits/stdc++.h>
using namespace std;

int global_timer = 0;

struct process
{
    string p_id;
    int at, bt, priority;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int original_bt;
};

bool compareProcesses(const process &a, const process &b)
{
    if (a.priority != b.priority)
    {
        return a.priority < b.priority;
    }
    if (a.at != b.at)
    {
        return a.at < b.at;
    }
    return a.bt < b.bt;
}

void process_exe(process &p)
{
    global_timer += p.bt;
    p.completion_time = global_timer;
    p.turnaround_time = p.completion_time - p.at;
    p.waiting_time = p.turnaround_time - p.original_bt;
    p.bt = 0;
}

int main()
{
    vector<process> processes =
        {
            {"P1", 3, 2, 1},
            {"P2", 5, 1, 3},
            {"P3", 6, 7, 4},
            {"P4", 3, 3, 1}};

    int n = processes.size();

    for (int i = 0; i < n; ++i)
    {
        processes[i].original_bt = processes[i].bt;
    }

    vector<process> completed_processes;

    while (completed_processes.size() < n)
    {
        vector<process> ready_queue;

        for (int i = 0; i < n; ++i)
        {
            if (processes[i].at <= global_timer && processes[i].bt > 0)
            {
                ready_queue.push_back(processes[i]);
            }
        }

        if (!ready_queue.empty())
        {
            sort(ready_queue.begin(), ready_queue.end(), compareProcesses);

            process &selected_process_in_ready_queue = ready_queue[0];

            int original_index = -1;
            for (int i = 0; i < n; ++i)
            {
                if (processes[i].p_id == selected_process_in_ready_queue.p_id)
                {
                    original_index = i;
                    break;
                }
            }

            process_exe(processes[original_index]);
            completed_processes.push_back(processes[original_index]);
            cout << processes[original_index].p_id << " Execution done at " << global_timer << endl;
        }
        else
        {
            global_timer++;
            cout << "CPU Idle. Time passed: " << global_timer << endl;
        }
    }

    cout << "\nProcess Scheduling Done. Final Results:\n";
    cout << "-----------------------------------------------------------------------------------\n";
    cout << left << setw(10) << "Process ID"
         << setw(15) << "Arrival Time"
         << setw(15) << "Burst Time"
         << setw(10) << "Priority"
         << setw(18) << "Completion Time"
         << setw(18) << "Turnaround Time"
         << setw(15) << "Waiting Time" << endl;
    cout << "-----------------------------------------------------------------------------------\n";

    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    sort(completed_processes.begin(), completed_processes.end(), [](const process &a, const process &b)
         { return a.p_id < b.p_id; });

    for (const auto &p : completed_processes)
    {
        cout << left << setw(10) << p.p_id
             << setw(15) << p.at
             << setw(15) << p.original_bt
             << setw(10) << p.priority
             << setw(18) << p.completion_time
             << setw(18) << p.turnaround_time
             << setw(15) << p.waiting_time << endl;
        total_waiting_time += p.waiting_time;
        total_turnaround_time += p.turnaround_time;
    }

    cout << "-----------------------------------------------------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << total_waiting_time / n << endl;
    cout << "Average Turnaround Time: " << total_turnaround_time / n << endl;

    return 0;
}