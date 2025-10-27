#include <iostream>
#include <fstream>
#include <numeric>

int main()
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