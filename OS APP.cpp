// Line 69: to_lower_text()
// Line 76: to_int()
// Line 92: add_segment()
// Line 118: print_gantt()
// Line 191: print_scheduling_results()
// Line 233: run_non_preemptive()
// Line 287: FCFS()
// Line 295: SJF()
// Line 303: priority_non_preemptive()
// Line 311: run_preemptive()
// Line 365: SRTF()
// Line 378: priority_preemptive()
// Line 390: add_arrivals_to_queue()
// Line 407: run_round_robin()
// Line 451: round_robin()
// Line 475: display_processes()
// Line 496: find_process()
// Line 504: add_process()
// Line 528: delete_process_by_id()
// Line 549: modify_process()
// Line 570: run_memory_allocation()
// Line 651: add_memory_block()
// Line 667: add_memory_request()
// Line 683: display_memory()
// Line 706: reset_memory()
// Line 712: print_resource_header()
// Line 725: clear_input_line()
// Line 734: banker_algorithm()
// Line 926: print_help()
// Line 950: command_loop()
// Line 1171: main()

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

const int MAX_PROCESSES = 7;
const int MAX_SEGMENTS = 100;
const int MAX_MEMORY_ITEMS = 9;
const int MAX_RESOURCES = 5;

struct Process
{
    int id, at, bt, priority;
};

struct Segment
{
    int pid, start, end;
};

Process processes[MAX_PROCESSES];
int process_count = 0;

Segment gantt[MAX_SEGMENTS];
int gantt_count = 0;

string current_algorithm = "FCFS";

int memory_blocks[MAX_MEMORY_ITEMS];
int memory_requests[MAX_MEMORY_ITEMS];
int block_count = 0;
int request_count = 0;

