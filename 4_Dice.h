#pragma once
#include <vector>
struct dice;
int throwDices(const std::vector<dice>& params);
void testAndPlot(const std::vector<dice>& dices);
void testAndPlot(dice dice);