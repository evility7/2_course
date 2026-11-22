#pragma once
#include <iostream>
#include <vector>
#include <iomanip>

const int INF = INT_MAX;

void floydWarshall(std::vector<std::vector<int>>& D, std::vector<std::vector<int>>& S);
void ShowMatrix(std::vector<std::vector<int>>& D, std::vector<std::vector<int>>& S);