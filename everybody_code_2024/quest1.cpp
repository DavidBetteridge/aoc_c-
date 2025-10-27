#include <iostream>
#include <fstream>
#include <numeric>

std::string readFile(std::string filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return "";
    }

    std::string line;
    std::getline(file, line);
    file.close();

    return line;
}

int part1()
{
    std::ifstream file("problem1.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return 1;
    }

    std::string line;
    std::getline(file, line);
    file.close();

    std::array<int, 3> costs = {0, 1, 3};

    auto potions = std::accumulate(line.begin(), line.end(), 0, [&costs](int acc, int value)
                                 { return acc + costs[(int)value - (int)'A']; });

    std::cout << potions << std::endl;

    return 0;
}

int part2()
{
    std::ifstream file("problem1b.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return 1;
    }

    std::string line;
    std::getline(file, line);
    file.close();

    std::array<int, 4> costs = {0, 1, 3, 5};


    auto potions = 0;

    for(auto i = 0; i < line.length(); i+=2)
    {
        auto lhs = (int)line[i]-(int)'A';
        auto rhs = (int)line[i+1]-(int)'A';

        if (lhs != 55)
        {
            potions += costs[lhs];
        }

        if (rhs != 55)
        {
            potions += costs[rhs];

            if (lhs != 55)
                potions+=2;
        }
    }


    std::cout << potions << std::endl;

    return 0;
}


int part3()
{
    auto line = readFile("problem1c.txt");

    std::array<int, 4> costs = {0, 1, 3, 5};

    auto potions = 0;

    for(auto i = 0; i < line.length(); i+=3)
    {
        auto lhs = (int)line[i]-(int)'A';
        auto middle = (int)line[i+1]-(int)'A';
        auto rhs = (int)line[i+2]-(int)'A';

        auto creatures = 0;
        auto round = 0;
        if (lhs != 55)
        {
            round += costs[lhs];
            creatures++;
        }

        if (middle != 55)
        {
            round += costs[middle];
            creatures++;
        }

        if (rhs != 55)
        {
            round += costs[rhs];
            creatures++;
        }

        if (creatures == 2)
            round+=1*2;

        if (creatures == 3)
            round+=2*3;

        potions += round;
    }


    std::cout << potions << std::endl;

    return 0;
}

int main()
{
    part3();
}