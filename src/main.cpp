#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <sstream>

#include "TextIndex.h"
#include "Person.h"
#include "IndexBuilder.h"
#include "DynamicArray.h"
#include "BSTDictionary.h"

using namespace lab;

void printMenu() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "  Lab 2: Alphabetical Index & Search\n";
    std::cout << "========================================\n";
    std::cout << "  1. Enter text manually & Build Index\n";
    std::cout << "  2. Load text from file & Build Index\n";
    std::cout << "  3. Search word in Alphabetical Index\n";
    std::cout << "  4. Enter people manually & Build Index\n";
    std::cout << "  5. Load people from file & Build Index\n";
    std::cout << "  6. Search person by Last Name\n";
    std::cout << "  7. Show unique words (using ISet)\n";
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

std::string loadFileToString(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

DynamicArray<Person> loadPeopleFromFile(const std::string& filename) {
    DynamicArray<Person> people;
    std::ifstream file(filename);
    if (!file.is_open()) return people;

    std::string first, last;
    int year;
    while (file >> first >> last >> year) {
        people.push_back(Person(first, last, year));
    }
    return people;
}

int main() {
    BSTDictionary<std::string, DynamicArray<int>> textIndex;
    bool textIndexBuilt = false;

    DynamicArray<Person> peopleList;
    bool peopleIndexBuilt = false;
    BSTDictionary<std::string, DynamicArray<Person*>> peopleIndex;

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
            textIndexBuilt = true;
            
            std::cout << "Text index built! Unique words: " << textIndex.Size() << "\n";
            break;
        }
        case 2: {
            std::string text = loadFileToString("../data/text.txt");
            if (text.empty()) {
                std::cout << "Error: Could not open ../data/text.txt.\n";
                break;
            }
            int pageSize = readInt("Enter page size (in characters): ");
            
            textIndex = TextIndex::BuildIndex(text, pageSize);
            textIndexBuilt = true;
            
            std::cout << "Text index built from file! Unique words: " << textIndex.Size() << "\n";
            break;
        }
        case 3: {
            if (!textIndexBuilt) {
                std::cout << "Please build the text index first (options 1 or 2).\n";
                break;
            }
            std::string word = readString("Enter word to search: ");
            if (textIndex.ContainsKey(word)) {
                auto pages = textIndex.Get(word);
                std::cout << "Word '" << word << "' found on pages: ";
                for (std::size_t i = 0; i < pages.size(); ++i) {
                    std::cout << pages[i];
                    if (i != pages.size() - 1) std::cout << ", ";
                }
                std::cout << "\n";
            } else {
                std::cout << "Word '" << word << "' not found.\n";
            }
            break;
        }
        case 4: {
            peopleList.clear();
            int count = readInt("How many people to enter? ");
            for (int i = 0; i < count; ++i) {
                std::cout << "\nPerson #" << (i + 1) << ":\n";
                std::string first = readString("  First name: ");
                std::string last = readString("  Last name: ");
                int year = readInt("  Birth year: ");
                peopleList.push_back(Person(first, last, year));
            }
            
            peopleIndex = IndexBuilder::BuildLastNameIndex(peopleList);
            peopleIndexBuilt = true;
            
            std::cout << "People index built! Unique last names: " << peopleIndex.Size() << "\n";
            break;
        }
        case 5: {
            peopleList = loadPeopleFromFile("../data/people.txt");
            if (peopleList.empty()) {
                std::cout << "Error: Could not open ../data/people.txt.\n";
                break;
            }
            
            peopleIndex = IndexBuilder::BuildLastNameIndex(peopleList);
            peopleIndexBuilt = true;
            
            std::cout << "Loaded " << peopleList.size() << " people. People index built!\n";
            break;
        }
        case 6: {
            if (!peopleIndexBuilt) {
                std::cout << "Please build the people index first (options 4 or 5).\n";
                break;
            }
            std::string lastName = readString("Enter last name to search: ");
            if (peopleIndex.ContainsKey(lastName)) {
                auto found = peopleIndex.Get(lastName);
                std::cout << "Found " << found.size() << " person(s) with last name '" << lastName << "':\n";
                for (std::size_t i = 0; i < found.size(); ++i) {
                    std::cout << "  - " << found[i]->GetFullName() << " (born " << found[i]->GetBirthYear() << ")\n";
                }
            } else {
                std::cout << "No person with last name '" << lastName << "'.\n";
            }
            break;
        }
        case 7: {
            std::string text = readString("Enter text (words separated by spaces):\n> ");

            BSTSet<std::string> uniqueWords = TextIndex::GetUniqueWords(text);
            std::cout << "Unique words count: " << uniqueWords.Size() << "\n";
            std::cout << "Words: ";

            uniqueWords.ForEach([](const std::string& word) {
                std::cout << word << " ";
            });

            std::cout << "\n";
            break;
        }
        default:
            std::cout << "Unknown option.\n";
            break;
        }
    }
    return 0;
}