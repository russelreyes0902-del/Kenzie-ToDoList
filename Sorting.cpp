#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include "Node.h"
#include "Taskings.h"
#include "Sorting.h"

void lowerStr(std::string& strParam) {
    std::transform(strParam.begin(), strParam.end(), strParam.begin(),
                   [](unsigned char c) { return std::tolower(c); });
}

bool isDigitChar(char c) {
    if (c >= '0' && c <= '9') return true;
    else return false;
}

int parseDate(const std::string& dateStr) {
    if (dateStr.length() != 10) return 0;

    if (dateStr[4] == '-' && dateStr[7] == '-') {
            if (!isDigitChar(dateStr[0]) || !isDigitChar(dateStr[1]) ||
            !isDigitChar(dateStr[2]) || !isDigitChar(dateStr[3]) ||
            !isDigitChar(dateStr[5]) || !isDigitChar(dateStr[6]) ||
            !isDigitChar(dateStr[8]) || !isDigitChar(dateStr[9])) {
            return 0;
        }
        int year = (dateStr[0] - '0') * 1000 + (dateStr[1] - '0') * 100 +
                   (dateStr[2] - '0') * 10 + (dateStr[3] - '0');
        int month = (dateStr[5] - '0') * 10 + (dateStr[6] - '0');
        int day = (dateStr[8] - '0') * 10 + (dateStr[9] - '0');

        return year * 10000 + month * 100 + day;
    }

        else if (dateStr[2] == '-' && dateStr[5] == '-') {
            if (!isDigitChar(dateStr[0]) || !isDigitChar(dateStr[1]) ||
                !isDigitChar(dateStr[3]) || !isDigitChar(dateStr[4]) ||
                !isDigitChar(dateStr[6]) || !isDigitChar(dateStr[7]) ||
                !isDigitChar(dateStr[8]) || !isDigitChar(dateStr[9])) {
            return 0;
        }

        int day = (dateStr[0] - '0') * 10 + (dateStr[1] - '0');
        int month = (dateStr[3] - '0') * 10 + (dateStr[4] - '0');
        int year = (dateStr[6] - '0') * 1000 + (dateStr[7] - '0') * 100 +
                   (dateStr[8] - '0') * 10 + (dateStr[9] - '0');

        return year * 10000 + month * 100 + day;
        }
        else return 0;
}

void swapNode(
    TaskNodes node1,
    TaskNodes node2
    ) {
    if (!node1 || !node2 || node1 == node2) return;
    
    TasksData temp = node1->tasks;
    node1->tasks = node2->tasks;
    node2->tasks = temp;
    
    int tempCount = node1->count;
    node1->count = node2->count;
    node2->count = tempCount;
}

bool shouldSwap(
    TaskNodes current,
    TaskNodes pivot,
    SortOrder sortBy,
    bool ascending) {
    
    if (sortBy == SortOrder::TITLE) {
        if (current->tasks.title != pivot->tasks.title) {
            return ascending ? (current->tasks.title <= pivot->tasks.title)
                             : (current->tasks.title >= pivot->tasks.title);
        }
        return ascending ? (current->count <= pivot->count) 
                         : (current->count >= pivot->count);
    }

    else if (sortBy == SortOrder::DEADLINE) {
        int currDate = parseDate(current->tasks.deadline);
        int pivDate = parseDate(pivot->tasks.deadline);

        if (currDate != pivDate)  return ascending ? (currDate <= pivDate) : (currDate >= pivDate);
        
        return ascending ? (current->count <= pivot->count)
                         : (current->count >= pivot->count); 
    }
    return false;
}

TaskNodes partition(
    TaskNodes head,
    TaskNodes low,
    TaskNodes high,
    SortOrder sortBy,
    bool ascending) {
    
    TaskNodes mid = getMiddleNode(low, high);
    swapNode(mid, high);
    
    TaskNodes i = nullptr;

    for (TaskNodes j = low; j != high; j = j->next) {
        if (shouldSwap(j, high, sortBy, ascending) == true) {
            if (i == nullptr) i = low;
            else i = i->next;
            swapNode(i, j);
        }
    }

    if (i == nullptr) i = low;
    else i = i->next;
    swapNode(i, high);
    return i;
}

void quickSort(
    TaskNodes head, 
    TaskNodes low, 
    TaskNodes high, 
    SortOrder sortBy, 
    bool ascending) {
    
    if (high != nullptr && low != high && low != high->next) {
        TaskNodes pivotNode = partition(head, low, high, sortBy, ascending);
        quickSort(head, low, pivotNode->prev, sortBy, ascending);
        quickSort(head, pivotNode->next, high, sortBy, ascending);
    }
}

TaskNodes filterTasks(TaskNodes head, TaskFilter filterType, const std::string& strParam) {
    TaskNodes filteredHead = nullptr;
    TaskNodes filteredTail = nullptr;

    std::string inputParam = strParam;
    lowerStr(inputParam);

    for (TaskNodes curr = head; curr != nullptr; curr = curr->next) {
        bool matches = false;
        TasksData data = curr->tasks;
        if (filterType == TaskFilter::ALL) matches = true;

        else if (filterType == TaskFilter::URGENCY) {
            if (data.urgency == inputParam) matches = true;
        }

        else if (filterType == TaskFilter::CATEGORY) {
            if (data.category == inputParam) matches = true;
        }

        if (matches == true) {
            TaskNodes newNode = new Nodes(
                data.title,
                data.category,
                data.urgency,
                data.deadline,
                curr->count
            );

            if (filteredHead == nullptr) {
                filteredHead = newNode;
                filteredTail = newNode;
            }
            else {
                filteredTail->next = newNode;
                newNode->prev = filteredTail;
                filteredTail = newNode;
            }
        }
    }
    return filteredHead;
}

