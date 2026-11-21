
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

// Each step stores the array state and the operation performed.
struct Step {
    string type;
    int i;
    int j;
    vector<int> array;
};

// Stores all sorting steps and statistics.
struct SortResult {
    vector<Step> steps;
    int comparisons = 0;
    int swaps = 0;
    int writes = 0;
};

// Save the current state of the array.
void saveStep(SortResult& result, string type,
              int i, int j, const vector<int>& arr) {
    result.steps.push_back({type, i, j, arr});
}

// --------------------------------------------------
// 1. BUBBLE SORT
// --------------------------------------------------

void bubbleSort(vector<int>& arr, SortResult& result) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            result.comparisons++;

            saveStep(result, "compare", j, j + 1, arr);

            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                result.swaps++;
                swapped = true;

                saveStep(result, "swap", j, j + 1, arr);
            }
        }

        if (!swapped) break;
    }
}

// --------------------------------------------------
// 2. SELECTION SORT
// --------------------------------------------------

void selectionSort(vector<int>& arr, SortResult& result) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            result.comparisons++;

            saveStep(result, "compare", minIndex, j, arr);

            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
            result.swaps++;

            saveStep(result, "swap", i, minIndex, arr);
        }
    }
}

// --------------------------------------------------
// 3. INSERTION SORT
// --------------------------------------------------

void insertionSort(vector<int>& arr, SortResult& result) {
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            result.comparisons++;

            saveStep(result, "compare", j, i, arr);

            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                result.writes++;

                saveStep(result, "write", j + 1, j, arr);
                j--;
            } else {
                break;
            }
        }

        arr[j + 1] = key;
        result.writes++;

        saveStep(result, "write", j + 1, i, arr);
    }
}

// --------------------------------------------------
// 4. MERGE SORT
// --------------------------------------------------

void merge(vector<int>& arr, int left, int mid, int right,
           SortResult& result) {

    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        result.comparisons++;

        saveStep(result, "compare", i, j, arr);

        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        } else {
            temp.push_back(arr[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(arr[j]);
        j++;
    }

    for (int k = 0; k < (int)temp.size(); k++) {
        arr[left + k] = temp[k];
        result.writes++;

        saveStep(result, "write", left + k, -1, arr);
    }
}

void mergeSort(vector<int>& arr, int left, int right,
               SortResult& result) {

    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid, result);
    mergeSort(arr, mid + 1, right, result);

    merge(arr, left, mid, right, result);
}

// --------------------------------------------------
// 5. QUICK SORT
// --------------------------------------------------

int partitionArray(vector<int>& arr, int low, int high,
                   SortResult& result) {

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        result.comparisons++;

        saveStep(result, "compare", j, high, arr);

        if (arr[j] < pivot) {
            i++;

            if (i != j) {
                swap(arr[i], arr[j]);
                result.swaps++;

                saveStep(result, "swap", i, j, arr);
            }
        }
    }

    if (i + 1 != high) {
        swap(arr[i + 1], arr[high]);
        result.swaps++;

        saveStep(result, "swap", i + 1, high, arr);
    }

    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high,
               SortResult& result) {

    if (low < high) {
        int pivotIndex = partitionArray(arr, low, high, result);

        quickSort(arr, low, pivotIndex - 1, result);
        quickSort(arr, pivotIndex + 1, high, result);
    }
}

// --------------------------------------------------
// MAIN SORTING FUNCTION
// --------------------------------------------------

SortResult generateSortingSteps(vector<int> arr, string algorithm) {

    SortResult result;

    // Save the original array.
    saveStep(result, "start", -1, -1, arr);

    if (algorithm == "bubble") {
        bubbleSort(arr, result);
    }
    else if (algorithm == "selection") {
        selectionSort(arr, result);
    }
    else if (algorithm == "insertion") {
        insertionSort(arr, result);
    }
    else if (algorithm == "merge") {
        if (!arr.empty()) {
            mergeSort(arr, 0, (int)arr.size() - 1, result);
        }
    }
    else if (algorithm == "quick") {
        if (!arr.empty()) {
            quickSort(arr, 0, (int)arr.size() - 1, result);
        }
    }

    // Save the final sorted array.
    saveStep(result, "done", -1, -1, arr);

    return result;
}

// --------------------------------------------------
// CONVERT SORTING RESULT INTO JSON
// --------------------------------------------------

string resultToJSON(const SortResult& result) {
    ostringstream json;

    json << "{\"steps\":[";

    for (int i = 0; i < (int)result.steps.size(); i++) {
        const Step& step = result.steps[i];

        if (i > 0) json << ",";

        json << "{";
        json << "\"type\":\"" << step.type << "\",";
        json << "\"i\":" << step.i << ",";
        json << "\"j\":" << step.j << ",";
        json << "\"array\":[";

        for (int j = 0; j < (int)step.array.size(); j++) {
            if (j > 0) json << ",";
            json << step.array[j];
        }

        json << "]}";
    }

    json << "],";

    json << "\"comparisons\":" << result.comparisons << ",";
    json << "\"swaps\":" << result.swaps << ",";
    json << "\"writes\":" << result.writes;

    json << "}";

    return json.str();
}
