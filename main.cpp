#include "exercise1.hpp"
#include "exercise2.hpp"

void RunExercise(Exerise* exercise)
{
    exercise->part1("/Users/davidbetteridge/helloworld/problem1.txt");
    exercise->part2("/Users/davidbetteridge/helloworld/problem1.txt");  
}

int main()
{
    Exercise1 exercise1;
    RunExercise(&exercise1);

    Exercise2 exercise2;
    RunExercise(&exercise2);
}

