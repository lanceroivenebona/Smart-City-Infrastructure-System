#ifndef EMERGENCY_H
#define EMERGENCY_H

#include <string>
#include "roads.h"

struct EmergencyUnit {
    int id;
    std::string unitType;       // Ambulance, Fire Station, Police Station, Rescue Squad
    std::string location;
    std::string availability;   // "Available", "Dispatched", "Off-Duty"
    std::string responseStatus; // "Standby", "En Route", "On Scene"
};

extern EmergencyUnit emergencyUnits[MAX_RECORDS];
extern int emergencyCount;

void initSampleEmergencyUnits();
void emergencyManagementMenu();

void addEmergencyUnit();
void viewEmergencyUnits();
void updateEmergencyUnit();
void deleteEmergencyUnit();

int findEmergencyIndexById(int id);
void printEmergencyHeader();
void printEmergencyRow(const EmergencyUnit& e);

#endif // EMERGENCY_H

