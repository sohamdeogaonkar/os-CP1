#ifndef DATABASE_H
#define DATABASE_H

#include "Process.h"
#include "Doctor.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <mutex>
#include <sys/stat.h>

using namespace std;

namespace Database {
    mutex db_mutex;

    inline void ensureDataDir() {
        mkdir("data", 0755);
    }

    inline vector<string> splitCSV(const string& line) {
        vector<string> parts;
        stringstream ss(line);
        string item;
        while (getline(ss, item, ',')) {
            parts.push_back(item);
        }
        return parts;
    }

    inline vector<Doctor> loadDoctors(const string& path = "data/doctors.csv") {
        lock_guard<mutex> lock(db_mutex);
        ensureDataDir();
        vector<Doctor> docs;
        ifstream in(path);

        if (!in.is_open()) {
            docs = {
                Doctor("DOC-1", "Dr. Sharma", "Emergency", true),
                Doctor("DOC-2", "Dr. Patel",  "Cardiology", true),
                Doctor("DOC-3", "Dr. Nair",   "Trauma", true),
                Doctor("DOC-4", "Dr. Verma",  "General", false)
            };
            in.close();
            ofstream out(path);
            out << "id,name,department,on_duty\n";
            for (const auto& d : docs) {
                out << d.id << "," << d.name << "," << d.department << "," << (d.on_duty ? 1 : 0) << "\n";
            }
            return docs;
        }

        string line;
        getline(in, line);
        while (getline(in, line)) {
            if (line.empty()) continue;
            vector<string> cols = splitCSV(line);
            if (cols.size() >= 4) {
                docs.push_back(Doctor(cols[0], cols[1], cols[2], cols[3] == "1"));
            }
        }
        return docs;
    }

    inline void saveDoctors(const vector<Doctor>& docs, const string& path = "data/doctors.csv") {
        lock_guard<mutex> lock(db_mutex);
        ensureDataDir();
        ofstream out(path);
        out << "id,name,department,on_duty\n";
        for (const auto& d : docs) {
            out << d.id << "," << d.name << "," << d.department << "," << (d.on_duty ? 1 : 0) << "\n";
        }
    }

    inline vector<Process> loadPatients(const string& path = "data/patients.csv") {
        lock_guard<mutex> lock(db_mutex);
        ensureDataDir();
        vector<Process> procs;
        ifstream in(path);

        if (!in.is_open()) {
            procs = {
                Process("ER-101", 0,  8, 3, "Aarav",  "High Fever"),
                Process("ER-102", 1,  4, 1, "Meera",  "Cardiac Arrest"),
                Process("ER-103", 2,  9, 4, "Rohan",  "Sprained Ankle"),
                Process("ER-104", 3,  5, 2, "Priya",  "Asthma Attack"),
                Process("ER-105", 4,  2, 5, "Kabir",  "Minor Cut")
            };
            in.close();
            ofstream out(path);
            out << "id,name,condition,arrival,treatment,triage\n";
            for (const auto& p : procs) {
                out << p.id << "," << p.name << "," << p.condition << ","
                    << p.arrival_time << "," << p.burst_time << "," << p.priority << "\n";
            }
            return procs;
        }

        string line;
        getline(in, line);
        while (getline(in, line)) {
            if (line.empty()) continue;
            vector<string> cols = splitCSV(line);
            if (cols.size() >= 6) {
                procs.push_back(Process(cols[0], stoi(cols[3]), stoi(cols[4]), stoi(cols[5]), cols[1], cols[2]));
            }
        }
        return procs;
    }

    inline void savePatients(const vector<Process>& procs, const string& path = "data/patients.csv") {
        lock_guard<mutex> lock(db_mutex);
        ensureDataDir();
        ofstream out(path);
        out << "id,name,condition,arrival,treatment,triage\n";
        for (const auto& p : procs) {
            out << p.id << "," << p.name << "," << p.condition << ","
                << p.arrival_time << "," << p.burst_time << "," << p.priority << "\n";
        }
    }
}

#endif
