#include <iostream>
#include "../include/roads.h"
#include "../include/facilities.h"
#include "../include/emergency.h"
#include "../include/utilities.h"
#include "../include/requests.h"
#include "../include/algorithms.h"
#include "../include/matrix.h"

void initializeSystemData() {
    initSampleRoads();
    initSampleFacilities();
    initSampleEmergencyUnits();
    initSampleUtilities();
    initSampleRequests();
}

void displayMainMenu() {
    std::cout << "\n=========================================\n"
              << "SMART CITY INFRASTRUCTURE SYSTEM\n"
              << "=========================================\n"
              << "[1] Road & Transportation Management\n"
              << "[2] Public Facility Management\n"
              << "[3] Emergency Service Management\n"
              << "[4] Utility Monitoring\n"
              << "[5] Citizen Service Requests\n"
              << "[6] City Statistics\n"
              << "[7] Search and Sort Records\n"
              << "[8] System Information\n"
              << "[0] Exit\n";
}

int main() {
    initializeSystemData();

    int choice = -1;
    while (choice != 0) {
        displayMainMenu();
        choice = getValidatedInt("Enter your choice: ", 0, 8);

        switch (choice) {
            case 1: roadManagementMenu(); break;
            case 2: facilityManagementMenu(); break;
            case 3: emergencyManagementMenu(); break;
            case 4: utilityManagementMenu(); break;
            case 5: requestManagementMenu(); break;
            case 6: displayCityStatistics(); break;
            case 7: searchAndSortMenu(); break;
            case 8: displaySystemInfo(); break;
            case 0:
                std::cout << "Shutting down Smart City Infrastructure System. Goodbye.\n";
                break;
        }
    }

    return 0;

