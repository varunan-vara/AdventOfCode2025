#include "../Utils/AoCUtils.h"
#include <iostream>
#include <algorithm>

long long area (std::pair<int,int> one, std::pair<int,int> two) {
    return ((long long)(std::max(one.first, two.first) - std::min(one.first, two.first) + 1)) * \
           ((long long)(std::max(one.second, two.second) - std::min(one.second, two.second) + 1));
}

int main (int argc, char *argv[]) {
    // Do not change this line - this gets the FileInput type
    std::string fileName = argv[0];
    AoCUtils::InputFile challengeInput = AoCUtils::getFileInput(fileName);


    std::vector<std::vector<std::string>> coordinateStrings = challengeInput.getDelimited2DArray(',');
    std::vector<std::pair<int,int>> coordinates;

    for (std::vector<std::string> coordinateString : coordinateStrings) {
        coordinates.push_back(std::pair<int,int>{stoi(coordinateString[0]), stoi(coordinateString[1])});
    }

    long long largest = 0, largestPartTwo = 0;
    
    for (int i = 0; i < coordinates.size(); i++) {
        for (int j = i + 1; j < coordinates.size(); j++) {
            largest = std::max(largest, area(coordinates[i], coordinates[j]));

            // Rectangle formed by coordinates i and j, check the entire edge is green
            auto [left, right] = std::minmax(coordinates[i].first, coordinates[j].first);
            auto [top, bottom] = std::minmax(coordinates[i].second, coordinates[j].second);
            bool valid = true;
            for (int k = 0; k < coordinates.size(); k++) {
                int kNext = (k + 1 >= coordinates.size()) ? 0 : k + 1;
                auto [x1, x2] = std::minmax(coordinates[k].first, coordinates[kNext].first);
                auto [y1, y2] = std::minmax(coordinates[k].second, coordinates[kNext].second);
                if (x1 < right && x2 > left && y1 < bottom && y2 > top) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                largestPartTwo = std::max(largestPartTwo, area(coordinates[i], coordinates[j]));
            }
        }
    }

    std::cout << "Part 1 : " << largest << std::endl;
    std::cout << "Part 2 : " << largestPartTwo << std::endl;
}