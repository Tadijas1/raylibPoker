#include "table.hpp"
#include <iostream>

int main()
{

    Table table = Table();
    
    table.distrubuteCards();

    
    while (!table.isEnd)
    {
        table.runRound();
    }
    table.runHowWins();

    return 0;
}