#include "../include/utilities.h"
#include "../include/algorithms.h"
#include <iostream>
#include <iomanip>

UtilityService utilities[MAX_RECORDS];
int utilityCount = 0;

void initSampleUtilities() {
    utilities[0] = {401, "Water Distribution", "District A - North", "Normal", 64.5};
    utilities[1] = {402, "Power Grid Sector 2", "District B - Central", "High Load", 88.2};
    utilities[2] = {403, "Waste Management", "District C - East", "Normal", 52.0};
    utilities[3] = {404, "Water Pumping Station", "District D - South", "Outage", 0.0};
    utilityCount = 4;
}

int findUtilityIndexById(int id) {
    for (int i = 0; i < utilityCount; ++i) {
        if (utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printUtilityHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Utility Type"
              << std::setw(22) << "Area"
              << std::setw(14) << "Status"
              << std::setw(14) << "Usage (%)" << "\n";
    std::cout << std::string(82, '-') << "\n";
}

void printUtilityRow(const UtilityService& u) {
    std::cout << std::left
              << std::setw(8)  << u.id
              << std::setw(24) << u.utilityType
              << std::setw(22) << u.area
              << std::setw(14) << u.status
              << std::fixed << std::setprecision(1)
              << std::setw(14) << u.usageLevel << "\n";
}

void addUtility() {
    if (utilityCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Utility storage capacity reached (" << MAX_RECORDS << " max).\n";
        return;
    }

    int id = getValidatedInt("Enter Utility ID (400-9999): ", 400, 9999);
    if (findUtilityIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Utility ID #" << id << " already exists.\n";
        return;
    }

    std::string type = getNonEmptyLine("Enter Utility Type (Water / Electricity / Waste Management): ");
    std::string area = getNonEmptyLine("Enter Service Area: ");
    std::string status = getNonEmptyLine("Enter Operational Status (Normal / High Load / Outage): ");
    double usage = getValidatedDouble("Enter Usage Level Percentage (0.0 - 100.0): ", 0.0, 100.0);

    utilities[utilityCount] = {id, type, area, status, usage};
    utilityCount++;
    std::cout << "[SUCCESS] Utility #" << id << " added.\n";
}

void viewUtilities() {
    std::cout << "\n--- UTILITY MONITORING (" << utilityCount << "/" << MAX_RECORDS << ") ---\n";
    if (utilityCount == 0) {
        std::cout << "No utility records available.\n";
        return;
    }
    printUtilityHeader();
    for (int i = 0; i < utilityCount; ++i) {
        printUtilityRow(utilities[i]);
    }
}

void updateUtility() {
    if (utilityCount == 0) {
        std::cout << "[INFO] No utility records available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Utility ID to update: ", 1, 999999);
    int idx = findUtilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Utility ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Utility: " << utilities[idx].utilityType << "\n";
    utilities[idx].status = getNonEmptyLine("Enter New Status (Normal / High Load / Outage): ");
    utilities[idx].usageLevel = getValidatedDouble("Enter New Usage Level (0.0 - 100.0): ", 0.0, 100.0);
    std::cout << "[SUCCESS] Utility #" << id << " updated.\n";
}

void deleteUtility() {
    if (utilityCount == 0) {
        std::cout << "[INFO] No utility records available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Utility ID to delete: ", 1, 999999);
    int idx = findUtilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Utility ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < utilityCount - 1; ++i) {
        utilities[i] = utilities[i + 1];
    }
    utilityCount--;
    std::cout << "[SUCCESS] Utility #" << id << " deleted.\n";
}

void utilityManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  UTILITY MONITORING\n"
                  << "=========================================\n"
                  << "[1] Add Utility Node\n"
                  << "[2] View Utility Nodes\n"
                  << "[3] Update Utility Status/Usage\n"
                  << "[4] Delete Utility Node\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addUtility(); break;
            case 2: viewUtilities(); break;
            case 3: updateUtility(); break;
            case 4: deleteUtility(); break;
            case 0: break;
        }
    }
}

