#include "../include/matrix.h"
#include "../include/roads.h"
#include "../include/algorithms.h"
#include <iostream>
#include <iomanip>

Road roads[MAX_RECORDS];
int roadCount = 0;

void initSampleRoads() {
    roads[0] = {101, "Commonwealth Avenue", "District A - North", 9, "Good"};
    roads[1] = {102, "EDSA Central Corridor", "District B - Central", 10, "Under Maintenance"};
    roads[2] = {103, "Katipunan Avenue", "District C - East", 7, "Good"};
    roads[3] = {104, "Quezon Avenue", "District A - West", 8, "Good"};
    roads[4] = {105, "C-5 Southbound Link", "District D - South", 6, "Damaged"};
    roadCount = 5;
}

int findRoadIndexById(int id) {
    for (int i = 0; i < roadCount; ++i) {
        if (roads[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printRoadHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Road Name"
              << std::setw(22) << "Location"
              << std::setw(14) << "Traffic(1-10)"
              << std::setw(18) << "Condition" << "\n";
    std::cout << std::string(86, '-') << "\n";
}

void printRoadRow(const Road& r) {
    std::cout << std::left
              << std::setw(8)  << r.id
              << std::setw(24) << r.name
              << std::setw(22) << r.location
              << std::setw(14) << r.trafficLevel
              << std::setw(18) << r.condition << "\n";
}

void addRoad() {
    if (roadCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Road storage capacity reached (" << MAX_RECORDS << " records max).\n";
        return;
    }

    int id = getValidatedInt("Enter Road ID (100-9999): ", 100, 9999);
    if (findRoadIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Road ID #" << id << " already exists.\n";
        return;
    }

    std::string name = getNonEmptyLine("Enter Road Name: ");
    std::string location = getNonEmptyLine("Enter District/Location: ");
    int traffic = getValidatedInt("Enter Traffic Level (1=Low to 10=Gridlock): ", 1, 10);
    std::string condition = getNonEmptyLine("Enter Road Condition (Good / Under Maintenance / Damaged): ");

    roads[roadCount] = {id, name, location, traffic, condition};
    roadCount++;
    std::cout << "[SUCCESS] Road #" << id << " added successfully.\n";
}

void viewRoads() {
    std::cout << "\n--- REGISTERED CITY ROADS (" << roadCount << "/" << MAX_RECORDS << ") ---\n";
    if (roadCount == 0) {
        std::cout << "No road records available.\n";
        return;
    }
    printRoadHeader();
    for (int i = 0; i < roadCount; ++i) {
        printRoadRow(roads[i]);
    }
}

void updateRoad() {
    if (roadCount == 0) {
        std::cout << "[INFO] No road records available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Road ID to update: ", 1, 999999);
    int idx = findRoadIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Road ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Road: " << roads[idx].name << " (Current Traffic: "
              << roads[idx].trafficLevel << ", Condition: " << roads[idx].condition << ")\n";
    roads[idx].trafficLevel = getValidatedInt("Enter New Traffic Level (1-10): ", 1, 10);
    roads[idx].condition = getNonEmptyLine("Enter New Road Condition: ");

    std::cout << "[SUCCESS] Road #" << id << " updated successfully.\n";
}

void deleteRoad() {
    if (roadCount == 0) {
        std::cout << "[INFO] No road records available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Road ID to delete: ", 1, 999999);
    int idx = findRoadIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Road ID #" << id << " not found.\n";
        return;
    }

    // Left-shift elements to maintain contiguous array storage
    for (int i = idx; i < roadCount - 1; ++i) {
        roads[i] = roads[i + 1];
    }
    roadCount--;
    std::cout << "[SUCCESS] Road #" << id << " deleted and array compacted.\n";
}

void runTrafficSensorDiagnostics() {
    std::cout << "\n=== POINTER & DYNAMIC MEMORY SENSOR DIAGNOSTICS ===\n";
    int sampleValue = (roadCount > 0) ? roads[0].trafficLevel : 5;
    int* ptr = &sampleValue; // Pointer stores memory address of sampleValue

    std::cout << "[Pointer Demo] Variable value: " << sampleValue << "\n";
    std::cout << "[Pointer Demo] Memory address (&sampleValue): " << ptr << "\n";
    std::cout << "[Pointer Demo] Dereferenced value (*ptr): " << *ptr << "\n";

    int sensorCount = getValidatedInt("Enter number of live IoT road sensors to allocate (1-20): ", 1, 20);

    // Dynamic heap allocation using new[]
    int* trafficData = new int[sensorCount];
    std::cout << "[Heap] Allocated dynamic array of " << sensorCount
              << " ints at address: " << trafficData << "\n";

    int sum = 0;
    int peak = 0;
    for (int i = 0; i < sensorCount; ++i) {
        // Simulated deterministic sensor feed derived from existing road records
        int base = (roadCount > 0) ? roads[i % roadCount].trafficLevel : 4;
        *(trafficData + i) = ((base + i * 2) % 10) + 1;
        sum += trafficData[i];
        if (trafficData[i] > peak) {
            peak = trafficData[i];
        }
    }

    std::cout << "Sensor Readings: [ ";
    for (int i = 0; i < sensorCount; ++i) {
        std::cout << trafficData[i] << " ";
    }
    std::cout << "]\n";
    std::cout << std::fixed << std::setprecision(2)
              << "Average Sensor Load: " << (static_cast<double>(sum) / sensorCount)
              << " | Peak Load: " << peak << "/10\n";

    // Mandatory memory cleanup to prevent memory leaks and dangling pointers
    delete[] trafficData;
    trafficData = nullptr;
    std::cout << "[Heap] Memory released via delete[] and pointer reset to nullptr.\n";
}

void roadManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  ROAD & TRANSPORTATION MANAGEMENT\n"
                  << "=========================================\n"
                  << "[1] Add Road\n"
                  << "[2] View All Roads\n"
                  << "[3] Update Road\n"
                  << "[4] Delete Road\n"
                  << "[5] Run Dynamic Traffic Sensor Diagnostics\n"
                  << "[6] City District Connectivity & Traffic Matrix\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 6);

        switch (choice) {
            case 1: addRoad(); break;
            case 2: viewRoads(); break;
            case 3: updateRoad(); break;
            case 4: deleteRoad(); break;
            case 5: runTrafficSensorDiagnostics(); break;
            case 6: matrixMenu(); break;
            case 0: break;
        }
    }
}

