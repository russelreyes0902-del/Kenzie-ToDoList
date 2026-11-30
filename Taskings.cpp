#include <string>
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include "Node.h"
#include "Taskings.h"
#include "Sorting.h"
#include "FileOutput.h"

void clearScreen() {
#ifdef _WIN32
    system("cls");   
#else
    system("clear"); 
#endif
}

TaskNodes getMiddleNode(TaskNodes low, TaskNodes high) {
    TaskNodes slow = low;
    TaskNodes fast = slow;

    while (fast != high && fast->next != high) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

TaskNodes tail(TaskNodes &head) {
    if (head == nullptr) return nullptr;

    TaskNodes curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    return curr;
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

void printTasks(TaskNodes &head) {
    if (head == nullptr) {
        std::cout << "\nThere are no tasks available.\n";
        return;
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
}

void createNewTask(
    TaskNodes &head, 
    std::string title, 
    std::string category, 
    std::string urgency, 
    std::string deadline) {
    
    if (head == nullptr) {
        head = new Nodes(title, category, urgency, deadline, 1);
        saveTasksData("data.csv", head);
        return;
    }

    TaskNodes curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }

    TaskNodes newTask = new Nodes(title, category, urgency, deadline, curr->count + 1);

    curr->next = newTask;
    newTask->prev = curr;
    saveTasksData("data.csv", head);
}

void deleteTask(TaskNodes &head, int position) {
    if (head == nullptr || position < 1) return;

    TaskNodes curr = head;
    int count = 1;
    while (count < position && curr != nullptr) {
        curr = curr->next;
        count++;
    }

    if (curr == nullptr) return;

    if (curr == head) {
        head = curr->next;
    }

    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    }

    TaskNodes temp = curr->next;
    while (temp != nullptr) {
        temp->count--;
        temp = temp->next;
    }

    delete curr;
    saveTasksData("data.csv", head);
}

void handleAddTask(TaskNodes &head) {
    std::cout << "                            ADD NEW TASK                              \n";
    std::cout << "----------------------------------------------------------------------\n";
    std::cout << "(Enter 0 at any prompt to cancel and go back)\n\n";

    std::string title, category, urgency, deadline;

    while (true) {
        std::cout << "Enter Task Title: ";
        std::getline(std::cin, title);
        if (title == "0") return;
        if (!title.empty() && title.find(',') == std::string::npos) break;
        std::cout << "Invalid input. Title cannot be empty or contain commas.\n";
    }

    while (true) {
        std::cout << "Enter Category (e.g., school, work, personal): ";
        std::getline(std::cin, category);
        if (category == "0") return;
        if (!category.empty() && category.find(',') == std::string::npos) {
            lowerStr(category);
            break;
        }
        std::cout << "Invalid input. Category cannot be empty or contain commas.\n";
    }

    while (true) {
        std::cout << "Enter Urgency (low, medium, high): ";
        std::getline(std::cin, urgency);
        if (urgency == "0") return;
        lowerStr(urgency);
        if (urgency == "low" || urgency == "medium" || urgency == "high") break;
        std::cout << "Invalid input. Please enter low, medium, or high.\n";
    }

    while (true) {
        std::cout << "Enter Deadline (YYYY-MM-DD or DD-MM-YYYY): ";
        std::getline(std::cin, deadline);
        if (deadline == "0") return;
        if (parseDate(deadline) != 0) break;
        std::cout << "Invalid date format. Use YYYY-MM-DD or DD-MM-YYYY.\n";
    }

    createNewTask(head, title, category, urgency, deadline);
    std::cout << "\nTask added and saved successfully!\n";
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

void handleDeleteTask(TaskNodes &head) {
    std::cout << "                            REMOVE TASK                               \n";
    std::cout << "----------------------------------------------------------------------\n";

    if (head == nullptr) {
        std::cout << "\nThere are no tasks available to remove.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }

    printTasks(head);

    int position;
    std::cout << "\nEnter the task number (No.) to remove (0 to go back): ";
    if (!(std::cin >> position)) {
        clearInputBuffer();
        std::cout << "Invalid input.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }
    clearInputBuffer();

    if (position == 0) return;

    int totalTasks = 0;
    for (TaskNodes curr = head; curr != nullptr; curr = curr->next) {
        totalTasks++;
    }

    if (position < 1 || position > totalTasks) {
        std::cout << "Invalid task number.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }

    deleteTask(head, position);
    std::cout << "\nTask #" << position << " removed successfully!\n";
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

void updateTasks(TaskNodes &head) {
    std::cout << "                            UPDATE TASK                               \n";
    std::cout << "----------------------------------------------------------------------\n";

    if (head == nullptr) {
        std::cout << "\nThere are no tasks available to update.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }

    printTasks(head);

    int position;
    std::cout << "\nEnter the task number (No.) to update (0 to cancel): ";
    if (!(std::cin >> position)) {
        clearInputBuffer();
        std::cout << "Invalid input.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }
    clearInputBuffer();

    if (position == 0) return;

    TaskNodes curr = head;
    int count = 1;
    while (curr != nullptr && count < position) {
        curr = curr->next;
        count++;
    }

    if (curr == nullptr || position < 1) {
        std::cout << "Task number not found.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }

    std::cout << "\nWhat would you like to update?\n";
    std::cout << "[1] Title\n";
    std::cout << "[2] Category\n";
    std::cout << "[3] Urgency\n";
    std::cout << "[4] Deadline\n";
    std::cout << "[5] Update All Fields\n";
    std::cout << "[0] Cancel\n";
    std::cout << "Enter choice: ";

    int fieldChoice;
    if (!(std::cin >> fieldChoice)) {
        clearInputBuffer();
        std::cout << "\nInvalid choice!\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }
    clearInputBuffer();

    if (fieldChoice == 0) return;

    if (fieldChoice < 1 || fieldChoice > 5) {
        std::cout << "Invalid menu choice.\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
        return;
    }

    if (fieldChoice == 1 || fieldChoice == 5) {
        std::string newTitle;
        std::cout << "Enter new title: ";
        std::getline(std::cin, newTitle);
        if (!newTitle.empty() && newTitle.find(',') == std::string::npos) {
            curr->tasks.title = newTitle;
        } else {
            std::cout << "Invalid title (cannot be empty or contain commas). Title unchanged.\n";
        }
    }

    if (fieldChoice == 2 || fieldChoice == 5) {
        std::string newCategory;
        std::cout << "Enter new category: ";
        std::getline(std::cin, newCategory);
        if (!newCategory.empty() && newCategory.find(',') == std::string::npos) {
            lowerStr(newCategory);
            curr->tasks.category = newCategory;
        } else {
            std::cout << "Invalid category (cannot be empty or contain commas). Category unchanged.\n";
        }
    }

    if (fieldChoice == 3 || fieldChoice == 5) {
        std::string newUrgency;
        std::cout << "Enter new urgency (low, medium, high): ";
        std::getline(std::cin, newUrgency);
        lowerStr(newUrgency);
        if (newUrgency == "low" || newUrgency == "medium" || newUrgency == "high") {
            curr->tasks.urgency = newUrgency;
        } else {
            std::cout << "Invalid urgency (must be low, medium, or high). Urgency unchanged.\n";
        }
    }

    if (fieldChoice == 4 || fieldChoice == 5) {
        std::string newDeadline;
        std::cout << "Enter new deadline (YYYY-MM-DD or DD-MM-YYYY): ";
        std::getline(std::cin, newDeadline);
        if (parseDate(newDeadline) != 0) {
            curr->tasks.deadline = newDeadline;
        } else {
            std::cout << "Invalid date format. Deadline unchanged.\n";
        }
    }

    saveTasksData("data.csv", head);
    std::cout << "\nTask #" << position << " updated successfully.\n";
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}