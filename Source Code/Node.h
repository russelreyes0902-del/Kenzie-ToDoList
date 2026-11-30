#pragma once
#include <string>

struct TasksData {
    std::string title;
    std::string category;
    std::string urgency;
    std::string deadline;
};

struct Nodes {
    TasksData tasks;
    int count;
    Nodes* next;
    Nodes* prev;

    Nodes(std::string title, 
        std::string category, 
        std::string urgency, 
        std::string deadline,
        int c) {
        tasks = {
            title,
            category,
            urgency,
            deadline
        };
        count = c;
        next = nullptr;
        prev = nullptr;
    }

};

typedef Nodes* TaskNodes;