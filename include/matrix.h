#ifndef MATRIX_H
#define MATRIX_H

constexpr int DISTRICT_COUNT = 4;

// 2D City District Connectivity & Traffic Matrix Operations
void matrixMenu();
void displayConnectivityMatrix(const int mat[DISTRICT_COUNT][DISTRICT_COUNT], const char* title);
void analyzeDistrictConnections();
void computeTwoHopPaths();
void computeCombinedTrafficLoad();

// City Statistics & System Information
void displayCityStatistics();
void displaySystemInfo();

#endif // MATRIX_H


