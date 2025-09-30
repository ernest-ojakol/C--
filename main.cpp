#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

class Task
{
public:
    std::string description;
    bool completed;

    Task(const std::string &desc) : description(desc), completed(false) {}
};

class TodoList
{
private:
    std::vector<Task> tasks;

public:
    void addTask(const std::string &desc)
    {
        if (desc.empty())
        {
            std::cout << "Error: Task description cannot be empty.\n";
            return;
        }
        tasks.emplace_back(desc);
        std::cout << "Added task: \"" << desc << "\"\n";
    }

    void listTasks()
    {
        if (tasks.empty())
        {
            std::cout << "No tasks in the list.\n";
            return;
        }
        std::cout << "\nTo-Do List:\n";
        std::cout << "------------\n";
        for (size_t i = 0; i < tasks.size(); ++i)
        {
            std::cout << i + 1 << ". " << tasks[i].description
                      << (tasks[i].completed ? " [Completed]" : " [Pending]") << "\n";
        }
        std::cout << "------------\n";
    }

    void completeTask(size_t index)
    {
        if (index > 0 && index <= tasks.size())
        {
            if (tasks[index - 1].completed)
            {
                std::cout << "Task already completed: \"" << tasks[index - 1].description << "\"\n";
            }
            else
            {
                tasks[index - 1].completed = true;
                std::cout << "Marked as completed: \"" << tasks[index - 1].description << "\"\n";
            }
        }
        else
        {
            std::cout << "Error: Invalid task number.\n";
        }
    }

    void removeTask(size_t index)
    {
        if (index > 0 && index <= tasks.size())
        {
            std::cout << "Removed task: \"" << tasks[index - 1].description << "\"\n";
            tasks.erase(tasks.begin() + (index - 1));
        }
        else
        {
            std::cout << "Error: Invalid task number.\n";
        }
    }
};

std::string trim(const std::string &str)
{
    std::string trimmed = str;
    trimmed.erase(0, trimmed.find_first_not_of(" \t"));
    trimmed.erase(trimmed.find_last_not_of(" \t") + 1);
    return trimmed;
}

int main()
{
    TodoList todo;
    std::string command;

    while (true)
    {
        std::cout << "\nTo-Do List Manager\n";
        std::cout << "Commands: add <task>, list, complete <number>, remove <number>, quit\n";
        std::cout << "Enter command: ";
        std::getline(std::cin, command);

        // Trim whitespace and convert to lowercase for command parsing
        std::string trimmedCommand = trim(command);
        std::string commandLower = trimmedCommand;
        std::transform(commandLower.begin(), commandLower.end(), commandLower.begin(), ::tolower);

        if (commandLower == "quit")
        {
            std::cout << "Exiting To-Do List Manager.\n";
            break;
        }
        else if (commandLower.substr(0, 3) == "add")
        {
            std::string desc = trim(command.substr(3));
            todo.addTask(desc);
        }
        else if (commandLower == "list")
        {
            todo.listTasks();
        }
        else if (commandLower.substr(0, 8) == "complete")
        {
            try
            {
                size_t index = std::stoi(trim(commandLower.substr(8)));
                todo.completeTask(index);
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: Invalid number for complete command.\n";
            }
        }
        else if (commandLower.substr(0, 6) == "remove")
        {
            try
            {
                size_t index = std::stoi(trim(commandLower.substr(6)));
                todo.removeTask(index);
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: Invalid number for remove command.\n";
            }
        }
        else
        {
            std::cout << "Error: Unknown command. Please try again.\n";
        }
    }

    return 0;
}