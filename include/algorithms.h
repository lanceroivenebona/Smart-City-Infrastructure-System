#define ALGORITHMS_H

#include <string>
#include "roads.h"
#include "facilities.h"
#include "emergency.h"
#include "utilities.h"
#include "requests.h"

// Search & Sort Center Menu
void searchAndSortMenu();

// Searching Algorithms (return index or -1; output step count via pointer)
int linearSearchRoadById(const Road arr[], int count, int targetId, int* comparisons);
int binarySearchRoadById(const Road arr[], int count, int targetId, int* comparisons);

int linearSearchFacilityById(const Facility arr[], int count, int targetId, int* comparisons);
int binarySearchFacilityById(const Facility arr[], int count, int targetId, int* comparisons);

int linearSearchRequestById(const CitizenRequest arr[], int count, int targetId, int* comparisons);
int binarySearchRequestById(const CitizenRequest arr[], int count, int targetId, int* comparisons);

// Sorting Algorithms (Bubble Sort with early-exit optimization & pass/swap tracking)
bool isRoadsSortedById(const Road arr[], int count);
void bubbleSortRoadsById(Road arr[], int count, int* comparisons, int* swaps);
void bubbleSortRoadsByName(Road arr[], int count, int* comparisons, int* swaps);
void bubbleSortRoadsByStatus(Road arr[], int count, int* comparisons, int* swaps);

bool isFacilitiesSortedById(const Facility arr[], int count);
void bubbleSortFacilitiesById(Facility arr[], int count, int* comparisons, int* swaps);
void bubbleSortFacilitiesByName(Facility arr[], int count, int* comparisons, int* swaps);
void bubbleSortFacilitiesByStatus(Facility arr[], int count, int* comparisons, int* swaps);

bool isRequestsSortedById(const CitizenRequest arr[], int count);
void bubbleSortRequestsById(CitizenRequest arr[], int count, int* comparisons, int* swaps);
void bubbleSortRequestsByName(CitizenRequest arr[], int count, int* comparisons, int* swaps);
void bubbleSortRequestsByStatus(CitizenRequest arr[], int count, int* comparisons, int* swaps);

// Shared Safe Input Helpers
int getValidatedInt(const std::string& prompt, int minVal, int maxVal);
double getValidatedDouble(const std::string& prompt, double minVal, double maxVal);
std::string getNonEmptyLine(const std::string& prompt);

#endif // ALGORITHMS_H

