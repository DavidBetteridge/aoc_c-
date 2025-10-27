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
    auto line = readFile("problem1b.txt");

    std::array<int, 4> costs = {0, 1, 3, 5};

    auto potions = 0;

    for(auto i = 0; i < line.length(); i+=2)
    {
        auto lhs = line[i];
        auto rhs = line[i+1];

        auto creatures = 0;
        auto round = 0;
        if (lhs != 'x')
        {
            round += costs[(int)lhs-(int)'A'];
            creatures++;
        }

        if (rhs != 'x')
        {
            round += costs[(int)rhs-(int)'A'];
            creatures++;
        }

        if (creatures == 2)
            round+=1*2;

        potions += round;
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
        auto lhs = line[i];
        auto middle = line[i+1];
        auto rhs =line[i+2];

        auto creatures = 0;
        auto round = 0;
        if (lhs != 'x')
        {
            round += costs[(int)lhs-(int)'A'];
            creatures++;
        }

        if (middle != 'x')
        {
            round += costs[(int)middle-(int)'A'];
            creatures++;
        }

        if (rhs != 'x')
        {
            round += costs[(int)rhs-(int)'A'];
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
    part2();
}