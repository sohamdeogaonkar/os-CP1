#ifndef MENU_H
#define MENU_H

#include "Workload.h"
#include "GanttRenderer.h"
#include "TablePrinter.h"
#include "../core/Database.h"
#include "../core/LiveDispatch.h"
#include "../schedulers/Scheduler.h"

using namespace std;

namespace Menu {
    inline vector<Doctor> getActiveDoctors(const vector<Doctor>& all_docs) {
        vector<Doctor> active;
        for (int i = 0; i < (int)all_docs.size(); ++i) {
            if (all_docs[i].on_duty) active.push_back(all_docs[i]);
        }
        return active;
    }

    inline void printDoctorsTable(const vector<Doctor>& docs) {
        cout << "\n"
        cout << "  ┌──────────┬──────────────┬─────────────────┬───────────┐\n";
        cout << "  │ DoctorID │ Name         │ Department      │ Status    │\n";
        cout << "  ├──────────┼──────────────┼─────────────────┼───────────┤\n";
        for (int i = 0; i < (int)docs.size(); ++i) {
            const Doctor& d = docs[i];
            cout << "  │ " << left << setw(8) << d.id.substr(0, 8)
                 << " │ " << left << setw(12) << d.name.substr(0, 12)
                 << " │ " << left << setw(15) << d.department.substr(0, 15)
                 << " │ " << left << setw(9) << (d.on_duty ? "On-Duty" : "Off-Duty") << " │\n";
        }
        cout << "  └──────────┴──────────────┴─────────────────┴───────────┘\n";
    }

    inline void handlePatientDB() {
        bool back = false;
        while (!back) {
            vector<Process> patients = Database::loadPatients();
            cout << "\n── Patient Records (data/patients.csv) ─────────────────────────\n";
            cout << "  1. View All Patients (" << patients.size() << ")\n";
            cout << "  2. Register New Patient\n";
            cout << "  3. Update Patient Triage / Treatment\n";
            cout << "  4. Discharge / Delete Patient\n";
            cout << "  5. Load Preset into DB\n";
            cout << "  6. Back to Main Menu\n";

            int opt = InputUtils::readInt("Select [1-6]: ", 1, 6);
            if (opt == 1) {
                Workload::printTable(patients);
                InputUtils::pause();
            } else if (opt == 2) {
                cout << "\n[ Register New Patient ]\n";
                cout << "  Patient ID (default ER-" << (101 + patients.size()) << "): ";
                string pid;
                getline(cin, pid);
                if (pid.empty()) pid = "ER-" + to_string(101 + patients.size());

                cout << "  Patient Name: ";
                string pname;
                getline(cin, pname);
                if (pname.empty()) pname = "Patient";

                cout << "  Condition: ";
                string cond;
                getline(cin, cond);
                if (cond.empty()) cond = "General";

                int arr = InputUtils::readInt("  Arrival Time in mins (>= 0): ", 0, 1000);
                int bst = InputUtils::readInt("  Treatment Duration in mins (>= 1): ", 1, 1000);
                int pri = InputUtils::readInt("  Triage Level (1=Critical .. 5=Minor): ", 1, 5);

                patients.push_back(Process(pid, arr, bst, pri, pname, cond));
                Database::savePatients(patients);
                cout << "  Patient " << pid << " saved.\n";
                InputUtils::pause();
            } else if (opt == 3) {
                Workload::printTable(patients);
                cout << "  Enter Patient ID to update: ";
                string pid;
                getline(cin, pid);
                bool updated = false;
                for (int i = 0; i < (int)patients.size(); ++i) {
                    if (patients[i].id == pid) {
                        patients[i].priority = InputUtils::readInt("  New Triage Level (1=Critical .. 5=Minor): ", 1, 5);
                        patients[i].burst_time = InputUtils::readInt("  New Treatment Duration in mins (>= 1): ", 1, 1000);
                        patients[i].remaining_time = patients[i].burst_time;
                        updated = true;
                        break;
                    }
                }
                if (updated) {
                    Database::savePatients(patients);
                    cout << "  Patient " << pid << " updated.\n";
                } else {
                    cout << "  Patient '" << pid << "' not found.\n";
                }
                InputUtils::pause();
            } else if (opt == 4) {
                Workload::printTable(patients);
                cout << "  Enter Patient ID to discharge/delete: ";
                string pid;
                getline(cin, pid);
                bool removed = false;
                for (int i = 0; i < (int)patients.size(); ++i) {
                    if (patients[i].id == pid) {
                        patients.erase(patients.begin() + i);
                        removed = true;
                        break;
                    }
                }
                if (removed) {
                    Database::savePatients(patients);
                    cout << "  Patient " << pid << " discharged.\n";
                } else {
                    cout << "  Patient '" << pid << "' not found.\n";
                }
                InputUtils::pause();
            } else if (opt == 5) {
                cout << "\n  1. Preset 1\n  2. Preset 2\n  3. Preset 3\n";
                int sc = InputUtils::readInt("Select Preset [1-3]: ", 1, 3);
                Database::savePatients(Workload::getPreset(sc));
                cout << "  Preset " << sc << " loaded into data/patients.csv.\n";
                InputUtils::pause();
            } else {
                back = true;
            }
        }
    }

