#include <iostream>
#include <vector>
#include "ui/InputUtils.h"
#include "ui/Menu.h"

using namespace std;

int main() {
    bool running = true;

    while (running) {
        cout << "\n╔══════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "║ Hospital ER & Patient Triage Management System                               ║\n";
        cout << "╚══════════════════════════════════════════════════════════════════════════════╝\n";
        cout << "  1. Patient Management (File Database)\n";
        cout << "  2. Doctor Roster Management (Multi-Doctor DB)\n";
        cout << "  3. Run Multi-Doctor ER Triage & Scheduling\n";
        cout << "  4. Compare All Triage Policies\n";
        cout << "  5. Live Multithreaded ER Dispatch (Threads + Mutex)\n";
        cout << "  6. Exit\n";

        int choice = InputUtils::readInt("Select [1-6]: ", 1, 6);
        if (choice == 1) Menu::handlePatientDB();
        else if (choice == 2) Menu::handleDoctorDB();
        else if (choice == 3) Menu::handleScheduling();
        else if (choice == 4) Menu::handleComparison();
        else if (choice == 5) Menu::handleLiveDispatch();
        else if (choice == 6) {
            cout << "\nExiting...\n";
            running = false;
        }
    }
    return 0;
}
