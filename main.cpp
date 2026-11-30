#include <iostream>
#include <string>
#include <limits>
#include "Node.h"
#include "Taskings.h"
#include "Sorting.h"
#include "FileInput.h"

void printBanner() {
    clearScreen();
    std::cout << "\n======================================================================\n";
    std::cout << "                         ZIEZIE'S TO-DO LIST                          \n";
    std::cout << "======================================================================\n";
}

int getMenuChoice() {
    int choice;
    if (!(std::cin >> choice)) {
        clearInputBuffer();
        return -1;
    }
    clearInputBuffer();
    return choice;
}

void pauseScreen() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

void freeAllTasks(TaskNodes &head) {
    while (head != nullptr) {
        TaskNodes temp = head;
        head = head->next;
        delete temp;
    }
}

void operationsMenu(TaskNodes &head) {
    while (true) {
        printBanner();
        std::cout << "                       TO-DO LIST OPERATIONS                          \n";
        std::cout << "----------------------------------------------------------------------\n";
        std::cout << "[1] Add New Task\n";
        std::cout << "[2] Remove Task\n";
        std::cout << "[3] Update Task\n";
        std::cout << "[0] Back\n";
        std::cout << "Enter choice: ";

        int choice = getMenuChoice();

        switch (choice) {
            case 1:
                printBanner();
                handleAddTask(head);
                break;
            case 2:
                printBanner();
                handleDeleteTask(head);
                break;
            case 3:
                printBanner();
                updateTasks(head);
                break;
            case 0:
                return;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                pauseScreen();
                break;
        }
    }
}

void viewTasksMenu(TaskNodes &head) {
    while (true) {
        printBanner();
        std::cout << "                          VIEW TO-DO LIST                             \n";
        printTasks(head);

        std::cout << "\nWhat would you like to do next?\n";
        std::cout << "[1] Filter To-Do List\n";
        std::cout << "[2] Sort To-Do List\n";
        std::cout << "[3] To-Do List Operations (Add / Remove / Update)\n";
        std::cout << "[0] Back to Main Menu\n";
        std::cout << "Enter choice: ";

        int choice = getMenuChoice();

        switch (choice) {
            case 1:
                printFilteredTasks(head);
                break;
            case 2:
                clearScreen();
                promptSortAndPrint(head);
                break;
            case 3:
                operationsMenu(head);
                break;
            case 0:
                return;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                pauseScreen();
                break;
        }
    }
}

int main() {
    const std::string FILENAME = "data.csv";
    TaskNodes head = nullptr;

    loadTasksData(FILENAME, head, 0);

    while (true) {
        printBanner();
        std::cout << "[1] View To-Do List\n";
        std::cout << "[2] Filter To-Do List\n";
        std::cout << "[3] Sort To-Do List\n";
        std::cout << "[4] To-Do List Operations\n";
        std::cout << "[0] Exit\n";
        std::cout << "Enter choice: ";

        int choice = getMenuChoice();

        switch (choice) {
            case 1:
                viewTasksMenu(head);
                break;
            case 2:
                printFilteredTasks(head);
                break;
            case 3:
                clearScreen();
                promptSortAndPrint(head);
                break;
            case 4:
                operationsMenu(head);
                break;
            case 0:
                freeAllTasks(head);
                std::cout << "\nExiting Ziezie's To-Do List. Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                pauseScreen();
                break;
        }
    }
}