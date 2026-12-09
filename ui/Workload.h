#ifndef WORKLOAD_H
#define WORKLOAD_H

#include "../core/Process.h"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

class Workload {
public:
    static string triageLabel(int prio) {
        switch (prio) {
            case 1: return "1-Critical";
            case 2: return "2-Emergent";
            case 3: return "3-Urgent";
            case 4: return "4-LessUrg";
            default: return "5-Minor";
        }
    }

    static vector<Process> getPreset(int id) {
        switch (id) {
            case 1:
                return {
                    Process("ER-101", 0,  8, 3, "Aarav",  "High Fever"),
                    Process("ER-102", 1,  4, 1, "Meera",  "Cardiac Arrest"),
                    Process("ER-103", 2,  9, 4, "Rohan",  "Sprained Ankle"),
                    Process("ER-104", 3,  5, 2, "Priya",  "Asthma Attack"),
                    Process("ER-105", 4,  2, 5, "Kabir",  "Minor Cut")
                };
            case 2:
                return {
                    Process("ER-201", 0, 24, 3, "Vikram", "Deep Wound"),
                    Process("ER-202", 1,  3, 2, "Sneha",  "Allergic React"),
                    Process("ER-203", 2,  3, 1, "Arjun",  "Chest Pain"),
                    Process("ER-204", 3,  2, 4, "Neha",   "Ear Infection"),
                    Process("ER-205", 4,  4, 2, "Dev",    "Fracture")
                };
            case 3:
                return {
                    Process("ER-301", 0, 12, 2, "Suresh", "Head Trauma"),
                    Process("ER-302", 0,  8, 1, "Kavita", "Cardiac Arrest"),
                    Process("ER-303", 1, 15, 3, "Manish", "Leg Fracture"),
                    Process("ER-304", 2,  6, 2, "Divya",  "Chest Trauma"),
                    Process("ER-305", 3,  9, 4, "Nikhil", "Bruises/Shock"),
                    Process("ER-306", 4,  4, 1, "Tara",   "Airway Block"),
                    Process("ER-307", 5, 10, 3, "Amit",   "Arm Dislocat"),
                    Process("ER-308", 6,  5, 2, "Riya",   "Internal Bleed")
                };
            default:
                return getPreset(1);
        }
    }

    static void printTable(const vector<Process>& procs) {
        cout << "\n  ┌────────────┬────────────┬─────────────────┬─────────┬───────────┬────────────┐\n";
        cout << "  │ Patient ID │ Name       │ Condition       │ Arrival │ Treatment │ Triage     │\n";
        cout << "  ├────────────┼────────────┼─────────────────┼─────────┼───────────┼────────────┤\n";
        for (const auto& p : procs) {
            cout << "  │ " << left << setw(10) << p.id.substr(0, 10)
                 << " │ " << left << setw(10) << p.name.substr(0, 10)
                 << " │ " << left << setw(15) << p.condition.substr(0, 15)
                 << " │ " << right << setw(7) << p.arrival_time
                 << " │ " << right << setw(9) << p.burst_time
                 << " │ " << left << setw(10) << triageLabel(p.priority) << " │\n";
        }
        cout << "  └────────────┴────────────┴─────────────────┴─────────┴───────────┴────────────┘\n";
        cout << "  Total: " << procs.size() << " patients | Triage: 1 (Critical) is highest priority\n";
    }
};

#endif
