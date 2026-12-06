//Final Project in Data Structure
//Group Members: Eboña, Lance Roiven 
//Reyes, Neil Angelo
//Maruhom, Taha

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

constexpr int MAX_RECORDS = 50;
constexpr int DISTRICT_COUNT = 4;

// ============================================================================
// DATA MODELS (STRUCTURES)
// ============================================================================
struct Road {
    int id;
    std::string name;
    std::string location;
    int trafficLevel;      // 1 (Low) to 10 (Severe Gridlock)
    std::string condition; // "Good", "Under Maintenance", "Damaged"
};

struct Facility {
    int id;
    std::string name;
    std::string type;      // School, Hospital, Park, Government Office, Evacuation Center
    std::string location;
    int capacity;
    std::string status;    // "Operational", "Standby", "Closed"
};

struct EmergencyUnit {
    int id;
    std::string unitType;       // Ambulance, Fire Engine, Police Patrol, Rescue Squad
    std::string location;
    std::string availability;   // "Available", "Dispatched", "Off-Duty"
    std::string responseStatus; // "Standby", "En Route", "On Scene"
};

struct UtilityService {
    int id;
    std::string utilityType; // Water, Electricity, Waste Management
    std::string area;
    std::string status;      // "Normal", "High Load", "Outage"
    double usageLevel;       // 0.0 to 100.0 (%)
};

struct CitizenRequest {
    int id;
    std::string citizenName;
    std::string category;
    std::string location;
    std::string priority; // Low, Medium, High, Critical
    std::string status;   // "Pending", "In Progress", "Resolved"
};

// ============================================================================
// FIXED-SIZE ARRAY STORAGE & LOGICAL COUNTERS
// ============================================================================
Road roads[MAX_RECORDS];
int roadCount = 0;

Facility facilities[MAX_RECORDS];
int facilityCount = 0;

EmergencyUnit emergencyUnits[MAX_RECORDS];
int emergencyCount = 0;

UtilityService utilities[MAX_RECORDS];
int utilityCount = 0;

CitizenRequest requests[MAX_RECORDS];
int requestCount = 0;

// Forward declarations for cross-module calls
void matrixMenu();

// ============================================================================
// INPUT VALIDATION HELPERS
// ============================================================================
int getValidatedInt(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "[INPUT ERROR] Please enter a valid integer between "
                  << minVal << " and " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double getValidatedDouble(const std::string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "[INPUT ERROR] Please enter a valid number between "
                  << minVal << " and " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string getNonEmptyLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start != std::string::npos) {
            size_t end = line.find_last_not_of(" \t\r\n");
            return line.substr(start, end - start + 1);
        }
        std::cout << "[INPUT ERROR] Input cannot be empty.\n";
    }
}

// --- MODULE: src/roads.cpp ---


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

// --- MODULE: src/facilities.cpp ---


void initSampleFacilities() {
    facilities[0] = {201, "QC General Hospital", "Hospital", "District B - Central", 650, "Operational"};
    facilities[1] = {202, "Quezon Memorial Circle", "Park", "District A - North", 5000, "Operational"};
    facilities[2] = {203, "National Teachers College", "School", "District C - East", 3200, "Operational"};
    facilities[3] = {204, "City Hall Complex", "Government Office", "District B - Central", 1200, "Operational"};
    facilities[4] = {205, "Amoranto Evacuation Hub", "Evacuation Center", "District D - South", 1500, "Standby"};
    facilityCount = 5;
}

