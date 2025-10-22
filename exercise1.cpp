#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <numeric>
#include <functional>
#include "exercise1.hpp"

void mapInPlace(std::vector<int> *input, std::function<int(int value)> func)
{
    std::transform(input->begin(), input->end(), input->begin(), func);
}

int Exercise1::part1(std::string filename)
{
    std::ifstream file("/Users/davidbetteridge/helloworld/problem1.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return 1;
    }

    std::vector<int> leftList;
    std::vector<int> rightList;
    std::string line;
    while (std::getline(file, line))
    {
        auto splitAt = line.find(" ");

        auto lhs = std::stoi(line.substr(0, splitAt));
        leftList.push_back(lhs);

        auto rhs = std::stoi(line.substr(splitAt + 3));
        rightList.push_back(rhs);
    }
    file.close();

    std::sort(leftList.begin(), leftList.end());
    std::sort(rightList.begin(), rightList.end());

    int diff = 0;
    for (auto i = 0; i < leftList.size(); i++)
    {
        auto lhs = leftList[i];
        auto rhs = rightList[i];
        diff += abs(lhs - rhs);
    }

    std::cout << diff << std::endl;
    return 0;
}

int Exercise1::part2(std::string filename)
{
    std::ifstream file("/Users/davidbetteridge/helloworld/problem1.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return 1;
    }

    std::vector<int> leftList;
    std::map<int, int> counts;
    std::string line;
    while (std::getline(file, line))
    {
        auto splitAt = line.find(" ");

        auto lhs = std::stoi(line.substr(0, splitAt));
        leftList.push_back(lhs);

        auto rhs = std::stoi(line.substr(splitAt + 3));
        counts[rhs] = counts[rhs] + 1;
    }
    file.close();

    auto total = std::accumulate(leftList.begin(), leftList.end(), 0, [&counts](int acc, int value)
                                 { return acc + (value * counts[value]); });

    std::cout << total << std::endl;
    return 0;
}

