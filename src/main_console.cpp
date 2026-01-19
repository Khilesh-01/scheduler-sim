#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>
#include "../include/Process.hpp"
#include "../include/Burst.hpp"
#include "../include/Simulator.hpp"

using namespace std;
using json = nlohmann::json;

vector<Process> sampleProcesses()
{
    vector<Process> ps;
    Process p1(1, 0, 1);
    p1.bursts.push_back(Burst(true, 5));
    p1.bursts.push_back(Burst(false, 3));
    p1.bursts.push_back(Burst(true, 4));

    Process p2(2, 2, 2);
    p2.bursts.push_back(Burst(true, 3));
    p2.bursts.push_back(Burst(false, 2));
    p2.bursts.push_back(Burst(true, 2));

    Process p3(3, 4, 3);
    p3.bursts.push_back(Burst(true, 4));

    ps.push_back(p1);
    ps.push_back(p2);
    ps.push_back(p3);
    return ps;
}

void printSummary(const SimulatorResult &r)
{
    cout << "\nResult: makespan=" << r.makespan
         << " CPU util=" << r.cpuUtilization
         << " throughput=" << r.throughput
         << " avgTurn=" << r.avgTurnaround
         << " avgWait=" << r.avgWaiting << "\n";
}

void printAsciiGantt(const SimulatorResult &r)
{
    cout << "\nASCII Gantt:\n";
    int n = r.makespan;
    cout << "Time : ";
    for (int t = 0; t < n; t++)
        cout << " " << t;
    cout << "\nCPU  : ";
    for (int t = 0; t < n; t++)
    {
        int pid = r.timeline[t];
        if (pid == 0)
            cout << "  -";
        else
            cout << " P" << pid;
    }
    cout << "\n";
}

Policy parsePolicy(const string &algo)
{
    string a = algo;
    for (auto &c : a)
        c = toupper(c);

    if (a == "FCFS")
        return Policy::FCFS;
    if (a == "SJF")
        return Policy::SJF;
    if (a == "SRTF")
        return Policy::SRTF;
    if (a == "RR")
        return Policy::RR;
    if (a == "PRIORITY")
        return Policy::PRIORITY;
    if (a == "MLFQ")
        return Policy::MLFQ;
    if (a == "LOTTERY")
        return Policy::LOTTERY;
    if (a == "STRIDE")
        return Policy::STRIDE;
    if (a == "EDF")
        return Policy::EDF;
    if (a == "RMS")
        return Policy::RMS;
    return Policy::FCFS;
}

std::vector<Process> loadProcessesFromJson(const std::string &path)
{
    std::ifstream f(path);
    if (!f.is_open())
        throw std::runtime_error("Cannot open file: " + path);

    nlohmann::json j;
    f >> j;

    std::vector<Process> procs;
    const auto &arr = (j.is_array() ? j : j["processes"]);
    if (!arr.is_array())
        throw std::runtime_error("Invalid JSON structure");

    for (const auto &item : arr)
    {
        // Parse PID (string or int)
        int pid = 0;
        if (item.contains("pid"))
        {
            if (item["pid"].is_number_integer())
                pid = item["pid"].get<int>();
            else if (item["pid"].is_string())
            {
                std::string s = item["pid"].get<std::string>();
                if (!s.empty() && (s[0] == 'P' || s[0] == 'p'))
                    pid = std::stoi(s.substr(1));
                else
                    pid = std::stoi(s);
            }
        }

        Process p(pid,
                  item.value("arrival", 0),
                  item.value("priority", 0));

        p.deadline = item.value("deadline", -1);
        p.period = item.value("period", 0);
        p.tickets = item.value("tickets", 1);

        if (item.contains("bursts") && item["bursts"].is_array())
        {
            for (auto &b : item["bursts"])
            {
                int val = b.is_number() ? b.get<int>() : 0;
                p.bursts.emplace_back(true, val);
            }
        }

        procs.push_back(p);
    }

    return procs;
}

int main(int argc, char *argv[])
{
    string algo;
    string processFile;
    int quantum = 2;

    // Simple argument parsing
    for (int i = 1; i < argc; ++i)
    {
        string arg = argv[i];
        if (arg == "--algo" && i + 1 < argc)
            algo = argv[++i];
        else if (arg == "--processes" && i + 1 < argc)
            processFile = argv[++i];
        else if (arg == "--quantum" && i + 1 < argc)
            quantum = stoi(argv[++i]);
    }

    vector<Process> procs;

    if (!algo.empty() && !processFile.empty())
    {
        // === Non-interactive CLI mode ===
        procs = loadProcessesFromJson(processFile);
        Policy pol = parsePolicy(algo);

        cout << "Running non-interactive simulation:\n";
        cout << "Algorithm: " << algo << " | File: " << processFile << " | Quantum: " << quantum << "\n";

        Simulator sim;
        SimulatorResult res = sim.run(procs, pol, quantum, true);
        printSummary(res);
        printAsciiGantt(res);
        return 0;
    }

    // === Interactive mode ===
    cout << "Process Scheduler - Interactive Console\n";
    cout << "Choose: 1) Sample run  2) Manual input\n";
    int choice = 1;
    if (!(cin >> choice))
        return 0;

    if (choice == 1)
        procs = sampleProcesses();
    else
    {
        cout << "Enter number of processes: ";
        int n;
        cin >> n;
        for (int i = 0; i < n; i++)
        {
            cout << "Process id: ";
            int pid;
            cin >> pid;
            cout << "Arrival time: ";
            int at;
            cin >> at;
            cout << "Priority (lower = higher): ";
            int pr;
            cin >> pr;

            cout << "Enter bursts (C:5,I:3,C:2): ";
            string line;
            cin >> ws;
            getline(cin, line);

            vector<Burst> bursts;
            stringstream ss(line);
            string token;
            while (getline(ss, token, ','))
            {
                if (token.size() < 3)
                    continue;
                char kind = token[0];
                int colon = token.find(':');
                int val = stoi(token.substr(colon + 1));
                bursts.emplace_back(kind == 'C' || kind == 'c', val);
            }

            Process p(pid, at, pr);
            p.bursts = bursts;

            cout << "Tickets (for Lottery/Stride) [default 1]: ";
            cin >> p.tickets;
            cout << "Deadline (for EDF) [-1 none]: ";
            cin >> p.deadline;
            cout << "Period (for RMS) [0 none]: ";
            cin >> p.period;

            procs.push_back(p);
        }
    }

    cout << "Select policy: 1=FCFS 2=SJF 3=SRTF 4=RR 5=Priority 6=MLFQ 7=Lottery 8=Stride 9=EDF 10=RMS\n";
    int polNum;
    cin >> polNum;
    Policy policy = static_cast<Policy>(polNum - 1);

    if (policy == Policy::RR)
    {
        cout << "Enter quantum: ";
        cin >> quantum;
    }

    Simulator sim;
    SimulatorResult res = sim.run(procs, policy, quantum, true);
    printSummary(res);
    printAsciiGantt(res);

    return 0;
}
