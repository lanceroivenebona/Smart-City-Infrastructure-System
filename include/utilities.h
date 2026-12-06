#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>
#include "roads.h"

struct UtilityService {
    int id;
    std::string utilityType; // Water, Electricity, Waste Management, Telecom
    std::string area;
    std::string status;      // "Normal", "High Load", "Outage"
    double usageLevel;       // Percentage 0.0 to 100.0
};

extern UtilityService utilities[MAX_RECORDS];
extern int utilityCount;

void initSampleUtilities();
void utilityManagementMenu();

void addUtility();
void viewUtilities();
void updateUtility();
void deleteUtility();

int findUtilityIndexById(int id);
void printUtilityHeader();
void printUtilityRow(const UtilityService& u);

#endif // UTILITIES_H


