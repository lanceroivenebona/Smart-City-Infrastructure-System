#ifndef FACILITIES_H
#define FACILITIES_H

#include <string>
#include "roads.h" // Shares MAX_RECORDS

struct Facility {
    int id;
    std::string name;
    std::string type;     // School, Hospital, Park, Government Office, Evacuation Center
    std::string location;
    int capacity;
    std::string status;   // e.g., "Operational", "Full", "Closed"
};

extern Facility facilities[MAX_RECORDS];
extern int facilityCount;

void initSampleFacilities();
void facilityManagementMenu();

void addFacility();
void viewFacilities();
void updateFacility();
void deleteFacility();

int findFacilityIndexById(int id);
void printFacilityHeader();
void printFacilityRow(const Facility& f);

#endif // FACILITIES_H