    inline void handleDoctorDB() {
        bool back = false;
        while (!back) {
            vector<Doctor> docs = Database::loadDoctors();
            cout << "\n── Doctor Roster (data/doctors.csv) ────────────────────────────\n";
            printDoctorsTable(docs);
            cout << "  1. Add New Doctor\n";
            cout << "  2. Toggle Doctor On-Duty / Off-Duty\n";
            cout << "  3. Remove Doctor\n";
            cout << "  4. Back to Main Menu\n";

            int opt = InputUtils::readInt("Select [1-4]: ", 1, 4);
            if (opt == 1) {
                cout << "  Doctor ID (default DOC-" << (docs.size() + 1) << "): ";
                string did;
                getline(cin, did);
                if (did.empty()) did = "DOC-" + to_string(docs.size() + 1);

                cout << "  Doctor Name (e.g. Dr. Rao): ";
                string dname;
                getline(cin, dname);
                if (dname.empty()) dname = "Dr. Guest";

                cout << "  Department (e.g. Emergency, Pediatrics): ";
                string dept;
                getline(cin, dept);
                if (dept.empty()) dept = "Emergency";

                docs.push_back(Doctor(did, dname, dept, true));
                Database::saveDoctors(docs);
                cout << "  Added " << dname << " (On-Duty).\n";
                InputUtils::pause();
            } else if (opt == 2) {
                cout << "  Enter Doctor ID to toggle status: ";
                string did;
                getline(cin, did);
                bool found = false;
                for (int i = 0; i < (int)docs.size(); ++i) {
                    if (docs[i].id == did) {
                        docs[i].on_duty = !docs[i].on_duty;
                        found = true;
                        cout << "  " << docs[i].name << " is now " << (docs[i].on_duty ? "On-Duty" : "Off-Duty") << ".\n";
                        break;
                    }
                }
                if (found) Database::saveDoctors(docs);
                else cout << "  Doctor '" << did << "' not found.\n";
                InputUtils::pause();
            } else if (opt == 3) {
                cout << "  Enter Doctor ID to remove: ";
                string did;
                getline(cin, did);
                bool removed = false;
                for (int i = 0; i < (int)docs.size(); ++i) {
                    if (docs[i].id == did) {
                        docs.erase(docs.begin() + i);
                        removed = true;
                        break;
                    }
                }
                if (removed) {
                    Database::saveDoctors(docs);
                    cout << "  Doctor " << did << " removed.\n";
                } else {
                    cout << "  Doctor '" << did << "' not found.\n";
                }
                InputUtils::pause();
            } else {
                back = true;
            }
        }
    }

