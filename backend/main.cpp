
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include "httplib.h"
#include "sorting.cpp"

using namespace std;

int main() {

    httplib::Server server;

    // Connect frontend
    server.set_mount_point("/", "./frontend");

    // Sorting API
    server.Post("/sort", [](const httplib::Request& req,
                            httplib::Response& res) {

        stringstream input(req.body);

        string algorithm;
        getline(input, algorithm);

        string arrayText;
        getline(input, arrayText);

        // Convert input into integer array
        vector<int> arr;
        stringstream ss(arrayText);
        string number;

        while (getline(ss, number, ',')) {
            arr.push_back(stoi(number));
        }

        // Generate sorting result
        SortResult result = generateSortingSteps(arr, algorithm);

        // Convert into JSON
        string output = resultToJSON(result);

        // Send result to frontend
        res.set_content(output, "application/json");
    });

    cout << "Sorting Visualizer Started!" << endl;
    cout << "Open http://localhost:8080" << endl;

    server.listen("127.0.0.1", 8080);

    return 0;
}
