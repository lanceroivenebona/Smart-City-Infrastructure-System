#include "../include/algorithms.h"
#include <iostream>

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

