#pragma once
#include "Node.h"

enum class TaskFilter {
    ALL,
    URGENCY,
    CATEGORY
};

enum class SortOrder {
    TITLE,
    DEADLINE
};

void lowerStr(std::string& strParam);

bool isDigitChar(char c);

int parseDate(const std::string& dateStr);

void swapNode(
    TaskNodes node1,
    TaskNodes node2
    );

TaskNodes partition(
    TaskNodes head,
    TaskNodes low,
    TaskNodes high,
    SortOrder sortBy,
    bool ascending);

void quickSort(
    TaskNodes head, 
    TaskNodes low, 
    TaskNodes high, 
    SortOrder sortBy, 
    bool ascending);

TaskNodes filterTasks(TaskNodes head, TaskFilter filterType, const std::string& strParam);

void promptSortAndPrint(TaskNodes head);

void printFilteredTasks(TaskNodes head);