string to_lower_text(string s)
{
    for (int i = 0; i < (int)s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool to_int(const string &s, int &out)
{
    if (s.empty())
        return false;
    int i = 0;
    if (s[0] == '-' || s[0] == '+')
        i = 1;
    if (i >= (int)s.size())
        return false;
    for (int k = i; k < (int)s.size(); k++)
        if (!isdigit((unsigned char)s[k]))
            return false;
    out = stoi(s);
    return true;
}

void add_segment(int pid, int start, int finish)
{
    if (start >= finish)
        return;

    if (gantt_count > 0 &&
        gantt[gantt_count - 1].pid == pid &&
        gantt[gantt_count - 1].end == start)
    {
        gantt[gantt_count - 1].end = finish;
        return;
    }

    if (gantt_count < MAX_SEGMENTS)
    {
        gantt[gantt_count].pid = pid;
        gantt[gantt_count].start = start;
        gantt[gantt_count].end = finish;
        gantt_count++;
    }
    else
    {
        cout << "Gantt chart is full.\n";
    }
}

void print_gantt()
{
    cout << "\n========== GANTT CHART ==========\n";

    if (gantt_count == 0)
    {
        cout << "No execution segments.\n";
        return;
    }

    cout << "Gantt Chart - " << current_algorithm << "\n\n";

    int widths[MAX_SEGMENTS];
    int total_width = 0;

    for (int i = 0; i < gantt_count; i++)
    {
        string label = (gantt[i].pid == -1) ? "IDLE" : "P" + to_string(gantt[i].pid);

        int duration_width = (gantt[i].end - gantt[i].start) * 4;
        int width = max(duration_width, (int)label.size() + 2);
        width = max(width, (int)to_string(gantt[i].end).size());

        widths[i] = width;
        total_width += width + 1;
    }

    for (int i = 0; i < gantt_count; i++)
    {
        cout << "+";
        cout << string(widths[i], '-');
    }
    cout << "+\n";

    for (int i = 0; i < gantt_count; i++)
    {
        string label = (gantt[i].pid == -1) ? "IDLE" : "P" + to_string(gantt[i].pid);

        int spaces = widths[i] - (int)label.size();
        cout << "|" << string(spaces / 2, ' ') << label << string(spaces - spaces / 2, ' ');
    }
    cout << "|\n";

    for (int i = 0; i < gantt_count; i++)
    {
        cout << "+";
        cout << string(widths[i], '-');
    }
    cout << "+\n";

    string time_line(total_width + (int)to_string(gantt[gantt_count - 1].end).size(), ' ');
    int position = 0;

    auto put_time = [&](int pos, int value)
    {
        string value_text = to_string(value);
        for (int j = 0; j < (int)value_text.size() && pos + j < (int)time_line.size(); j++)
        {
            time_line[pos + j] = value_text[j];
        }
    };

    put_time(0, gantt[0].start);

    for (int i = 0; i < gantt_count; i++)
    {
        position += widths[i] + 1;
        put_time(position, gantt[i].end);
    }

    cout << time_line << "\n";
}

void print_scheduling_results(const string &algorithm)
{
    current_algorithm = algorithm;

    int completion[MAX_PROCESSES] = {0};

    for (int i = 0; i < gantt_count; i++)
    {
        int pid = gantt[i].pid;
        if (pid != -1 && pid >= 1 && pid <= process_count)
        {
            completion[pid - 1] = gantt[i].end;
        }
    }

    double total_wt = 0, total_tat = 0;

    cout << "\n========== " << algorithm << " RESULTS ==========\n";
    cout << left << setw(10) << "Process" << setw(8) << "AT" << setw(8) << "BT" << setw(8) << "CT" << setw(8) << "WT" << setw(8) << "TAT" << "\n";

    for (int i = 0; i < process_count; i++)
    {
        int ct = completion[processes[i].id - 1];
        int tat = ct - processes[i].at;
        int wt = tat - processes[i].bt;

        total_wt += wt;
        total_tat += tat;

        cout << left << setw(10) << ("P" + to_string(processes[i].id)) << setw(8) << processes[i].at << setw(8) << processes[i].bt << setw(8) << ct << setw(8) << wt << setw(8) << tat << "\n";
    }

    cout << fixed << setprecision(2);
    if (process_count > 0)
    {
        cout << "\nAverage Waiting Time    = " << total_wt / process_count << "\n";
        cout << "Average Turnaround Time = " << total_tat / process_count << "\n";
    }
    cout << defaultfloat;

    print_gantt();
}
void run_non_preemptive(bool done[], int time, int completed, int mode)
{
    while (completed < process_count)
    {
        int chosen = -1;

        for (int i = 0; i < process_count; i++)
        {
            if (done[i] || processes[i].at > time)
                continue;

            if (chosen == -1)
            {
                chosen = i;
            }
            else if (mode == 0)
            {
                if (processes[i].at < processes[chosen].at)
                    chosen = i;
            }
            else if (mode == 1)
            {
                if (processes[i].bt < processes[chosen].bt)
                    chosen = i;
            }
            else
            {
                if (processes[i].priority < processes[chosen].priority)
                    chosen = i;
            }
        }

        if (chosen == -1)
        {
            int next_arrival = 1000000000;
            for (int i = 0; i < process_count; i++)
            {
                if (!done[i])
                    next_arrival = min(next_arrival, processes[i].at);
            }

            add_segment(-1, time, next_arrival);
            time = next_arrival;
            continue;
        }

        int finish = time + processes[chosen].bt;
        add_segment(processes[chosen].id, time, finish);
        done[chosen] = true;
        completed++;
        time = finish;
    }
}

void FCFS()
{
    gantt_count = 0;
    bool done[MAX_PROCESSES] = {false};
    run_non_preemptive(done, 0, 0, 0);
    print_scheduling_results("FCFS");
}

void SJF()
{
    gantt_count = 0;
    bool done[MAX_PROCESSES] = {false};
    run_non_preemptive(done, 0, 0, 1);
    print_scheduling_results("SJF");
}

void priority_non_preemptive()
{
    gantt_count = 0;
    bool done[MAX_PROCESSES] = {false};
    run_non_preemptive(done, 0, 0, 2);
    print_scheduling_results("Priority Non-Preemptive");
}

void run_preemptive(int remaining[], bool done[], int time, int completed, bool priority_mode)
{
    while (completed < process_count)
    {
        int chosen = -1;

        for (int i = 0; i < process_count; i++)
        {
            if (done[i] || processes[i].at > time)
                continue;

            if (chosen == -1)
            {
                chosen = i;
            }
            else if (priority_mode)
            {
                if (processes[i].priority < processes[chosen].priority)
                    chosen = i;
            }
            else
            {
                if (remaining[i] < remaining[chosen])
                    chosen = i;
            }
        }

        if (chosen == -1)
        {
            int next_arrival = 1000000000;
            for (int i = 0; i < process_count; i++)
            {
                if (!done[i])
                    next_arrival = min(next_arrival, processes[i].at);
            }

            add_segment(-1, time, next_arrival);
            time = next_arrival;
            continue;
        }

        add_segment(processes[chosen].id, time, time + 1);
        remaining[chosen]--;

        if (remaining[chosen] == 0)
        {
            done[chosen] = true;
            completed++;
        }

        time++;
    }
}

void SRTF()
{
    gantt_count = 0;
    int remaining[MAX_PROCESSES];
    bool done[MAX_PROCESSES] = {false};

    for (int i = 0; i < process_count; i++)
        remaining[i] = processes[i].bt;

    run_preemptive(remaining, done, 0, 0, false);
    print_scheduling_results("SRTF");
}

void priority_preemptive()
{
    gantt_count = 0;
    int remaining[MAX_PROCESSES];
    bool done[MAX_PROCESSES] = {false};

    for (int i = 0; i < process_count; i++)
        remaining[i] = processes[i].bt;
    run_preemptive(remaining, done, 0, 0, true);
    print_scheduling_results("Priority Preemptive");
}

void add_arrivals_to_queue(int ready[], int &rear, int &count, bool added[], int time)
{
    for (int i = 0; i < process_count; i++)
    {
        if (!added[i] && processes[i].at <= time)
        {
            if (count < MAX_PROCESSES)
            {
                ready[rear] = i;
                rear = (rear + 1) % MAX_PROCESSES;
                count++;
                added[i] = true;
            }
        }
    }
}

void run_round_robin(int ready[], int &front, int &rear, int &count, int remaining[], bool added[], int time, int completed, int quantum)
{
    while (completed < process_count)
    {
        if (count == 0)
        {
            int next_arrival = 1000000000;
            for (int i = 0; i < process_count; i++)
            {
                if (!added[i])
                    next_arrival = min(next_arrival, processes[i].at);
            }

            add_segment(-1, time, next_arrival);
            time = next_arrival;
            add_arrivals_to_queue(ready, rear, count, added, time);
            continue;
        }

        int i = ready[front];
        front = (front + 1) % MAX_PROCESSES;
        count--;
        int run_time = min(quantum, remaining[i]);

        add_segment(processes[i].id, time, time + run_time);
        remaining[i] -= run_time;

        int new_time = time + run_time;
        add_arrivals_to_queue(ready, rear, count, added, new_time);

        if (remaining[i] > 0 && count < MAX_PROCESSES)
        {
            ready[rear] = i;
            rear = (rear + 1) % MAX_PROCESSES;
            count++;
        }

        if (remaining[i] == 0)
            completed++;

        time = new_time;
    }
}

void round_robin(int quantum)
{
    if (quantum <= 0)
    {
        cout << "Time quantum must be greater than zero.\n";
        return;
    }

    gantt_count = 0;

    int ready[MAX_PROCESSES];
    int front = 0, rear = 0, count = 0;
    int remaining[MAX_PROCESSES];
    bool added[MAX_PROCESSES] = {false};

    for (int i = 0; i < process_count; i++)
        remaining[i] = processes[i].bt;

    add_arrivals_to_queue(ready, rear, count, added, 0);
    run_round_robin(ready, front, rear, count, remaining, added, 0, 0, quantum);

    print_scheduling_results("Round Robin (Q = " + to_string(quantum) + ")");
}

void display_processes()
{
    cout << "\n========== PROCESS TABLE ==========\n";

    if (process_count == 0)
    {
        cout << "No processes found.\n";
        return;
    }

    cout << left << setw(10) << "Process" << setw(15) << "Arrival Time" << setw(15) << "Burst Time" << setw(10) << "Priority" << "\n";

    cout << "--------------------------------------------------\n";

    for (int i = 0; i < process_count; i++)
    {
        cout << left << setw(10) << ("P" + to_string(processes[i].id)) << setw(15) << processes[i].at << setw(15) << processes[i].bt << setw(10) << processes[i].priority << "\n";
    }
    cout << "--------------------------------------------------\n";
}

int find_process(int id)
{
    for (int i = 0; i < process_count; i++)
        if (processes[i].id == id)
            return i;
    return -1;
}

void add_process(int at, int bt, int priority)
{
    if (process_count >= MAX_PROCESSES)
    {
        cout << "Process table is full.\n";
        return;
    }
    if (at < 0 || bt <= 0 || priority < 0)
    {
        cout << "Invalid values. Arrival and priority must be 0 or more, burst must be 1 or more.\n";
        return;
    }

    Process x;
    x.id = process_count + 1;
    x.at = at;
    x.bt = bt;
    x.priority = priority;

    processes[process_count++] = x;

    cout << "[OK] Process P" << x.id << " added (AT = " << x.at << ", BT = " << x.bt << ", Priority = " << x.priority << ")\n";
}

void delete_process_by_id(int id)
{
    int position = find_process(id);

    if (position == -1)
    {
        cout << "Process P" << id << " not found.\n";
        return;
    }

    for (int i = position; i < process_count - 1; i++)
        processes[i] = processes[i + 1];

    process_count--;

    for (int i = 0; i < process_count; i++)
        processes[i].id = i + 1;

    cout << "[OK] Process P" << id << " deleted.\n";
}

void modify_process(int id, int at, int bt, int priority)
{
    int position = find_process(id);

    if (position == -1)
    {
        cout << "Process P" << id << " not found.\n";
        return;
    }
    if (at < 0 || bt <= 0 || priority < 0)
    {
        cout << "Invalid values. Arrival and priority must be 0 or more, burst must be 1 or more.\n";
        return;
    }

    processes[position].at = at;
    processes[position].bt = bt;
    processes[position].priority = priority;

    cout << "[OK] Process P" << id << " updated (AT = " << at << ", BT = " << bt << ", Priority = " << priority << ")\n";
}
void run_memory_allocation(int method)
{
    if (block_count == 0 || request_count == 0)
    {
        cout << "Enter memory blocks and requests first.\n";
        return;
    }

    int remaining[MAX_MEMORY_ITEMS];
    int allocation[MAX_MEMORY_ITEMS];

    for (int i = 0; i < block_count; i++)
        remaining[i] = memory_blocks[i];

    for (int i = 0; i < request_count; i++)
        allocation[i] = -1;

    for (int i = 0; i < request_count; i++)
    {
        int chosen = -1;

        for (int j = 0; j < block_count; j++)
        {
            if (remaining[j] < memory_requests[i])
                continue;

            if (method == 0)
            {
                chosen = j;
                break;
            }
            if (chosen == -1)
            {
                chosen = j;
            }
            else if (method == 1)
            {
                if (remaining[j] < remaining[chosen])
                    chosen = j;
            }
            else
            {
                if (remaining[j] > remaining[chosen])
                    chosen = j;
            }
        }

        if (chosen != -1)
        {
            allocation[i] = chosen;
            remaining[chosen] -= memory_requests[i];
        }
    }

    string title = (method == 0) ? "FIRST FIT" : (method == 1) ? "BEST FIT"
                                                               : "WORST FIT";

    cout << "\n========== " << title << " ==========\n";
    cout << left << setw(12) << "Request" << setw(18) << "Memory Needed" << setw(18) << "Allocated Block" << "Status\n";

    for (int i = 0; i < request_count; i++)
    {
        cout << left << setw(12) << ("R" + to_string(i + 1)) << setw(18) << memory_requests[i];

        if (allocation[i] == -1)
        {
            cout << setw(18) << "Not allocated" << "Not enough space\n";
        }
        else
        {
            cout << setw(18) << ("Block " + to_string(allocation[i] + 1)) << "Allocated\n";
        }
    }

    cout << "\nRemaining space in each block:\n";
    for (int i = 0; i < block_count; i++)
    {
        cout << "Block " << i + 1 << ": " << remaining[i] << "\n";
    }
}

void add_memory_block(int size)
{
    if (size <= 0)
    {
        cout << "Block size must be positive.\n";
        return;
    }
    if (block_count >= MAX_MEMORY_ITEMS)
    {
        cout << "Too many blocks. Maximum is " << MAX_MEMORY_ITEMS << ".\n";
        return;
    }
    memory_blocks[block_count++] = size;
    cout << "[OK] Block " << block_count << " added (size = " << size << ")\n";
}

void add_memory_request(int size)
{
    if (size <= 0)
    {
        cout << "Request size must be positive.\n";
        return;
    }
    if (request_count >= MAX_MEMORY_ITEMS)
    {
        cout << "Too many requests. Maximum is " << MAX_MEMORY_ITEMS << ".\n";
        return;
    }
    memory_requests[request_count++] = size;
    cout << "[OK] Request " << request_count << " added (needs = " << size << ")\n";
}

void display_memory()
{
    cout << "\n========== MEMORY STATE ==========\n";

    if (block_count == 0 && request_count == 0)
    {
        cout << "No blocks and no requests yet.\n";
        return;
    }

    cout << "Blocks:\n";
    if (block_count == 0)
        cout << "  (none)\n";
    for (int i = 0; i < block_count; i++)
        cout << "  Block " << i + 1 << ": " << memory_blocks[i] << "\n";

    cout << "Requests:\n";
    if (request_count == 0)
        cout << "  (none)\n";
    for (int i = 0; i < request_count; i++)
        cout << "  R" << i + 1 << ": " << memory_requests[i] << "\n";
}

void reset_memory()
{
    block_count = 0;
    request_count = 0;
    cout << "[OK] Memory state cleared.\n";
}
void print_resource_header(int m, bool indent = true)
{
    if (indent)
        cout << "    ";
    for (int j = 0; j < m; j++)
    {
        cout << (char)('A' + j);
        if (j != m - 1)
            cout << " ";
    }
    cout << "\n";
}

void clear_input_line()
{
    if (cin)
    {
        string dummy;
        getline(cin, dummy);
    }
}

void banker_algorithm()
{
    string input;
    int n = 0, m = 0;

    cout << "\n========== BANKER'S ALGORITHM ==========\n";
    cout << "Enter number of processes: ";

    cin >> input;
    while (!to_int(input, n))
    {
        cout << "please enter a number: ";
        cin >> input;
    }

    cout << "Enter number of resource types: ";

    cin >> input;
    while (!to_int(input, m))
    {
        cout << "please enter a number: ";
        cin >> input;
    }

    if (n <= 0 || m <= 0 || n > MAX_PROCESSES || m > MAX_RESOURCES)
    {
        cout << "Invalid dimensions. Maximum is " << MAX_PROCESSES << " processes and " << MAX_RESOURCES << " resource types.\n";
        clear_input_line();
        return;
    }

    int allocation[MAX_PROCESSES][MAX_RESOURCES] = {};
    int maximum[MAX_PROCESSES][MAX_RESOURCES] = {};
    int need[MAX_PROCESSES][MAX_RESOURCES] = {};
    int available[MAX_RESOURCES] = {};

    cout << "\nEnter Allocation Matrix:\n";
    print_resource_header(m);
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++)
        {
            cin >> input;
            while (!to_int(input, allocation[i][j]))
            {
                cout << "please enter a number: ";
                cin >> input;
            }
            if (allocation[i][j] < 0)
            {
                cout << "Values cannot be negative.\n";
                clear_input_line();
                return;
            }
        }
    }

    cout << "\nEnter Maximum Matrix:\n";
    print_resource_header(m);
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++)
        {

            cin >> input;
            while (!to_int(input, maximum[i][j]))
            {
                cout << "please enter a number: ";
                cin >> input;
            }

            if (maximum[i][j] < allocation[i][j])
            {
                cout << "Maximum cannot be less than Allocation.\n";
                clear_input_line();
                return;
            }

            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    cout << "\nEnter Available Resources:\n";
    print_resource_header(m, false);
    for (int j = 0; j < m; j++)
    {
        cin >> input;
        while (!to_int(input, available[j]))
        {
            cout << "please enter a number: ";
            cin >> input;
        }

        if (available[j] < 0)
        {
            cout << "Available values cannot be negative.\n";
            clear_input_line();
            return;
        }
    }

    cout << "\nNeed Matrix:\n";
    print_resource_header(m);
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++)
            cout << need[i][j] << " ";
        cout << "\n";
    }

    int work[MAX_RESOURCES];
    bool finish[MAX_PROCESSES] = {false};
    int safe_sequence[MAX_PROCESSES];
    int safe_count = 0;

    for (int j = 0; j < m; j++)
        work[j] = available[j];

    cout << "\nAvailable (Work):\n";
    cout << "    ";
    for (int j = 0; j < m; j++)
        cout << setw(4) << (char)('A' + j);
    cout << "\n    ";
    for (int j = 0; j < m; j++)
        cout << setw(4) << work[j];
    cout << "\n";

    bool progress = true;

    while (safe_count < n && progress)
    {
        progress = false;

        for (int i = 0; i < n; i++)
        {
            if (finish[i])
                continue;

            bool can_finish = true;

            for (int j = 0; j < m; j++)
            {
                if (need[i][j] > work[j])
                {
                    can_finish = false;
                    break;
                }
            }

            if (can_finish)
            {
                for (int j = 0; j < m; j++)
                    work[j] += allocation[i][j];

                cout << left << setw(4) << ("P" + to_string(i) + ":") << right;
                for (int j = 0; j < m; j++)
                    cout << setw(4) << work[j];
                cout << "\n";

                finish[i] = true;
                safe_sequence[safe_count] = i;
                safe_count++;
                progress = true;
            }
        }
    }

    if (safe_count == n)
    {
        cout << "\nSystem is in a SAFE STATE.\n";
        cout << "Safe Sequence: ";

        for (int i = 0; i < safe_count; i++)
        {
            cout << "P" << safe_sequence[i];
            if (i != safe_count - 1)
                cout << " -> ";
        }
        cout << "\n";
    }
    else
    {
        cout << "\nSystem is NOT in a safe state.\n";
        cout << "No complete safe sequence was found.\n";
    }

    clear_input_line();
}