void promptSortAndPrint(TaskNodes head) {
    if (head == nullptr) {
        std::cout << "\nThere are no tasks available.\n";
        return;
    }

    std::cout << "Sort your Tasks By:\n";
    std::cout << "[1]. Title\n";
    std::cout << "[2]. Deadline\n";
    std::cout << "[3]. Keep Default Order (No Sort)\n";
    std::cout << "Enter your choice by entering the number (i.e, 2): ";

    int sortChoice;
    if (!(std::cin >> sortChoice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    if (sortChoice < 1 || sortChoice > 3) return;

    bool isCopy = false;

    if (sortChoice == 1 || sortChoice == 2) {
        SortOrder selectedField = (sortChoice == 1) ? SortOrder::TITLE : SortOrder::DEADLINE;

        std::cout << "\nSelect Sort Order:\n";
        std::cout << "[1] Ascending (Lowest to Highest / Oldest to Newest)\n";
        std::cout << "[2] Descending (Highest to Lowest / Newest to Oldest)\n";
        std::cout << "Enter choice: ";

        int orderChoice;
        if (!(std::cin >> orderChoice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            orderChoice = 1;
        }

        bool isAscending = true;
        if (orderChoice == 2) isAscending = false;
        else if (orderChoice != 1) {
            std::cout << "Invalid choice. Defaulting to ascending.\n";
        }

        head = filterTasks(head, TaskFilter::ALL, "");
        isCopy = true;

        TaskNodes tailNode = tail(head);
        quickSort(head, head, tailNode, selectedField, isAscending);
    }

    std::cout << "\n----------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(6)  << "No."
              << std::setw(25) << "Title"
              << std::setw(15) << "Category"
              << std::setw(12) << "Urgency"
              << std::setw(12) << "Deadline" << "\n";
    std::cout << "----------------------------------------------------------------------\n";

    TaskNodes curr = head;
    while (curr != nullptr) {
        std::cout << std::left
                  << std::setw(6)  << curr->count
                  << std::setw(25) << curr->tasks.title
                  << std::setw(15) << curr->tasks.category
                  << std::setw(12) << curr->tasks.urgency
                  << std::setw(12) << curr->tasks.deadline << "\n";
        curr = curr->next;
    }
    std::cout << "----------------------------------------------------------------------\n";

    if (isCopy) {
        while (head != nullptr) {
            TaskNodes temp = head;
            head = head->next;
            delete temp;
        }
    }

    std::cout << "\nPress Enter to return...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void printFilteredTasks(TaskNodes head) {
    if (head == nullptr) {
        std::cout << "\nThere are no tasks available.\n";
        return;
    }

    clearScreen();


    std::cout << "\n======================================================================\n";
    std::cout << "                      ZIEZIE'S TO-DO LIST SYSTEM                      \n";
    std::cout << "======================================================================\n";
    std::cout << "[1] Filter by Urgency\n";
    std::cout << "[2] Filter by Category\n";
    std::cout << "Enter choice: ";

    int filterChoice;
    if (!(std::cin >> filterChoice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Press Enter to return...";
        std::cin.get();
        return;
    }

    if (filterChoice == 0) return;

    TaskNodes filteredList = nullptr;

    if (filterChoice == 1) {
        std::string urgencyParam;
        std::cout << "Enter name of urgency: ";
        std::getline(std::cin >> std::ws, urgencyParam);
        lowerStr(urgencyParam);
        filteredList = filterTasks(head, TaskFilter::URGENCY, urgencyParam);
    }

    else if (filterChoice == 2) {
        std::string categoryParam;
        std::cout << "Enter name of category: ";
        std::getline(std::cin >> std::ws, categoryParam);
        lowerStr(categoryParam);
        filteredList = filterTasks(head, TaskFilter::CATEGORY, categoryParam);
    }

    if (filteredList != nullptr) {
        std::cout << "\n----------------------------------------------------------------------\n";
        std::cout << std::left
                  << std::setw(6)  << "No."
                  << std::setw(25) << "Title"
                  << std::setw(15) << "Category"
                  << std::setw(12) << "Urgency"
                  << std::setw(12) << "Deadline" << "\n";
        std::cout << "----------------------------------------------------------------------\n";

        TaskNodes curr = filteredList;
        while (curr != nullptr) {
            std::cout << std::left
                      << std::setw(6)  << curr->count
                      << std::setw(25) << curr->tasks.title
                      << std::setw(15) << curr->tasks.category
                      << std::setw(12) << curr->tasks.urgency
                      << std::setw(12) << curr->tasks.deadline << "\n";
            curr = curr->next;
        }
        std::cout << "----------------------------------------------------------------------\n";


        while (filteredList != nullptr) {
            TaskNodes temp = filteredList;
            filteredList = filteredList->next;
            delete temp;
        }
    } 
    else {
        std::cout << "\nNo tasks matched your filter.\n";
    }

    std::cout << "\nPress Enter to return...";
    std::cin.get();
}

