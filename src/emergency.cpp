#include "../include/emergency.h"
#include "../include/algorithms.h"
#include <iostream>
#include <iomanip>

EmergencyUnit emergencyUnits[MAX_RECORDS];
int emergencyCount = 0;

void initSampleEmergencyUnits() {
    emergencyUnits[0] = {301, "Ambulance Alpha-1", "District B - Central", "Available", "Standby"};
    emergencyUnits[1] = {302, "Fire Engine Bravo-4", "District A - North", "Dispatched", "En Route"};
    emergencyUnits[2] = {303, "Police Patrol Delta-2", "District C - East", "Available", "Standby"};
    emergencyUnits[3] = {304, "Rescue Squad Echo-9", "District D - South", "Dispatched", "On Scene"};
    emergencyCount = 4;
}

int findEmergencyIndexById(int id) {
    for (int i = 0; i < emergencyCount; ++i) {
        if (emergencyUnits[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printEmergencyHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Unit Type"
              << std::setw(22) << "Location"
              << std::setw(16) << "Availability"
              << std::setw(18) << "Response Status" << "\n";
    std::cout << std::string(88, '-') << "\n";
}

void printEmergencyRow(const EmergencyUnit& e) {
    std::cout << std::left
              << std::setw(8)  << e.id
              << std::setw(24) << e.unitType
              << std::setw(22) << e.location
              << std::setw(16) << e.availability
              << std::setw(18) << e.responseStatus << "\n";
}

void addEmergencyUnit() {
    if (emergencyCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Emergency unit storage capacity reached (" << MAX_RECORDS << " max).\n";
        return;
    }

    int id = getValidatedInt("Enter Unit ID (300-9999): ", 300, 9999);
    if (findEmergencyIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Unit ID #" << id << " already exists.\n";
        return;
    }

    std::string type = getNonEmptyLine("Enter Unit Type (Ambulance / Fire Station / Police / Rescue): ");
    std::string location = getNonEmptyLine("Enter Assigned Location: ");
    std::string avail = getNonEmptyLine("Enter Availability (Available / Dispatched / Off-Duty): ");
    std::string resp = getNonEmptyLine("Enter Response Status (Standby / En Route / On Scene): ");

    emergencyUnits[emergencyCount] = {id, type, location, avail, resp};
    emergencyCount++;
    std::cout << "[SUCCESS] Emergency Unit #" << id << " registered.\n";
}

void viewEmergencyUnits() {
    std::cout << "\n--- EMERGENCY SERVICE UNITS (" << emergencyCount << "/" << MAX_RECORDS << ") ---\n";
    if (emergencyCount == 0) {
        std::cout << "No emergency units registered.\n";
        return;
    }
    printEmergencyHeader();
    for (int i = 0; i < emergencyCount; ++i) {
        printEmergencyRow(emergencyUnits[i]);
    }
}

void updateEmergencyUnit() {
    if (emergencyCount == 0) {
        std::cout << "[INFO] No emergency units available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Unit ID to update: ", 1, 999999);
    int idx = findEmergencyIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Unit ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Unit: " << emergencyUnits[idx].unitType << "\n";
    emergencyUnits[idx].location = getNonEmptyLine("Enter New Location: ");
    emergencyUnits[idx].availability = getNonEmptyLine("Enter New Availability: ");
    emergencyUnits[idx].responseStatus = getNonEmptyLine("Enter New Response Status: ");
    std::cout << "[SUCCESS] Emergency Unit #" << id << " updated.\n";
}

void deleteEmergencyUnit() {
    if (emergencyCount == 0) {
        std::cout << "[INFO] No emergency units available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Unit ID to delete: ", 1, 999999);
    int idx = findEmergencyIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Unit ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < emergencyCount - 1; ++i) {
        emergencyUnits[i] = emergencyUnits[i + 1];
    }
    emergencyCount--;
    std::cout << "[SUCCESS] Emergency Unit #" << id << " removed.\n";
}

void emergencyManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  EMERGENCY SERVICE MANAGEMENT\n"
                  << "=========================================\n"
                  << "[1] Add Emergency Unit\n"
                  << "[2] View Emergency Units\n"
                  << "[3] Update Emergency Unit\n"
                  << "[4] Delete Emergency Unit\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addEmergencyUnit(); break;
            case 2: viewEmergencyUnits(); break;
            case 3: updateEmergencyUnit(); break;
            case 4: deleteEmergencyUnit(); break;
            case 0: break;
        }
    }
}

