//*************************************************************
//
//Danil Alieinikov
//H00880905
//CSC122-01
//
//I certify that this is my work and where appropriate an extension
//of the starter code provided by the assignment
//*************************************************************


#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

class NameSearcher {
private:
    std::vector<std::string> names;

public:
    bool loadFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                names.push_back(trim(line));
            }
        }

        file.close();
        return true;
    }

    int searchName(const std::string& target) {
        std::string targetLower = toLower(target);

        for (size_t i = 0; i < names.size(); ++i) {
            if (toLower(names[i]) == targetLower) {
                return static_cast<int>(i); // Return index
            }
        }

        return -1; // Not found
    }

private:
    std::string toLower(const std::string& str) {
        std::string lower = str;
        std::transform(lower.begin(), lower.end(), lower.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return lower;
    }

    std::string trim(const std::string& str) {
        const std::string whitespace = " \t\r\n";
        size_t start = str.find_first_not_of(whitespace);
        size_t end = str.find_last_not_of(whitespace);
        return (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
    }
};

int main() {
    NameSearcher searcher;
    std::string filename;

    // File opening loop
    while (true) {
        std::cout << "Please enter the name of your names file:  ";
        std::getline(std::cin, filename);

        if (searcher.loadFile(filename)) {
            std::cout << "File '" << filename << "' opened successfully!\n\n";
            break;
        } else {
            std::cout << "I'm sorry, I could not open '" << filename << "'.\n\n";
        }
    }

    // Search loop
    std::string nameToFind;
    char choice;
    do {
        std::cout << "What name would you like to find in this file?  ";
        std::getline(std::cin, nameToFind);

        int index = searcher.searchName(nameToFind);

        if (index != -1) {
            std::cout << "'" << nameToFind << "' is the " << (index + 1)
                      << (index == 0 ? "st" :
                         index == 1 ? "nd" :
                         index == 2 ? "rd" : "th")
                      << " name in the file!\n\n";
        } else {
            std::cout << "Sorry, '" << nameToFind << "' is not found in the file!\n\n";
        }

        std::cout << "Would you like to search for another name (Y/N): ";
        std::cin >> choice;
        std::cin.ignore(); // clear newline from input buffer
        std::cout << '\n';

    } while (choice == 'Y' || choice == 'y');

    std::cout << "Searching complete.  Goodbye!\n";
    return 0;
}
