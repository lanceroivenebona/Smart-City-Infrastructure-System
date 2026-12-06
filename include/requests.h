#ifndef REQUESTS_H
#define REQUESTS_H

#include <string>
#include "roads.h"

struct CitizenRequest {
    int id;
    std::string citizenName;
    std::string category; // Road Repair, Water Leak, Power Outage, Sanitation
    std::string location;
    std::string priority; // Low, Medium, High, Critical
    std::string status;   // "Pending", "In Progress", "Resolved"
};

extern CitizenRequest requests[MAX_RECORDS];
extern int requestCount;

void initSampleRequests();
void requestManagementMenu();

void addRequest();
void viewRequests();
void updateRequest();
void deleteRequest();

int findRequestIndexById(int id);
void printRequestHeader();
void printRequestRow(const CitizenRequest& req);

#endif // REQUESTS_H

