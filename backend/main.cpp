
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <cctype>

#include "httplib.h"
#include "sorting.cpp"

using namespace std;

int main() {

    httplib::Server server;

    // Maximum request size
    server.set_payload_max_length(10000);

    // Serve frontend files
    server.set_mount_point("/", "./frontend");

    // --------------------------------------------------
    // SORTING API
    // --------------------------------------------------

    server.Post("/sort", [](const httplib::Request& req,
                            httplib::Response& res) {

        try {

            // Request format:
            // algorithm
            // number1,number2,number3

            stringstream input(req.body);

            string algorithm;
            getline(input, algorithm);

            // Remove whitespace from algorithm name
            while (!algorithm.empty() &&
                   isspace((unsigned char)algorithm.back())) {
                algorithm.pop_back();
            }

            size_t first = algorithm.find_first_not_of(" \t\r");

            if (first != string::npos) {
                algorithm = algorithm.substr(first);
            }

            // Check selected algorithm
            vector<string> allowed = {
                "bubble", "selection", "insertion",
                "merge", "quick"
            };

            bool validAlgorithm = false;

            for (const string& name : allowed) {
                if (algorithm == name) {
                    validAlgorithm = true;
                    break;
                }
            }

            if (!validAlgorithm) {
                res.status = 400;
                res.set_content(
                    "Invalid sorting algorithm.",
                    "text/plain"
                );
                return;
            }

            // Read array values
            string arrayText;
            getline(input, arrayText);

            stringstream arrayStream(arrayText);

            vector<int> arr;
            string value;

            while (getline(arrayStream, value, ',')) {

                // Trim spaces
                size_t start = value.find_first_not_of(" \t\r");
                size_t end = value.find_last_not_of(" \t\r");

                if (start == string::npos) {
                    throw runtime_error("Empty array element.");
                }

                value = value.substr(start, end - start + 1);

                size_t used = 0;
                int number = stoi(value, &used);

                if (used != value.size()) {
                    throw runtime_error("Invalid array value.");
                }

                if (number < -100000 || number > 100000) {
                    throw runtime_error("Numbers must be between -100000 and 100000.");
                }

                arr.push_back(number);

                if (arr.size() > 100) {
                    throw runtime_error("Maximum array size is 100.");
                }
            }

            if (arr.empty()) {
                throw runtime_error("Please enter an array.");
            }

            // Generate sorting steps
            SortResult result = generateSortingSteps(arr, algorithm);

            // Convert result into JSON
            string response = resultToJSON(result);

            res.set_content(response, "application/json");

        }
        catch (const exception& e) {

            res.status = 400;

            res.set_content(
                string("Error: ") + e.what(),
                "text/plain"
            );
        }
    });

    // --------------------------------------------------
    // START SERVER
    // --------------------------------------------------

    cout << "Sorting Visualizer server started!" << endl;
    cout << "Open http://localhost:8080 in your browser." << endl;

    server.listen("127.0.0.1", 8080);

    return 0;
}