int findFacilityIndexById(int id) {
    for (int i = 0; i < facilityCount; ++i) {
        if (facilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printFacilityHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(26) << "Facility Name"
              << std::setw(19) << "Type"
              << std::setw(21) << "Location"
              << std::setw(10) << "Capacity"
              << std::setw(14) << "Status" << "\n";
    std::cout << std::string(98, '-') << "\n";
}

void printFacilityRow(const Facility& f) {
    std::cout << std::left
              << std::setw(8)  << f.id
              << std::setw(26) << f.name
              << std::setw(19) << f.type
              << std::setw(21) << f.location
              << std::setw(10) << f.capacity
              << std::setw(14) << f.status << "\n";
}

void addFacility() {
    if (facilityCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Facility storage capacity reached (" << MAX_RECORDS << " records max).\n";
        return;
    }

    int id = getValidatedInt("Enter Facility ID (200-9999): ", 200, 9999);
    if (findFacilityIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Facility ID #" << id << " already exists.\n";
        return;
    }

    std::string name = getNonEmptyLine("Enter Facility Name: ");
    std::string type = getNonEmptyLine("Enter Facility Type (Hospital / School / Park / Gov Office / Evacuation): ");
    std::string location = getNonEmptyLine("Enter Location: ");
    int capacity = getValidatedInt("Enter Maximum Capacity: ", 1, 100000);
    std::string status = getNonEmptyLine("Enter Status (Operational / Standby / Closed): ");

    facilities[facilityCount] = {id, name, type, location, capacity, status};
    facilityCount++;
    std::cout << "[SUCCESS] Facility #" << id << " added successfully.\n";
}

void viewFacilities() {
    std::cout << "\n--- PUBLIC FACILITIES (" << facilityCount << "/" << MAX_RECORDS << ") ---\n";
    if (facilityCount == 0) {
        std::cout << "No facility records available.\n";
        return;
    }
    printFacilityHeader();
    for (int i = 0; i < facilityCount; ++i) {
        printFacilityRow(facilities[i]);
    }
}

void updateFacility() {
    if (facilityCount == 0) {
        std::cout << "[INFO] No facility records available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Facility ID to update: ", 1, 999999);
    int idx = findFacilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Facility ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Facility: " << facilities[idx].name << "\n";
    facilities[idx].capacity = getValidatedInt("Enter New Capacity: ", 1, 100000);
    facilities[idx].status = getNonEmptyLine("Enter New Status: ");
    std::cout << "[SUCCESS] Facility #" << id << " updated successfully.\n";
}

void deleteFacility() {
    if (facilityCount == 0) {
        std::cout << "[INFO] No facility records available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Facility ID to delete: ", 1, 999999);
    int idx = findFacilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Facility ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < facilityCount - 1; ++i) {
        facilities[i] = facilities[i + 1];
    }
    facilityCount--;
    std::cout << "[SUCCESS] Facility #" << id << " deleted.\n";
}

void facilityManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  PUBLIC FACILITY MANAGEMENT\n"
                  << "=========================================\n"
                  << "[1] Add Public Facility\n"
                  << "[2] View Public Facilities\n"
                  << "[3] Update Public Facility\n"
                  << "[4] Delete Public Facility\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addFacility(); break;
            case 2: viewFacilities(); break;
            case 3: updateFacility(); break;
            case 4: deleteFacility(); break;
            case 0: break;
        }
    }
}

// --- MODULE: src/emergency.cpp ---


void initSampleEmergencyUnits() {
    emergencyUnits[0] = {301, "Ambulance Alpha-1", "District B - Central", "Available", "Standby"};
    emergencyUnits[1] = {302, "Fire Engine Bravo-4", "District A - North", "Dispatched", "En Route"};
    emergencyUnits[2] = {303, "Police Patrol Delta-2", "District C - East", "Available", "Standby"};
    emergencyUnits[3] = {304, "Rescue Squad Echo-9", "District D - South", "Dispatched", "On Scene"};
    emergencyCount = 4;
}

