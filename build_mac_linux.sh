#!/bin/sh
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train && echo "Build OK - run ./last_train"