    inline void handleScheduling() {
        vector<Process> patients = Database::loadPatients();
        vector<Doctor> active_docs = getActiveDoctors(Database::loadDoctors());

        if (patients.empty()) {
            cout << "\n  No patients in database.\n";
            InputUtils::pause();
            return;
        }
        if (active_docs.empty()) {
            cout << "\n  No On-Duty doctors available.\n";
            InputUtils::pause();
            return;
        }

        cout << "\n── Active ER Shift ─────────────────────────────────────────────\n";
        cout << "  On-Duty Doctors (" << active_docs.size() << "): ";
        for (int i = 0; i < (int)active_docs.size(); ++i) {
            cout << active_docs[i].name << (i + 1 < (int)active_docs.size() ? ", " : "\n");
        }
        Workload::printTable(patients);

        cout << "\nTriage Policy: 1. FCFS  2. Priority (NP)  3. Priority (P)  4. Round Robin\n";
        int a_idx = InputUtils::readInt("Choose [1-4]: ", 1, 4) - 1;
        int q = (a_idx == 3) ? InputUtils::readInt("Time Slice / Quantum in mins (>= 1): ", 1, 100) : 2;

        SimulationResult res;
        if (active_docs.size() == 1) {
            if (a_idx == 0) res = Scheduler::runFCFS(patients);
            else if (a_idx == 1) res = Scheduler::runPriority(patients);
            else if (a_idx == 2) res = Scheduler::runPriorityPreemptive(patients);
            else res = Scheduler::runRoundRobin(patients, q);

            cout << "\n── Doctor Timeline (" << active_docs[0].name << ") ─────────────────────────\n";
            if (!res.core_timelines.empty()) GanttRenderer::printGantt(res.core_timelines[0]);
        } else {
            cout << "\nQueue Mode: 1. Shared Waiting Room (Global Queue)  2. Per-Doctor Queue (Work Stealing)\n";
            bool global_q = (InputUtils::readInt("Choose [1-2]: ", 1, 2) == 1);
            res = Scheduler::runMultiCore(a_idx, (int)active_docs.size(), global_q, patients, q);
            cout << "\n── Multi-Doctor Treatment Timelines ────────────────────────────\n";
            GanttRenderer::printMultiCore(res.core_timelines, active_docs);
        }

        TablePrinter::printTable(res, active_docs);
        TablePrinter::printSummary(res);
        InputUtils::pause();
    }

    inline void handleComparison() {
        vector<Process> patients = Database::loadPatients();
        vector<Doctor> active_docs = getActiveDoctors(Database::loadDoctors());
        if (patients.empty()) {
            cout << "\n  No patients in database.\n";
            InputUtils::pause();
            return;
        }

        cout << "\n── Active Shift Summary ────────────────────────────────────────\n";
        cout << "  On-Duty Doctors (" << active_docs.size() << "): ";
        for (int i = 0; i < (int)active_docs.size(); ++i) {
            cout << active_docs[i].name << " (" << active_docs[i].department << ")"
                 << (i + 1 < (int)active_docs.size() ? ", " : "\n");
        }
        Workload::printTable(patients);
        int q = InputUtils::readInt("Round Robin Quantum in mins (>= 1): ", 1, 50);
        vector<SimulationResult> results = {
            Scheduler::runFCFS(patients), Scheduler::runPriority(patients),
            Scheduler::runPriorityPreemptive(patients), Scheduler::runRoundRobin(patients, q)
        };
        TablePrinter::printComparison(results);
        InputUtils::pause();
    }

    inline void handleLiveDispatch() {
        vector<Process> patients = Database::loadPatients();
        vector<Doctor> active_docs = getActiveDoctors(Database::loadDoctors());
        runLiveDispatch(patients, active_docs);
        InputUtils::pause();
    }
}

#endif
