#pragma once

#include "Scripts/Init.hpp"
#include "Mesh/Mesh.hpp"
#include "Input/Input.hpp"

#include <functional>
#include <string>
#include <vector>

class System
{
private:
    std::vector<std::function<void()>> StartTask;
    std::vector<std::string> StartTaskName;

    std::vector<std::function<void()>> UpdateTask;
    std::vector<std::string> UpdateTaskName;

public:
    void AddStart (std::function<void()> Callable)
    {
        StartTask.push_back(Callable);
    }

    void AddStart (std::function<void()> Callable, std::string DebugName)
    {
        StartTask.push_back(Callable);
        StartTaskName.push_back(DebugName);
    }

    void AddUpdate (std::function<void()> Callable)
    {
        UpdateTask.push_back(Callable);
    }

    void AddUpdate (std::function<void()> Callable, std::string DebugName)
    {
        UpdateTask.push_back(Callable);
        UpdateTaskName.push_back(DebugName);
    }

    void PrintUpdate ()
    {
        std::cout << "Assigned update:\n";
        for (std::string& Name : UpdateTaskName)
        {
            std::cout << Name << '\n';
        }
        std::cout << "===============\n";
    }

    void Start ()
    {
        for (std::function<void()>& t : StartTask)
        {
            t();
        }
    }

    void Update ()
    {
        for (std::function<void()>& t : UpdateTask)
        {
            t();
        }
    }
};