
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

// Structure to store each sorting step
struct Step {
    string type;
    int i, j;
    vector<int> array;
};

// Structure to store complete result
struct SortResult {
    vector<Step> steps;
    int comparisons = 0;
    int swaps = 0;
};

// Function to save a sorting step
void saveStep(SortResult& result, string type,
              int i, int j, vector<int> arr) {
    result.steps.push_back({type, i, j, arr});
}

// 1. Bubble Sort
void bubbleSort(vector<int>& arr, SortResult& r) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            r.comparisons++;
            saveStep(r, "compare", j, j + 1, arr);

            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                r.swaps++;

                saveStep(r, "swap", j, j + 1, arr);
            }
        }
    }
}

// 2. Selection Sort
void selectionSort(vector<int>& arr, SortResult& r) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            r.comparisons++;

            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
            r.swaps++;

            saveStep(r, "swap", i, minIndex, arr);
        }
    }
}

// 3. Insertion Sort
void insertionSort(vector<int>& arr, SortResult& r) {
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            r.comparisons++;

            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// 4. Merge Sort
void merge(vector<int>& arr, int left, int mid,
           int right, SortResult& r) {

    vector<int> temp;
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        r.comparisons++;

        if (arr[i] < arr[j]) {
            temp.push_back(arr[i]);
            i++;
        }
        else {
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

    for (int k = 0; k < temp.size(); k++) {
        arr[left + k] = temp[k];
    }
}

void mergeSort(vector<int>& arr, int left, int right,
               SortResult& r) {

    if (left >= right)
        return;

    int mid = (left + right) / 2;

    mergeSort(arr, left, mid, r);
    mergeSort(arr, mid + 1, right, r);

    merge(arr, left, mid, right, r);
}

// 5. Quick Sort
int partition(vector<int>& arr, int low, int high,
              SortResult& r) {

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        r.comparisons++;

        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            r.swaps++;
        }
    }

    swap(arr[i + 1], arr[high]);
    r.swaps++;

    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high,
               SortResult& r) {

    if (low < high) {
        int p = partition(arr, low, high, r);

        quickSort(arr, low, p - 1, r);
        quickSort(arr, p + 1, high, r);
    }
}

// Main function to select sorting algorithm
SortResult generateSortingSteps(vector<int> arr, string algorithm) {

    SortResult r;

    saveStep(r, "start", -1, -1, arr);

    if (algorithm == "bubble")
        bubbleSort(arr, r);

    else if (algorithm == "selection")
        selectionSort(arr, r);

    else if (algorithm == "insertion")
        insertionSort(arr, r);

    else if (algorithm == "merge")
        mergeSort(arr, 0, arr.size() - 1, r);

    else if (algorithm == "quick")
        quickSort(arr, 0, arr.size() - 1, r);

    saveStep(r, "done", -1, -1, arr);

    return r;
}

// Convert result into JSON
string resultToJSON(SortResult r) {

    stringstream json;

    json << "{\"steps\":[";

    for (int i = 0; i < r.steps.size(); i++) {

        if (i > 0)
            json << ",";

        json << "{\"type\":\"" << r.steps[i].type << "\",";
        json << "\"i\":" << r.steps[i].i << ",";
        json << "\"j\":" << r.steps[i].j << ",";
        json << "\"array\":[";

        for (int j = 0; j < r.steps[i].array.size(); j++) {
            if (j > 0)
                json << ",";

            json << r.steps[i].array[j];
        }

        json << "]}";
    }

    json << "],";
    json << "\"comparisons\":" << r.comparisons << ",";
    json << "\"swaps\":" << r.swaps << "}";

    return json.str();
}
