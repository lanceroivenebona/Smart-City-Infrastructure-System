#include "../include/algorithms.h"
#include <iostream>
#include <limits>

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

