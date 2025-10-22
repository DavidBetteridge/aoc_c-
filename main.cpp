#include "exercise1.hpp"
#include "exercise2.hpp"
#include <string>

void RunExercise(Exerise* exercise, std::string filename)
{
    exercise->part1(filename);
    exercise->part2(filename);  
}

int main()
{
    Exercise1 exercise1;
    RunExercise(&exercise1, "problem1.txt");

    Exercise2 exercise2;
    RunExercise(&exercise2, "problem2.txt");
}

