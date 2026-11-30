#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <limits>
#include "FileInput.h"
#include "Node.h"

void loadTasksData(const std::string &filename, TaskNodes &head, int maxTasks) {
    std::ifstream iFile(filename);

    if (!iFile.is_open()) {
        std::cout << "\nTask file \"" << filename << "\" was not found.\n";
        char choice;
        while (true) {
            std::cout << "Would you like to create a new task file now? (Y/N): ";
            std::cin >> choice;
            choice = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
            if (choice == 'Y' || choice == 'N') break;
            std::cout << "Invalid input. Please enter 'Y' or 'N': ";
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

        if (choice == 'Y') {
            std::ofstream oFile(filename);
            if (oFile.is_open()) {
                oFile << "title,category,urgency,deadline\n";
                oFile.close();
                std::cout << "Successfully created new file: \"" << filename << "\"\n";
            } else {
                std::cout << "Error: Could not create file \"" << filename << "\".\n";
            }
        } else {
            std::cout << "Proceeding without creating file. System running with 0 initial records.\n";
        }

        std::cout << "Press Enter to return to main menu...";
        std::cin.get();
        return;
    }

    std::string line;
    std::getline(iFile, line); 

    int recordCount = 0;
    TaskNodes tail = nullptr;

    while (std::getline(iFile, line) && (maxTasks == 0 || recordCount < maxTasks)) {
        if (line.empty()) continue;

        std::istringstream ss(line);
        std::string title, category, urgency, deadline;

        std::getline(ss, title, ',');
        std::getline(ss, category, ',');
        std::getline(ss, urgency, ',');
        std::getline(ss, deadline);

        if (!deadline.empty() && deadline.back() == '\r') {
            deadline.pop_back();
        }

        if (title.empty()) title = "-";
        if (category.empty()) category = "-";
        if (urgency.empty()) urgency = "-";
        if (deadline.empty()) deadline = "-";

        std::transform(category.begin(), category.end(), category.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        std::transform(urgency.begin(), urgency.end(), urgency.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        TaskNodes newNode = new Nodes(
            title, category, urgency, deadline, recordCount + 1
        );

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        recordCount++;
    }

    iFile.close();
}