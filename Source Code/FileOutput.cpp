#include <fstream>
#include <sstream> 
#include <iostream>
#include "Node.h"

void saveTasksData(const std::string &filename, TaskNodes head) {
    std::ofstream oFile(filename);

    if (!oFile.is_open()) {
        std::cout << "Error: Could not open file \"" << filename << "\" for writing.\n";
        return;
    }

    oFile << "title,category,urgency,deadline\n";

    TaskNodes curr = head;
    while (curr != nullptr) {
        oFile << curr->tasks.title << ","
              << curr->tasks.category << ","
              << curr->tasks.urgency << ","
              << curr->tasks.deadline << "\n";
        curr = curr->next;
    }
    oFile.close();
}