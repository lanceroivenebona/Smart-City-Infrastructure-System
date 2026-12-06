include "../include/facilities.h"
#include "../include/algorithms.h"
#include <iostream>
#include <iomanip>

Facility facilities[MAX_RECORDS];
int facilityCount = 0;

void initSampleFacilities() {
    facilities[0] = {201, "QC General Hospital", "Hospital", "District B - Central", 650, "Operational"};
    facilities[1] = {202, "Quezon Memorial Circle", "Park", "District A - North", 5000, "Operational"};
    facilities[2] = {203, "National Teachers College", "School", "District C - East", 3200, "Operational"};
    facilities[3] = {204, "City Hall Complex", "Government Office", "District B - Central", 1200, "Operational"};
    facilities[4] = {205, "Amoranto Evacuation Hub", "Evacuation Center", "District D - South", 1500, "Standby"};
    facilityCount = 5;
}

int findFacilityIndexById(int id) {
    for (int i = 0; i < facilityCount; ++i) {
        if (facilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printFacilityHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(26) << "Facility Name"
              << std::setw(19) << "Type"
              << std::setw(21) << "Location"
              << std::setw(10) << "Capacity"
              << std::setw(14) << "Status" << "\n";
    std::cout << std::string(98, '-') << "\n";
}

void printFacilityRow(const Facility& f) {
    std::cout << std::left
              << std::setw(8)  << f.id
              << std::setw(26) << f.name
              << std::setw(19) << f.type
              << std::setw(21) << f.location
              << std::setw(10) << f.capacity
              << std::setw(14) << f.status << "\n";
}

void addFacility() {
    if (facilityCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Facility storage capacity reached (" << MAX_RECORDS << " records max).\n";
        return;
    }

    int id = getValidatedInt("Enter Facility ID (200-9999): ", 200, 9999);
    if (findFacilityIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Facility ID #" << id << " already exists.\n";
        return;
    }

    std::string name = getNonEmptyLine("Enter Facility Name: ");
    std::string type = getNonEmptyLine("Enter Facility Type (Hospital / School / Park / Gov Office / Evacuation): ");
    std::string location = getNonEmptyLine("Enter Location: ");
    int capacity = getValidatedInt("Enter Maximum Capacity: ", 1, 100000);
    std::string status = getNonEmptyLine("Enter Status (Operational / Standby / Closed): ");

    facilities[facilityCount] = {id, name, type, location, capacity, status};
    facilityCount++;
    std::cout << "[SUCCESS] Facility #" << id << " added successfully.\n";
}

void viewFacilities() {
    std::cout << "\n--- PUBLIC FACILITIES (" << facilityCount << "/" << MAX_RECORDS << ") ---\n";
    if (facilityCount == 0) {
        std::cout << "No facility records available.\n";
        return;
    }
    printFacilityHeader();
    for (int i = 0; i < facilityCount; ++i) {
        printFacilityRow(facilities[i]);
    }
}

void updateFacility() {
    if (facilityCount == 0) {
        std::cout << "[INFO] No facility records available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Facility ID to update: ", 1, 999999);
    int idx = findFacilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Facility ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Facility: " << facilities[idx].name << "\n";
    facilities[idx].capacity = getValidatedInt("Enter New Capacity: ", 1, 100000);
    facilities[idx].status = getNonEmptyLine("Enter New Status: ");
    std::cout << "[SUCCESS] Facility #" << id << " updated successfully.\n";
}

void deleteFacility() {
    if (facilityCount == 0) {
        std::cout << "[INFO] No facility records available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Facility ID to delete: ", 1, 999999);
    int idx = findFacilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Facility ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < facilityCount - 1; ++i) {
        facilities[i] = facilities[i + 1];
    }
    facilityCount--;
    std::cout << "[SUCCESS] Facility #" << id << " deleted.\n";
}

void facilityManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  PUBLIC FACILITY MANAGEMENT\n"
                  << "=========================================\n"
                  << "[1] Add Public Facility\n"
                  << "[2] View Public Facilities\n"
                  << "[3] Update Public Facility\n"
                  << "[4] Delete Public Facility\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addFacility(); break;
            case 2: viewFacilities(); break;
            case 3: updateFacility(); break;
            case 4: deleteFacility(); break;
            case 0: break;
        }
    }
}

