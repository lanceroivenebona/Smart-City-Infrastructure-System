#ifndef ROADS_H
#define ROADS_H

#include <string>

constexpr int MAX_RECORDS = 50;

struct Road {
    int id;
    std::string name;
    std::string location;
    int trafficLevel;      // 1 (Low) to 10 (Severe Gridlock)
    std::string condition; // e.g., "Good", "Under Maintenance", "Damaged"
};

// Core array storage and logical record counter
extern Road roads[MAX_RECORDS];
extern int roadCount;

// Initialization & Module Menu
void initSampleRoads();
void roadManagementMenu();

// CRUD Operations
void addRoad();
void viewRoads();
void updateRoad();
void deleteRoad();

// Pointer & Dynamic Memory Demonstration
void runTrafficSensorDiagnostics();

// Helper utilities
int findRoadIndexById(int id);
void printRoadHeader();
void printRoadRow(const Road& r);

#endif

