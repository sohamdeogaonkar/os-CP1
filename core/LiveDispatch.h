#ifndef LIVEDISPATCH_H
#define LIVEDISPATCH_H

#include "Process.h"
#include "Doctor.h"
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>

using namespace std;

struct TriageCompare {
    bool operator()(const Process& a, const Process& b) const {
        if (a.priority != b.priority) return a.priority > b.priority;
        return a.arrival_time > b.arrival_time;
    }
};

inline void runLiveDispatch(vector<Process> patients, const vector<Doctor>& active_doctors) {
    if (patients.empty() || active_doctors.empty()) {
        cout << "\n  Need at least 1 patient and 1 on-duty doctor to run live dispatch.\n";
        return;
    }

    priority_queue<Process, vector<Process>, TriageCompare> triage_queue;
    for (int i = 0; i < (int)patients.size(); ++i) {
        triage_queue.push(patients[i]);
    }

    mutex q_mutex;
    mutex log_mutex;
    int treated_count = 0;

    cout << "\n── Live Multithreaded ER Dispatch (1 min = 40 ms) ──────────────\n";
    cout << "  Active Doctor Threads: " << active_doctors.size()
         << " | Patients in Triage Queue: " << patients.size() << "\n\n";

    auto doctor_worker = [&](Doctor doc) {
        while (true) {
            Process p;
            {
                lock_guard<mutex> lock(q_mutex);
                if (triage_queue.empty()) break;
                p = triage_queue.top();
                triage_queue.pop();
            }

            {
                lock_guard<mutex> lock(log_mutex);
                cout << "  [START] " << doc.name << " (" << doc.department << ") -> "
                     << p.id << " " << p.name << " [" << p.condition
                     << ", Triage " << p.priority << ", " << p.burst_time << "m]\n";
            }

            this_thread::sleep_for(chrono::milliseconds(p.burst_time * 40));

            {
                lock_guard<mutex> lock(log_mutex);
                treated_count++;
                cout << "  [DONE ] " << doc.name << " finished " << p.id
                     << " (" << p.name << ")\n";
            }
        }
    };

    vector<thread> threads;
    for (int i = 0; i < (int)active_doctors.size(); ++i) {
        threads.push_back(thread(doctor_worker, active_doctors[i]));
    }
    for (int i = 0; i < (int)threads.size(); ++i) {
        threads[i].join();
    }

    cout << "\n  All " << treated_count << " patients treated across "
         << active_doctors.size() << " doctor threads.\n";
}

#endif
