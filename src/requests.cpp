#include "../include/requests.h"
#include "../include/algorithms.h"
#include <iostream>
#include <iomanip>

CitizenRequest requests[MAX_RECORDS];
int requestCount = 0;

void initSampleRequests() {
    requests[0] = {501, "Maria Santos", "Road Repair", "District A - North", "High", "Pending"};
    requests[1] = {502, "Jose Reyes", "Water Leak", "District D - South", "Critical", "In Progress"};
    requests[2] = {503, "Elena Cruz", "Streetlight Outage", "District B - Central", "Medium", "Resolved"};
    requests[3] = {504, "Carlos Mendoza", "Drainage Clearing", "District C - East", "High", "Pending"};
    requests[4] = {505, "Ana Villanueva", "Traffic Signal Fault", "District B - Central", "Critical", "Resolved"};
    requestCount = 5;
}

int findRequestIndexById(int id) {
    for (int i = 0; i < requestCount; ++i) {
        if (requests[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printRequestHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(20) << "Citizen Name"
              << std::setw(22) << "Category"
              << std::setw(21) << "Location"
              << std::setw(11) << "Priority"
              << std::setw(14) << "Status" << "\n";
    std::cout << std::string(96, '-') << "\n";
}

void printRequestRow(const CitizenRequest& req) {
    std::cout << std::left
              << std::setw(8)  << req.id
              << std::setw(20) << req.citizenName
              << std::setw(22) << req.category
              << std::setw(21) << req.location
              << std::setw(11) << req.priority
              << std::setw(14) << req.status << "\n";
}

void addRequest() {
    if (requestCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Citizen request storage capacity reached (" << MAX_RECORDS << " max).\n";
        return;
    }

    int id = getValidatedInt("Enter Request ID (500-9999): ", 500, 9999);
    if (findRequestIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Request ID #" << id << " already exists.\n";
        return;
    }

    std::string citizen = getNonEmptyLine("Enter Citizen/Requester Name: ");
    std::string category = getNonEmptyLine("Enter Category (Road Repair / Water Leak / Power / Sanitation): ");
    std::string location = getNonEmptyLine("Enter Location: ");
    std::string priority = getNonEmptyLine("Enter Priority (Low / Medium / High / Critical): ");

    int statusChoice = getValidatedInt("Select Status ([1] Pending, [2] In Progress, [3] Resolved): ", 1, 3);
    std::string status = (statusChoice == 1) ? "Pending" : (statusChoice == 2 ? "In Progress" : "Resolved");

    requests[requestCount] = {id, citizen, category, location, priority, status};
    requestCount++;
    std::cout << "[SUCCESS] Citizen Request #" << id << " logged.\n";
}

void viewRequests() {
    std::cout << "\n--- CITIZEN SERVICE REQUESTS (" << requestCount << "/" << MAX_RECORDS << ") ---\n";
    if (requestCount == 0) {
        std::cout << "No citizen requests logged.\n";
        return;
    }
    printRequestHeader();
    for (int i = 0; i < requestCount; ++i) {
        printRequestRow(requests[i]);
    }
}

void updateRequest() {
    if (requestCount == 0) {
        std::cout << "[INFO] No citizen requests available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Request ID to update: ", 1, 999999);
    int idx = findRequestIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Request ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Request #" << id << " (" << requests[idx].category
              << " - Current Status: " << requests[idx].status << ")\n";
    requests[idx].priority = getNonEmptyLine("Enter New Priority (Low / Medium / High / Critical): ");
    int statusChoice = getValidatedInt("Select New Status ([1] Pending, [2] In Progress, [3] Resolved): ", 1, 3);
    requests[idx].status = (statusChoice == 1) ? "Pending" : (statusChoice == 2 ? "In Progress" : "Resolved");

    std::cout << "[SUCCESS] Citizen Request #" << id << " updated.\n";
}

void deleteRequest() {
    if (requestCount == 0) {
        std::cout << "[INFO] No citizen requests available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Request ID to delete: ", 1, 999999);
    int idx = findRequestIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Request ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < requestCount - 1; ++i) {
        requests[i] = requests[i + 1];
    }
    requestCount--;
    std::cout << "[SUCCESS] Citizen Request #" << id << " deleted.\n";
}

void requestManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  CITIZEN SERVICE REQUESTS\n"
                  << "=========================================\n"
                  << "[1] Add Service Request\n"
                  << "[2] View Service Requests\n"
                  << "[3] Update Request Status/Priority\n"
                  << "[4] Delete Service Request\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addRequest(); break;
            case 2: viewRequests(); break;
            case 3: updateRequest(); break;
            case 4: deleteRequest(); break;
            case 0: break;
        }
    }
}

