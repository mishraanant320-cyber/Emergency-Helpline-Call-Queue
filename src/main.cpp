#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Helpline.h"

int readInteger(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Input stream closed.");
        }

        std::stringstream input(line);
        int value;
        char extra;

        if (input >> value && !(input >> extra)) {
            return value;
        }

        std::cout << "Please enter a valid whole number.\n";
    }
}

std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            throw std::runtime_error("Input stream closed.");
        }

        if (!value.empty()) {
            return value;
        }

        std::cout << "This field cannot be empty.\n";
    }
}

void displayMenu() {
    std::cout << "\n========================================\n"
              << "       EMERGENCY HELPLINE SYSTEM\n"
              << "========================================\n"
              << "1. Register a new emergency call\n"
              << "2. Answer the next emergency call\n"
              << "3. Display pending calls / queue trace\n"
              << "4. Display queue status\n"
              << "5. Exit\n"
              << "========================================\n";
}

int main() {
    try {
        int capacity = readInteger("Enter maximum queue capacity: ");

        if (capacity <= 0) {
            std::cout << "Capacity must be greater than zero.\n";
            return 1;
        }

        Helpline helpline(capacity);
        bool running = true;

        while (running) {
            displayMenu();
            const int choice = readInteger("Enter your choice: ");

            try {
                switch (choice) {
                    case 1: {
                        const int id = readInteger("Enter call ID: ");
                        const std::string name =
                            readNonEmptyLine("Enter caller name: ");
                        const std::string type =
                            readNonEmptyLine("Enter emergency type: ");
                        const int arrival =
                            readInteger("Enter arrival time (minutes): ");

                        Call newCall(id, name, type, arrival);
                        helpline.registerCall(newCall);
                        break;
                    }

                    case 2: {
                        const int answerTime =
                            readInteger("Enter answer time (minutes): ");
                        helpline.answerCall(answerTime);
                        break;
                    }

                    case 3:
                        helpline.displayCalls();
                        break;

                    case 4:
                        helpline.displayStatus();
                        break;

                    case 5:
                        std::cout << "\nExiting Emergency Helpline System.\n";
                        running = false;
                        break;

                    default:
                        std::cout << "Invalid menu choice. Select 1 to 5.\n";
                }
            } catch (const std::exception& error) {
                std::cout << "\nOperation failed: " << error.what() << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "\nSystem error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

