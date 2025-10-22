#include <iostream>
#include <fstream>
#include "exercise2.hpp"

int sgn(int value)
{
    if (value > 0)
        return 1;
    else
        return -1;
}

int Exercise2::part1(std::string filename) {
    std::ifstream file("/Users/davidbetteridge/helloworld/problem2.txt");
    if (!file.is_open()) 
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return 1;
    }

    auto validLines = 0;
    std::string line;
    while (std::getline(file, line)) 
    {
        int start = 0;
        auto end = line.find(' ', start+1);
        auto lastNumber = -1;
        auto lineIsValid = true;
        auto direction = 0;   // -1 decreasing,  0 unknown,  +1 increasing
        while (start < line.length())
        {
            //  Number begins at start,  and ends at either the next space or EOL
            end = line.find(' ', start + 1);
            if (end == std::string::npos) 
                end = line.length();

            auto number = std::stoi(line.substr(start, end - start));
            if (lastNumber != -1)
            {
                auto diff = abs(lastNumber - number);
                if (diff > 3 || diff == 0) 
                    lineIsValid = false;

                auto newDirection = sgn(lastNumber - number);
                if (direction != 0 && direction != newDirection) {
                    lineIsValid = false;
                }
                direction = newDirection;

            }

            lastNumber = number;
            start = end + 1;
        }

        if (lineIsValid)
            validLines++;
        
    }

    std::cout << validLines << std::endl;
    return validLines;
}


int Exercise2::part2(std::string filename) {
    std::ifstream file("/Users/davidbetteridge/helloworld/problem2.txt");
    if (!file.is_open()) 
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return 1;
    }

    auto validLines = 0;
    std::string line;
    while (std::getline(file, line)) 
    {
        // Split the line based on spaces
        std::vector<int> list;
        int start = 0;
        auto end = line.find(' ', start+1);
        while (start < line.length())
        {
            //  Number begins at start,  and ends at either the next space or EOL
            end = line.find(' ', start + 1);
            if (end == std::string::npos) 
                end = line.length();

            auto number = std::stoi(line.substr(start, end - start));
            list.push_back(number);
            start = end + 1;
        }

        int size = list.size();
        for(auto indexToSkip = -1; indexToSkip < size; indexToSkip++)
        {
            auto lastNumber = -1;
            auto lineIsValid = true;
            auto direction = 0;   // -1 decreasing,  0 unknown,  +1 increasing
            for(auto i = 0; i < list.size(); i++)
            {
                if (i == indexToSkip) continue;

                auto number = list[i];
                if (lastNumber != -1)
                {
                    auto diff = abs(lastNumber - number);
                    if (diff > 3 || diff == 0) 
                        lineIsValid = false;

                    auto newDirection = sgn(lastNumber - number);
                    if (direction != 0 && direction != newDirection) {
                        lineIsValid = false;
                    }
                    direction = newDirection;

                }

                lastNumber = number;
            }

            if (lineIsValid) 
            {
                validLines++;
                break;
            }
                
        }
        
    }

    std::cout << validLines << std::endl;
    return validLines;
}
