#pragma once
#include <string>
#include "Node.h"

void clearScreen();

TaskNodes getMiddleNode(TaskNodes low, TaskNodes high);

TaskNodes tail(TaskNodes &head);

void clearInputBuffer();

void printTasks(TaskNodes &head);

void createNewTask(
    TaskNodes &head, 
    std::string title, 
    std::string category, 
    std::string urgency, 
    std::string deadline);

void deleteTask(TaskNodes &head, int position);

void handleAddTask(TaskNodes &head);

void handleDeleteTask(TaskNodes &head);

void updateTasks(TaskNodes &head);