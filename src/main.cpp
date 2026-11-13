#include <iostream>
#include <string>
#include <vector>
#include <limits>

#include "TextIndex.h"
#include "Person.h"
#include "IndexBuilder.h"

using namespace lab;

void printMenu() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "  Lab 2: Alphabetical Index & Search\n";
    std::cout << "========================================\n";
    std::cout << "  1. Build Alphabetical Index from text\n";
    std::cout << "  2. Search word in Alphabetical Index\n";
    std::cout << "  3. Build Person Index & Search by Last Name\n";
    std::cout << "  0. Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "  Choice: ";
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number.\n";
    }
}

int main() {
    IDictionary<std::string, int> textIndex;
    bool indexBuilt = false;

    while (true) {
        printMenu();
        int choice = readInt("");

        if (choice == 0) {
            std::cout << "Bye.\n";
            break;
        }

        switch (choice) {
        case 1: {
            std::string text = readString("Enter text (words separated by spaces):\n> ");
            int pageSize = readInt("Enter page size (in characters): ");
            
            textIndex = TextIndex::BuildIndex(text, pageSize);
            indexBuilt = true;
            
            std::cout << "Index built successfully! Unique words: " << textIndex.Size() << "\n";
            break;
        }
        case 2: {
            if (!indexBuilt) {
                std::cout << "Please build the index first (option 1).\n";
                break;
            }
            std::string word = readString("Enter word to search: ");
            if (textIndex.ContainsKey(word)) {
                std::cout << "Word '" << word << "' found on page " << textIndex.Get(word) << "\n";
            } else {
                std::cout << "Word '" << word << "' not found in index.\n";
            }
            break;
        }
        case 3: {
            std::vector<Person> people;
            people.emplace_back("Ivan", "Ivanov", 1990);
            people.emplace_back("Petr", "Ivanov", 1985);
            people.emplace_back("Anna", "Sidorova", 1995);
            people.emplace_back("Oleg", "Petrov", 2000);
            people.emplace_back("Elena", "Ivanova", 1992);

            auto personIndex = IndexBuilder::BuildLastNameIndex(people);
            
            std::string lastName = readString("Enter last name to search: ");
            if (personIndex.ContainsKey(lastName)) {
                auto found = personIndex.Get(lastName);
                std::cout << "Found " << found.size() << " person(s) with last name '" << lastName << "':\n";
                for (const auto* p : found) {
                    std::cout << "  - " << p->GetFullName() << " (born " << p->GetBirthYear() << ")\n";
                }
            } else {
                std::cout << "No person with last name '" << lastName << "'.\n";
            }
            break;
        }
        default:
            std::cout << "Unknown option.\n";
        }
    }
    return 0;
}