void print_help()
{
    cout << "\n========== AVAILABLE COMMANDS ==========\n";
    cout << "add process (arrival) (burst) [priority]   add a new process\n";
    cout << "add block <size>                           add a memory block\n";
    cout << "add request <size>                         add a memory request\n";
    cout << "modify process (id) (arrival) (burst) [pr] change an existing process\n";
    cout << "delete process (id)                        remove a process\n";
    cout << "run FCFS                                   First Come First Serve\n";
    cout << "run SJF                                    Shortest Job First\n";
    cout << "run SRTF                                   Shortest Remaining Time First\n";
    cout << "run Priority                               Priority (non-preemptive)\n";
    cout << "run PriorityP                              Priority (preemptive)\n";
    cout << "run RR <quantum>                           Round Robin\n\n";
    cout << "run FirstFit | BestFit | WorstFit          memory allocation\n";
    cout << "\ndisplay processes                          show the process table\n";
    cout << "display memory                             show blocks and requests\n";
    cout << "reset memory                               clear memory data\n\n";
    cout << "banker                                     Banker's Algorithm\n\n";
    cout << "help                                       show this list\n";
    cout << "exit or quit                               close the program\n";
    cout << "=========================================\n";
}

void command_loop()
{
    string line;

    while (true)
    {
        cout << "\nos_processes--> ";

        if (!getline(cin, line))
            return;

        istringstream stream(line);
        string t[12];
        int tc = 0;
        string word;
        while (stream >> word && tc < 12)
        {
            t[tc] = word;
            tc++;
        }
        if (tc == 0)
            continue;

        string cmd = to_lower_text(t[0]);

        if (cmd == "exit" || cmd == "quit")
        {
            cout << "Program closed.\n";
            return;
        }

        if (cmd == "help")
        {
            print_help();
            continue;
        }

        if (cmd == "add")
        {
            string what = (tc >= 2 && tc <= 5) ? to_lower_text(t[1]) : "";

            if (what == "process")
            {
                int at, bt, pri = 0;
                if (tc < 4 || tc > 5 || !to_int(t[2], at) || !to_int(t[3], bt) || (tc == 5 && !to_int(t[4], pri)))
                {
                    cout << "Usage: add process <arrival> <burst> [priority]\n";
                    continue;
                }
                add_process(at, bt, pri);
                continue;
            }

            if (what == "block")
            {
                int size;
                if (tc < 3 || !to_int(t[2], size))
                {
                    cout << "Usage: add block <size>\n";
                    continue;
                }
                add_memory_block(size);
                continue;
            }

            if (what == "request")
            {
                int size;
                if (tc < 3 || !to_int(t[2], size))
                {
                    cout << "Usage: add request <size>\n";
                    continue;
                }
                add_memory_request(size);
                continue;
            }

            cout << "Usage: add process <arrival> <burst> [priority]\n";
            continue;
        }

        if (cmd == "modify")
        {
            int id, at, bt, pri = 0;
            if (tc < 5 || tc > 6 || to_lower_text(t[1]) != "process" || !to_int(t[2], id) || !to_int(t[3], at) || !to_int(t[4], bt) || (tc == 6 && !to_int(t[5], pri)))
            {
                cout << "Usage: modify process <id> <arrival> <burst> [priority]\n";
                continue;
            }
            modify_process(id, at, bt, pri);
            continue;
        }

        if (cmd == "delete")
        {
            int id;
            if (tc < 3 || to_lower_text(t[1]) != "process" || !to_int(t[2], id))
            {
                cout << "Usage: delete process <id>\n";
                continue;
            }
            if (process_count == 0)
            {
                cout << "No processes to delete.\n";
                continue;
            }
            delete_process_by_id(id);
            continue;
        }

        if (cmd == "display")
        {
            string what = (tc >= 2) ? to_lower_text(t[1]) : "";
            if (what == "processes")
            {
                display_processes();
                continue;
            }
            if (what == "memory")
            {
                display_memory();
                continue;
            }
            cout << "Usage: display processes | display memory\n";
            continue;
        }

        if (cmd == "reset")
        {
            if (tc >= 2 && to_lower_text(t[1]) == "memory")
            {
                reset_memory();
                continue;
            }
            cout << "Usage: reset memory\n";
            continue;
        }

        if (cmd == "run")
        {
            if (tc < 2)
            {
                cout << "Usage: run <algorithm>\n";
                continue;
            }

            string a = to_lower_text(t[1]);

            if (a == "firstfit")
            {
                run_memory_allocation(0);
                continue;
            }
            if (a == "bestfit")
            {
                run_memory_allocation(1);
                continue;
            }
            if (a == "worstfit")
            {
                run_memory_allocation(2);
                continue;
            }

            if (process_count == 0)
            {
                cout << "Add processes first.\n";
                continue;
            }

            if (a == "fcfs")
            {
                FCFS();
                continue;
            }
            if (a == "sjf")
            {
                SJF();
                continue;
            }
            if (a == "srtf")
            {
                SRTF();
                continue;
            }
            if (a == "priority")
            {
                priority_non_preemptive();
                continue;
            }
            if (a == "priorityp" || a == "prioritypreemptive")
            {
                priority_preemptive();
                continue;
            }
            if (a == "rr")
            {
                int q;
                if (tc < 3 || !to_int(t[2], q))
                {
                    cout << "Usage: run RR <quantum>\n";
                    continue;
                }
                round_robin(q);
                continue;
            }

            cout << "Unknown algorithm. Type help to see the algorithms.\n";
            continue;
        }

        if (cmd == "banker")
        {
            banker_algorithm();
            continue;
        }

        cout << "Unknown command. Type help to see the commands.\n";
    }
}

int main()
{
    cout << "\n============================================\n";
    cout << "          CPU SCHEDULING SIMULATOR\n";
    cout << "============================================\n";
    cout << "Type help to see the commands, exit to close.\n";

    command_loop();
    return 0;
}