int findEmergencyIndexById(int id) {
    for (int i = 0; i < emergencyCount; ++i) {
        if (emergencyUnits[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printEmergencyHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Unit Type"
              << std::setw(22) << "Location"
              << std::setw(16) << "Availability"
              << std::setw(18) << "Response Status" << "\n";
    std::cout << std::string(88, '-') << "\n";
}

void printEmergencyRow(const EmergencyUnit& e) {
    std::cout << std::left
              << std::setw(8)  << e.id
              << std::setw(24) << e.unitType
              << std::setw(22) << e.location
              << std::setw(16) << e.availability
              << std::setw(18) << e.responseStatus << "\n";
}

void addEmergencyUnit() {
    if (emergencyCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Emergency unit storage capacity reached (" << MAX_RECORDS << " max).\n";
        return;
    }

    int id = getValidatedInt("Enter Unit ID (300-9999): ", 300, 9999);
    if (findEmergencyIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Unit ID #" << id << " already exists.\n";
        return;
    }

    std::string type = getNonEmptyLine("Enter Unit Type (Ambulance / Fire Station / Police / Rescue): ");
    std::string location = getNonEmptyLine("Enter Assigned Location: ");
    std::string avail = getNonEmptyLine("Enter Availability (Available / Dispatched / Off-Duty): ");
    std::string resp = getNonEmptyLine("Enter Response Status (Standby / En Route / On Scene): ");

    emergencyUnits[emergencyCount] = {id, type, location, avail, resp};
    emergencyCount++;
    std::cout << "[SUCCESS] Emergency Unit #" << id << " registered.\n";
}

void viewEmergencyUnits() {
    std::cout << "\n--- EMERGENCY SERVICE UNITS (" << emergencyCount << "/" << MAX_RECORDS << ") ---\n";
    if (emergencyCount == 0) {
        std::cout << "No emergency units registered.\n";
        return;
    }
    printEmergencyHeader();
    for (int i = 0; i < emergencyCount; ++i) {
        printEmergencyRow(emergencyUnits[i]);
    }
}

void updateEmergencyUnit() {
    if (emergencyCount == 0) {
        std::cout << "[INFO] No emergency units available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Unit ID to update: ", 1, 999999);
    int idx = findEmergencyIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Unit ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Unit: " << emergencyUnits[idx].unitType << "\n";
    emergencyUnits[idx].location = getNonEmptyLine("Enter New Location: ");
    emergencyUnits[idx].availability = getNonEmptyLine("Enter New Availability: ");
    emergencyUnits[idx].responseStatus = getNonEmptyLine("Enter New Response Status: ");
    std::cout << "[SUCCESS] Emergency Unit #" << id << " updated.\n";
}

void deleteEmergencyUnit() {
    if (emergencyCount == 0) {
        std::cout << "[INFO] No emergency units available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Unit ID to delete: ", 1, 999999);
    int idx = findEmergencyIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Unit ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < emergencyCount - 1; ++i) {
        emergencyUnits[i] = emergencyUnits[i + 1];
    }
    emergencyCount--;
    std::cout << "[SUCCESS] Emergency Unit #" << id << " removed.\n";
}

void emergencyManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  EMERGENCY SERVICE MANAGEMENT\n"
                  << "=========================================\n"
                  << "[1] Add Emergency Unit\n"
                  << "[2] View Emergency Units\n"
                  << "[3] Update Emergency Unit\n"
                  << "[4] Delete Emergency Unit\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addEmergencyUnit(); break;
            case 2: viewEmergencyUnits(); break;
            case 3: updateEmergencyUnit(); break;
            case 4: deleteEmergencyUnit(); break;
            case 0: break;
        }
    }
}

// --- MODULE: src/utilities.cpp ---


void initSampleUtilities() {
    utilities[0] = {401, "Water Distribution", "District A - North", "Normal", 64.5};
    utilities[1] = {402, "Power Grid Sector 2", "District B - Central", "High Load", 88.2};
    utilities[2] = {403, "Waste Management", "District C - East", "Normal", 52.0};
    utilities[3] = {404, "Water Pumping Station", "District D - South", "Outage", 0.0};
    utilityCount = 4;
}

