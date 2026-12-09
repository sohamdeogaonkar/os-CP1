#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>

using namespace std;

struct Doctor {
    string id;
    string name;
    string department;
    bool on_duty = true;

    Doctor() = default;
    Doctor(string did, string dname, string dept, bool duty = true) {
        id = did;
        name = dname;
        department = dept;
        on_duty = duty;
    }
};

#endif
