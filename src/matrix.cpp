#include "../include/matrix.h"
#include "../include/roads.h"
#include "../include/facilities.h"
#include "../include/emergency.h"
#include "../include/utilities.h"
#include "../include/requests.h"
#include "../include/algorithms.h"
#include <iostream>
#include <iomanip>

// Adjacency Matrix representing direct arterial road links between Districts A, B, C, D
static const int cityConnectivity[DISTRICT_COUNT][DISTRICT_COUNT] = {
    {0, 1, 1, 0}, // District A (North) connects to B, C
    {1, 0, 1, 1}, // District B (Central) connects to A, C, D
    {1, 1, 0, 1}, // District C (East) connects to A, B, D
    {0, 1, 1, 0}  // District D (South) connects to B, C
};

// Secondary Traffic Congestion Weight Matrix between Districts A, B, C, D
static const int trafficLoadMatrix[DISTRICT_COUNT][DISTRICT_COUNT] = {
    {0, 8, 6, 0},
    {8, 0, 9, 7},
    {6, 9, 0, 5},
    {0, 7, 5, 0}
};

static const char districtLabels[DISTRICT_COUNT] = {'A', 'B', 'C', 'D'};

void displayConnectivityMatrix(const int mat[DISTRICT_COUNT][DISTRICT_COUNT], const char* title) {
    std::cout << "\n--- " << title << " ---\n    ";
    for (int j = 0; j < DISTRICT_COUNT; ++j) {
        std::cout << std::setw(4) << districtLabels[j];
    }
    std::cout << "\n";
    for (int i = 0; i < DISTRICT_COUNT; ++i) {
        std::cout << "  " << districtLabels[i] << " ";
        for (int j = 0; j < DISTRICT_COUNT; ++j) {
            std::cout << std::setw(4) << mat[i][j];
        }
        std::cout << "\n";
    }
}

void analyzeDistrictConnections() {
    displayConnectivityMatrix(cityConnectivity, "CITY ROAD CONNECTIVITY MATRIX (ADJACENCY)");
    std::cout << "\nDirect Arterial Connections per District (Row Sum):\n";
    for (int i = 0; i < DISTRICT_COUNT; ++i) {
        int degree = 0;
        for (int j = 0; j < DISTRICT_COUNT; ++j) {
            degree += cityConnectivity[i][j];
        }
        std::cout << "  District " << districtLabels[i] << ": " << degree << " direct arterial route(s)\n";
    }
}

void computeTwoHopPaths() {
    int twoHop[DISTRICT_COUNT][DISTRICT_COUNT] = {0};

    // Matrix Multiplication: C^2 = C * C yields number of 2-hop paths between districts [O(V^3)]
    for (int i = 0; i < DISTRICT_COUNT; ++i) {
        for (int j = 0; j < DISTRICT_COUNT; ++j) {
            for (int k = 0; k < DISTRICT_COUNT; ++k) {
                twoHop[i][j] += cityConnectivity[i][k] * cityConnectivity[k][j];
            }
        }
    }
    displayConnectivityMatrix(twoHop, "2-HOP ALTERNATE ROUTE MATRIX (MATRIX MULTIPLICATION C * C)");
}

void computeCombinedTrafficLoad() {
    int combined[DISTRICT_COUNT][DISTRICT_COUNT] = {0};

    // Matrix Addition: Total Corridor Index = Connectivity + Traffic Weight [O(V^2)]
    for (int i = 0; i < DISTRICT_COUNT; ++i) {
        for (int j = 0; j < DISTRICT_COUNT; ++j) {
            combined[i][j] = cityConnectivity[i][j] + trafficLoadMatrix[i][j];
        }
    }
    displayConnectivityMatrix(trafficLoadMatrix, "INTER-DISTRICT TRAFFIC WEIGHT MATRIX");
    displayConnectivityMatrix(combined, "COMBINED CORRIDOR PRIORITY MATRIX (MATRIX ADDITION)");
}

void matrixMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  CITY DISTRICT MATRIX ANALYTICS\n"
                  << "=========================================\n"
                  << "[1] Display Connectivity Matrix & Row Sums\n"
                  << "[2] Compute 2-Hop Routes (Matrix Multiplication)\n"
                  << "[3] Compute Combined Corridor Load (Matrix Addition)\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 3);

        switch (choice) {
            case 1: analyzeDistrictConnections(); break;
            case 2: computeTwoHopPaths(); break;
            case 3: computeCombinedTrafficLoad(); break;
            case 0: break;
        }
    }
}

void displayCityStatistics() {
    int highTrafficRoads = 0;
    int trafficSum = 0;
    for (int i = 0; i < roadCount; ++i) {
        trafficSum += roads[i].trafficLevel;
        if (roads[i].trafficLevel >= 7) {
            highTrafficRoads++;
        }
    }

    int pendingRequests = 0;
    int inProgressRequests = 0;
    int resolvedRequests = 0;
    for (int i = 0; i < requestCount; ++i) {
        if (requests[i].status == "Pending") {
            pendingRequests++;
        } else if (requests[i].status == "In Progress") {
            inProgressRequests++;
        } else if (requests[i].status == "Resolved") {
            resolvedRequests++;
        }
    }

    int availableUnits = 0;
    for (int i = 0; i < emergencyCount; ++i) {
        if (emergencyUnits[i].availability == "Available") {
            availableUnits++;
        }
    }

    double avgTraffic = (roadCount > 0) ? static_cast<double>(trafficSum) / roadCount : 0.0;

    std::cout << "\n=========================================\n"
              << "CITY STATISTICS\n"
              << "=========================================\n"
              << "Total Roads         : " << roadCount << "\n"
              << "High Traffic Roads  : " << highTrafficRoads << "\n"
              << "Public Facilities   : " << facilityCount << "\n"
              << "Emergency Units     : " << emergencyCount << " (" << availableUnits << " Available)\n"
              << "Utility Nodes       : " << utilityCount << "\n"
              << "Pending Requests    : " << pendingRequests << "\n"
              << "In Progress Requests: " << inProgressRequests << "\n"
              << "Resolved Requests   : " << resolvedRequests << "\n"
              << std::fixed << std::setprecision(2)
              << "Avg Traffic Level   : " << avgTraffic << " / 10.00\n"
              << "=========================================\n";
}

void displaySystemInfo() {
    std::cout << "\n=========================================\n"
              << "SYSTEM INFORMATION\n"
              << "=========================================\n"
              << "System Name : Smart City Infrastructure System\n"
              << "Standard    : C++17 (Zero External Dependencies)\n"
              << "Data Structs: Fixed Arrays, Structs, Pointers, Dynamic Arrays (new[]/delete[]), 2D Matrices\n"
              << "Algorithms  : Linear Search O(n), Binary Search O(log n), Bubble Sort O(n^2)\n"
              << "Max Capacity: " << MAX_RECORDS << " records per infrastructure domain\n"
              << "=========================================\n";
}