int findUtilityIndexById(int id) {
    for (int i = 0; i < utilityCount; ++i) {
        if (utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printUtilityHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Utility Type"
              << std::setw(22) << "Area"
              << std::setw(14) << "Status"
              << std::setw(14) << "Usage (%)" << "\n";
    std::cout << std::string(82, '-') << "\n";
}

void printUtilityRow(const UtilityService& u) {
    std::cout << std::left
              << std::setw(8)  << u.id
              << std::setw(24) << u.utilityType
              << std::setw(22) << u.area
              << std::setw(14) << u.status
              << std::fixed << std::setprecision(1)
              << std::setw(14) << u.usageLevel << "\n";
}

void addUtility() {
    if (utilityCount >= MAX_RECORDS) {
        std::cout << "[ERROR] Utility storage capacity reached (" << MAX_RECORDS << " max).\n";
        return;
    }

    int id = getValidatedInt("Enter Utility ID (400-9999): ", 400, 9999);
    if (findUtilityIndexById(id) != -1) {
        std::cout << "[ERROR] Duplicate Utility ID #" << id << " already exists.\n";
        return;
    }

    std::string type = getNonEmptyLine("Enter Utility Type (Water / Electricity / Waste Management): ");
    std::string area = getNonEmptyLine("Enter Service Area: ");
    std::string status = getNonEmptyLine("Enter Operational Status (Normal / High Load / Outage): ");
    double usage = getValidatedDouble("Enter Usage Level Percentage (0.0 - 100.0): ", 0.0, 100.0);

    utilities[utilityCount] = {id, type, area, status, usage};
    utilityCount++;
    std::cout << "[SUCCESS] Utility #" << id << " added.\n";
}

void viewUtilities() {
    std::cout << "\n--- UTILITY MONITORING (" << utilityCount << "/" << MAX_RECORDS << ") ---\n";
    if (utilityCount == 0) {
        std::cout << "No utility records available.\n";
        return;
    }
    printUtilityHeader();
    for (int i = 0; i < utilityCount; ++i) {
        printUtilityRow(utilities[i]);
    }
}

void updateUtility() {
    if (utilityCount == 0) {
        std::cout << "[INFO] No utility records available to update.\n";
        return;
    }

    int id = getValidatedInt("Enter Utility ID to update: ", 1, 999999);
    int idx = findUtilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Utility ID #" << id << " not found.\n";
        return;
    }

    std::cout << "Updating Utility: " << utilities[idx].utilityType << "\n";
    utilities[idx].status = getNonEmptyLine("Enter New Status (Normal / High Load / Outage): ");
    utilities[idx].usageLevel = getValidatedDouble("Enter New Usage Level (0.0 - 100.0): ", 0.0, 100.0);
    std::cout << "[SUCCESS] Utility #" << id << " updated.\n";
}

void deleteUtility() {
    if (utilityCount == 0) {
        std::cout << "[INFO] No utility records available to delete.\n";
        return;
    }

    int id = getValidatedInt("Enter Utility ID to delete: ", 1, 999999);
    int idx = findUtilityIndexById(id);
    if (idx == -1) {
        std::cout << "[ERROR] Utility ID #" << id << " not found.\n";
        return;
    }

    for (int i = idx; i < utilityCount - 1; ++i) {
        utilities[i] = utilities[i + 1];
    }
    utilityCount--;
    std::cout << "[SUCCESS] Utility #" << id << " deleted.\n";
}

void utilityManagementMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "  UTILITY MONITORING\n"
                  << "=========================================\n"
                  << "[1] Add Utility Node\n"
                  << "[2] View Utility Nodes\n"
                  << "[3] Update Utility Status/Usage\n"
                  << "[4] Delete Utility Node\n"
                  << "[0] Back to Main Dashboard\n";
        choice = getValidatedInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: addUtility(); break;
            case 2: viewUtilities(); break;
            case 3: updateUtility(); break;
            case 4: deleteUtility(); break;
            case 0: break;
        }
    }
}

// --- MODULE: src/requests.cpp ---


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

// --- MODULE: src/matrix.cpp ---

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

