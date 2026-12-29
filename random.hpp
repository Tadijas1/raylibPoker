#pragma once
#include <random>

class Random
{
    std::mt19937 gen;

    public:
    Random() :gen(std::random_device{}()) {}
    int random(int min, int max) {std::uniform_int_distribution<int> dist(min, max);  return(dist(gen));}
};