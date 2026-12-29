#include "table.hpp"
#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <cstdio>
#include <cstdlib>

void bubbleSortPair(std::vector<std::pair<int, int>>& tab) {
    std::size_t n = tab.size();
    bool zamiana = true;

    while (zamiana && n > 1) {
        zamiana = false;
        for (std::size_t i = 0; i < n - 1; ++i) {
            if (tab[i].second > tab[i + 1].second) {
                std::swap(tab[i], tab[i + 1]);
                zamiana = true;
            }
        }
        --n; // największy element jest już na końcu
    }
}

char getKey() {
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    char c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}



Table::Table()
{
    moneyBet = 0;
    players.push_back(Player{this, "Mateusz", 400});
    players.push_back(Player{this, "BOT1", 400});
    players.push_back(Player{this, "BOT2", 400});
    players.push_back(Player{this, "BOT3", 400});

    isEnd = false;
    isBet = false;
    round = 1;
    moneyInTable = 0;
}

std::pair<int, int> Table::giveRandomCard()
{
    bool flag = true;
    std::pair<int, int> Rcard;
    int i = 0;
    do {
        // randomyzing
        int number = rand.random(2, 14);    // int number = GetRandomValue(2, 14);
        int color = rand.random(1, 4);    // int color = GetRandomValue(1, 4);
        
        Rcard = {number, color};
        
        // this card is in deck?
        bool isUnic = true;
        for (auto& element : outOfDeck)
        {
            if(Rcard.first == element.first && Rcard.second == element.second) isUnic = false;
        }
        if(isUnic) flag = true;
        else flag = false;
    } while(!flag);
    outOfDeck.push_back(Rcard);
    
    return Rcard;
}

void Table::distrubuteCards()
{
    for(auto& element : players)
    {
        element.cards.push_back(giveRandomCard());
        element.cards.push_back(giveRandomCard());
        
    }
    for (int i = 0; i < 5; i++) tableCards.push_back(giveRandomCard());
    for(auto& element : players) element.calculateSet();
}

void Table::showTableCards(int howMany)
{
    std::cout<<std::endl;
    std::cout<<"Table money: "<<moneyInTable<<"$"<<std::endl;
    for (int i = 0; i < tableCards.size(); i++)
    {
        std::string text = "";

        switch (tableCards[i].first)
        {
        case 11:
            text += "walet"; break;
        case 12:
            text += "dama"; break;
        case 13:
            text += "krol"; break;
        case 14:
            text += "as"; break;
        default:
            text += std::to_string(tableCards[i].first); break;
        } text += " ";
        switch (tableCards[i].second)
        {
        case 1:
            text += "♠️";
        break;
        case 2:
            text += "♥️";
        break;
        case 3:
            text += "♦️";
        break;
        case 4:
            text += "♣️";
        break;
        default:
            text += "ERROR";
        break;
        }

        if(i <= howMany-1) std::cout<<"Table: "<<text<<std::endl;
        else std::cout<<"Table: ?"<<std::endl;
    }
    std::cout<<std::endl;
}

void Table::runRound()
{
    char question;

    //clearing terminal
    system("clear");
    
    // show cards
    players[0].showCards();
    showTableCards(round+2);

    if(!players[0].passed) {
        // printing the player options
        if(isBet) std::cout<<"1. PAS"<<std::endl;
        else std::cout<<"1. SKIP"<<std::endl;
        std::cout<<"2. RISE"<<std::endl;
        if(isBet) std::cout<<"3. STAY"<<std::endl;

        // question
        question = getKey();
        
        
        // cout'ing answer
        if(question == '1' && isBet) {
            players[0].passed = true;
            std::cout<<std::endl;
        } else if(question == '1' && !isBet) {
            std::cout<<std::endl;
        }
        if(question == '2') {
            int money;
            if(players[0].money != 0) {
                while(true)
                {
                    std::cout<<"Your budget: "<<players[0].money<<"$"<<std::endl;
                    std::cout<<"How many: ";
                    std::cin>>money;
                    
                    // just for next getKey() working
                    char x = getKey();
                    
                    // dose player have that much money
                    if(money <= players[0].money && money > 0) {
                        players[0].money -= money;
                        moneyBet = money;
                        moneyInTable += money;
                        isBet = true;
                        break;
                    } else {
                        std::cout<<"Not enought money"<<std::endl;
                    }
                }
            } else {
                std::cout<<"You have 0$"<<std::endl;
            }
        }
    }

    // bot play simulation
    for(int i = 1; i < players.size(); i++) {
        int botsPassed = 0;
        if(!players[i].passed) {
            int bet = players[i].botCalculations();
            moneyBet += bet;
            moneyInTable += bet;
            std::cout<<"On a table: "<<moneyBet<<std::endl;
        } else {
            botsPassed++;
        }

        // if(players[0].passed && botsPassed == 3) {

        // }
        
        // press any key to next round
        std::cout<<"press any key to go to next round"<<std::endl;
        question = getKey();
        std::cout<<std::endl;
    }
    
    // press any key to next round
    std::cout<<"press any key to go to next round"<<std::endl;
    question = getKey();
    std::cout<<std::endl;
    
    // shoudl end the game?
    if(round == 2) isEnd = true;
    
    // another round valable
    round++;
}

void Table::runHowWins()
{
    //show all players cards
    for(auto& element : players) {element.showCards(); element.showSet();}
    showTableCards(5);
    
    // creating sorted tabele of players sets
    std::vector<std::pair<int, int>> sets;
    for(int i = 0; i < players.size(); i++) sets.push_back({i, players[i].playerSet});
    bubbleSortPair(sets);
    
    // showing who wins this round in poker
    players[sets[sets.size()-1].first].showWin(moneyInTable);
    
    // press any key to next round
    std::cout<<"press any key to go to next round"<<std::endl;
    char x = getKey();
    std::cout<<std::endl;
    
    setValues();
}

void Table::setValues()
{
    // reseting values to next round
    for(auto& element : players) element.setValues();
    moneyBet = 0;
    moneyInTable = 0;
    round = 1;
    isEnd = false;
    outOfDeck.clear();
    tableCards.clear();
    isBet = false;
}