// --- MODULE: src/search.cpp ---
// --- LINEAR SEARCH IMPLEMENTATIONS: O(n) ---
int linearSearchRoadById(const Road arr[], int count, int targetId, int* comparisons) {
    *comparisons = 0;
    for (int i = 0; i < count; ++i) {
        (*comparisons)++;
        if (arr[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

int linearSearchFacilityById(const Facility arr[], int count, int targetId, int* comparisons) {
    *comparisons = 0;
    for (int i = 0; i < count; ++i) {
        (*comparisons)++;
        if (arr[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

int linearSearchRequestById(const CitizenRequest arr[], int count, int targetId, int* comparisons) {
    *comparisons = 0;
    for (int i = 0; i < count; ++i) {
        (*comparisons)++;
        if (arr[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

// --- BINARY SEARCH IMPLEMENTATIONS: O(log n) ---
int binarySearchRoadById(const Road arr[], int count, int targetId, int* comparisons) {
    *comparisons = 0;
    int low = 0;
    int high = count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2; // Prevents integer overflow
        (*comparisons)++;
        if (arr[mid].id == targetId) {
            return mid;
        } else if (arr[mid].id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int binarySearchFacilityById(const Facility arr[], int count, int targetId, int* comparisons) {
    *comparisons = 0;
    int low = 0;
    int high = count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*comparisons)++;
        if (arr[mid].id == targetId) {
            return mid;
        } else if (arr[mid].id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int binarySearchRequestById(const CitizenRequest arr[], int count, int targetId, int* comparisons) {
    *comparisons = 0;
    int low = 0;
    int high = count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*comparisons)++;
        if (arr[mid].id == targetId) {
            return mid;
        } else if (arr[mid].id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// --- MODULE: src/sorting.cpp ---

// --- SORT ORDER VERIFICATION ---
bool isRoadsSortedById(const Road arr[], int count) {
    for (int i = 0; i < count - 1; ++i) {
        if (arr[i].id > arr[i + 1].id) return false;
    }
    return true;
}

bool isFacilitiesSortedById(const Facility arr[], int count) {
    for (int i = 0; i < count - 1; ++i) {
        if (arr[i].id > arr[i + 1].id) return false;
    }
    return true;
}

bool isRequestsSortedById(const CitizenRequest arr[], int count) {
    for (int i = 0; i < count - 1; ++i) {
        if (arr[i].id > arr[i + 1].id) return false;
    }
    return true;
}

// --- BUBBLE SORT IMPLEMENTATIONS (With Early-Exit Optimization) ---
// Best Case: O(n) when already sorted | Average/Worst Case: O(n^2) | Space: O(1)

void bubbleSortRoadsById(Road arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].id > arr[j + 1].id) {
                Road temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break; // Early exit if pass made zero swaps
    }
}

void bubbleSortRoadsByName(Road arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].name > arr[j + 1].name) {
                Road temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortRoadsByStatus(Road arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].condition > arr[j + 1].condition) {
                Road temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortFacilitiesById(Facility arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].id > arr[j + 1].id) {
                Facility temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortFacilitiesByName(Facility arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].name > arr[j + 1].name) {
                Facility temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortFacilitiesByStatus(Facility arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].status > arr[j + 1].status) {
                Facility temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortRequestsById(CitizenRequest arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].id > arr[j + 1].id) {
                CitizenRequest temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortRequestsByName(CitizenRequest arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].citizenName > arr[j + 1].citizenName) {
                CitizenRequest temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void bubbleSortRequestsByStatus(CitizenRequest arr[], int count, int* comparisons, int* swaps) {
    *comparisons = 0;
    *swaps = 0;
    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; ++j) {
            (*comparisons)++;
            if (arr[j].status > arr[j + 1].status) {
                CitizenRequest temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// --- DEDICATED SEARCH & SORT CENTER MENU ---
void searchAndSortMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=========================================\n"
                  << "SEARCH & SORT CENTER\n"
                  << "=========================================\n"
                  << "[1] Linear Search\n"
                  << "[2] Binary Search\n"
                  << "[3] Sort by ID\n"
                  << "[4] Sort by Name\n"
                  << "[5] Sort by Status\n"
                  << "[0] Back\n";
        choice = getValidatedInt("Enter your choice: ", 0, 5);
        if (choice == 0) break;

        int domain = getValidatedInt(
            "Select Target Module ([1] Roads, [2] Public Facilities, [3] Citizen Requests): ", 1, 3);

        int comparisons = 0;
        int swaps = 0;

        if (choice == 1) {
            int targetId = getValidatedInt("Enter Record ID to search (Linear Search): ", 1, 999999);
            if (domain == 1) {
                int idx = linearSearchRoadById(roads, roadCount, targetId, &comparisons);
                if (idx != -1) {
                    std::cout << "[FOUND] Road located at index " << idx
                              << " in " << comparisons << " comparison(s) [O(n)]:\n";
                    printRoadHeader();
                    printRoadRow(roads[idx]);
                } else {
                    std::cout << "[NOT FOUND] Road ID #" << targetId
                              << " does not exist (" << comparisons << " comparisons).\n";
                }
            } else if (domain == 2) {
                int idx = linearSearchFacilityById(facilities, facilityCount, targetId, &comparisons);
                if (idx != -1) {
                    std::cout << "[FOUND] Facility located at index " << idx
                              << " in " << comparisons << " comparison(s) [O(n)]:\n";
                    printFacilityHeader();
                    printFacilityRow(facilities[idx]);
                } else {
                    std::cout << "[NOT FOUND] Facility ID #" << targetId
                              << " does not exist (" << comparisons << " comparisons).\n";
                }
            } else {
                int idx = linearSearchRequestById(requests, requestCount, targetId, &comparisons);
                if (idx != -1) {
                    std::cout << "[FOUND] Request located at index " << idx
                              << " in " << comparisons << " comparison(s) [O(n)]:\n";
                    printRequestHeader();
                    printRequestRow(requests[idx]);
                } else {
                    std::cout << "[NOT FOUND] Request ID #" << targetId
                              << " does not exist (" << comparisons << " comparisons).\n";
                }
            }
        } else if (choice == 2) {
            int targetId = getValidatedInt("Enter Record ID to search (Binary Search): ", 1, 999999);
            if (domain == 1) {
                if (!isRoadsSortedById(roads, roadCount)) {
                    std::cout << "[PRECONDITION] Array not sorted by ID. Auto-sorting first...\n";
                    bubbleSortRoadsById(roads, roadCount, &comparisons, &swaps);
                }
                int idx = binarySearchRoadById(roads, roadCount, targetId, &comparisons);
                if (idx != -1) {
                    std::cout << "[FOUND] Road located at sorted index " << idx
                              << " in " << comparisons << " comparison(s) [O(log n)]:\n";
                    printRoadHeader();
                    printRoadRow(roads[idx]);
                } else {
                    std::cout << "[NOT FOUND] Road ID #" << targetId
                              << " does not exist (" << comparisons << " comparisons).\n";
                }
            } else if (domain == 2) {
                if (!isFacilitiesSortedById(facilities, facilityCount)) {
                    std::cout << "[PRECONDITION] Array not sorted by ID. Auto-sorting first...\n";
                    bubbleSortFacilitiesById(facilities, facilityCount, &comparisons, &swaps);
                }
                int idx = binarySearchFacilityById(facilities, facilityCount, targetId, &comparisons);
                if (idx != -1) {
                    std::cout << "[FOUND] Facility located at sorted index " << idx
                              << " in " << comparisons << " comparison(s) [O(log n)]:\n";
                    printFacilityHeader();
                    printFacilityRow(facilities[idx]);
                } else {
                    std::cout << "[NOT FOUND] Facility ID #" << targetId
                              << " does not exist (" << comparisons << " comparisons).\n";
                }
            } else {
                if (!isRequestsSortedById(requests, requestCount)) {
                    std::cout << "[PRECONDITION] Array not sorted by ID. Auto-sorting first...\n";
                    bubbleSortRequestsById(requests, requestCount, &comparisons, &swaps);
                }
                int idx = binarySearchRequestById(requests, requestCount, targetId, &comparisons);
                if (idx != -1) {
                    std::cout << "[FOUND] Request located at sorted index " << idx
                              << " in " << comparisons << " comparison(s) [O(log n)]:\n";
                    printRequestHeader();
                    printRequestRow(requests[idx]);
                } else {
                    std::cout << "[NOT FOUND] Request ID #" << targetId
                              << " does not exist (" << comparisons << " comparisons).\n";
                }
            }
        } else if (choice == 3) {
            if (domain == 1) {
                bubbleSortRoadsById(roads, roadCount, &comparisons, &swaps);
                std::cout << "[SORTED] Roads sorted by ID (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewRoads();
            } else if (domain == 2) {
                bubbleSortFacilitiesById(facilities, facilityCount, &comparisons, &swaps);
                std::cout << "[SORTED] Facilities sorted by ID (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewFacilities();
            } else {
                bubbleSortRequestsById(requests, requestCount, &comparisons, &swaps);
                std::cout << "[SORTED] Requests sorted by ID (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewRequests();
            }
        } else if (choice == 4) {
            if (domain == 1) {
                bubbleSortRoadsByName(roads, roadCount, &comparisons, &swaps);
                std::cout << "[SORTED] Roads sorted by Name (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewRoads();
            } else if (domain == 2) {
                bubbleSortFacilitiesByName(facilities, facilityCount, &comparisons, &swaps);
                std::cout << "[SORTED] Facilities sorted by Name (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewFacilities();
            } else {
                bubbleSortRequestsByName(requests, requestCount, &comparisons, &swaps);
                std::cout << "[SORTED] Requests sorted by Requester Name (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewRequests();
            }
        } else if (choice == 5) {
            if (domain == 1) {
                bubbleSortRoadsByStatus(roads, roadCount, &comparisons, &swaps);
                std::cout << "[SORTED] Roads sorted by Condition/Status (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewRoads();
            } else if (domain == 2) {
                bubbleSortFacilitiesByStatus(facilities, facilityCount, &comparisons, &swaps);
                std::cout << "[SORTED] Facilities sorted by Status (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewFacilities();
            } else {
                bubbleSortRequestsByStatus(requests, requestCount, &comparisons, &swaps);
                std::cout << "[SORTED] Requests sorted by Status (" << comparisons << " comparisons, " << swaps << " swaps).\n";
                viewRequests();
            }
        }
    }
}

// --- MODULE: src/main.cpp ---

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
}

