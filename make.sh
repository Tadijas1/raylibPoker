#!/bin/bash

g++ $(find -name "*.cpp") -o main -lncurses
./main
