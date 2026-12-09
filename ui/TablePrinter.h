#ifndef TABLEPRINTER_H
#define TABLEPRINTER_H

#include "../core/SimulationResult.h"
#include "../core/Doctor.h"
#include <iostream>
#include <iomanip>

using namespace std;

class TablePrinter {
public:
    static void printTable(const SimulationResult& res, const vector<Doctor>& doctors = {}) {
        bool multi = (res.num_cores > 1);
        cout << "\n";
        cout << "  ┌────────┬──────────┬────────┬───────┬────────" << (multi ? "┬────────────" : "") << "┬───────┬────────┬────────┬────────┬────────┐\n";
        cout << "  │  PID   │ Name     │  Arr   │ Treat │ Triage " << (multi ? "│ Doctor     " : "") << "│ Start │  Done  │  Stay  │  Wait  │ First  │\n";
        cout << "  ├────────┼──────────┼────────┼───────┼────────" << (multi ? "┼────────────" : "") << "┼───────┼────────┼────────┼────────┼────────┤\n";

        for (const auto& p : res.processes) {
            cout << "  │ " << left << setw(6) << p.id.substr(0, 6)
                 << " │ " << left << setw(8) << p.name.substr(0, 8)
                 << " │ " << right << setw(6) << p.arrival_time
                 << " │ " << right << setw(5) << p.burst_time
                 << " │ " << right << setw(6) << p.priority;
            if (multi) {
                string d_str = "-";
                if (p.assigned_core >= 0 && p.assigned_core < static_cast<int>(doctors.size())) {
                    d_str = doctors[p.assigned_core].name.substr(0, 10);
                } else if (p.assigned_core >= 0) {
                    d_str = "Doc " + to_string(p.assigned_core);
                }
                cout << " │ " << left << setw(10) << d_str;
            }
            cout << " │ " << right << setw(5) << p.start_time
                 << " │ " << right << setw(6) << p.completion_time
                 << " │ " << right << setw(6) << p.turnaround_time
                 << " │ " << right << setw(6) << p.waiting_time
                 << " │ " << right << setw(6) << p.response_time << " │\n";
        }
        cout << "  └────────┴──────────┴────────┴───────┴────────" << (multi ? "┴────────────" : "") << "┴───────┴────────┴────────┴────────┴────────┘\n";
        cout << "  (Arr=Arrival, Treat=Treatment, Stay=Turnaround, Wait=Waiting, First=Response Time in mins)\n";
    }

    static void printSummary(const SimulationResult& res) {
        cout << "\n── ER Performance Summary ───────────────────────────────────────\n";
        cout << fixed << setprecision(2);
        cout << "  • Triage Policy:              " << res.algorithm_name << "\n";
        if (res.time_quantum > 0) cout << "  • Doctor Time Slice (Quantum):" << " " << res.time_quantum << " mins\n";
        cout << "  • Active Doctors (Cores):     " << res.num_cores << "\n";
        cout << "  • Total Shift Duration:       " << res.total_time << " mins\n";
        cout << "  • Avg Patient Stay (TAT):     " << res.avg_turnaround_time << " mins\n";
        cout << "  • Avg Waiting Time (WT):      " << res.avg_waiting_time << " mins\n";
        cout << "  • Avg First-Seen Time (RT):   " << res.avg_response_time << " mins\n";
    }

    static void printComparison(const vector<SimulationResult>& results) {
        cout << "\n";
        cout << "╔══════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "║ TRIAGE POLICY COMPARISON                                                     ║\n";
        cout << "╚══════════════════════════════════════════════════════════════════════════════╝\n";
        cout << "  ┌────────────────────────────────┬─────────┬─────────┬─────────┬──────────┐\n";
        cout << "  │ Triage Policy                  │ Avg WT  │ Avg TAT │ Avg RT  │ Total    │\n";
        cout << "  ├────────────────────────────────┼─────────┼─────────┼─────────┼──────────┤\n";

        size_t best_wt = 0, best_rt = 0;
        for (size_t i = 0; i < results.size(); ++i) {
            const auto& r = results[i];
            if (r.avg_waiting_time < results[best_wt].avg_waiting_time) best_wt = i;
            if (r.avg_response_time < results[best_rt].avg_response_time) best_rt = i;

            cout << "  │ " << left << setw(30) << r.algorithm_name.substr(0, 30)
                 << " │ " << right << fixed << setprecision(2) << setw(7) << r.avg_waiting_time
                 << " │ " << right << setw(7) << r.avg_turnaround_time
                 << " │ " << right << setw(7) << r.avg_response_time
                 << " │ " << right << setw(8) << r.total_time << " │\n";
        }
        cout << "  └────────────────────────────────┴─────────┴─────────┴─────────┴──────────┘\n";

        if (!results.empty()) {
            cout << "\n  [Recommendation]\n";
            cout << "  • Lowest Avg Waiting Time:    " << results[best_wt].algorithm_name
                 << " (" << fixed << setprecision(2) << results[best_wt].avg_waiting_time << " mins)\n";
            cout << "  • Fastest First-Seen Time:    " << results[best_rt].algorithm_name
                 << " (" << fixed << setprecision(2) << results[best_rt].avg_response_time << " mins)\n";
        }
    }
};

#endif // TABLEPRINTER_H
