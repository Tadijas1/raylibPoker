#include "table.hpp"
#include <iostream>

int main()
{

    Table table = Table();
    
    
    for (int i = 0; i < 5; i++)
    {
        table.distrubuteCards();
        while (!table.isEnd)
        {
            table.runRound();
        }
        table.runHowWins();
    }
    return 0;
}