#include <iostream>
#include <windows.h>
#include <format>
#include <string>
#include "4_Dice.h"

struct dice {
    int amount;
    int faces;
    int modifier;
};

int throwDices(const std::vector<dice>& params) {
    int result = 0;
    for (size_t i = 0; i < params.size(); ++i) {
        for (size_t j = 0; j < params[i].amount; ++j) {
            result += rand() % params[i].faces + 1;
        }
        result += params[i].modifier;
    }
    return result;
}

void testAndPlot(dice dice) {
    const int rolls = 10000;
    const int bar_width = 90;

    std::vector<int> counts(dice.faces * dice.amount + dice.modifier, 0);

    for (size_t i = 0; i < rolls; ++i) {
        counts[throwDices({ dice })-1]++;
    }

    int max_count = *std::max_element(counts.begin(), counts.end());
    std::cout << std::format("Результат {} бросков {}d{}{}:\n", rolls, dice.amount, dice.faces, dice.modifier >= 0 ? "+" + std::to_string(dice.modifier): "");
    std::cout << "Число|   Раз|     % | Гистограмма\n";
    for (size_t i = 0; i < counts.size(); ++i) {
        double percent = 100.0 * counts[i] / rolls;

        int len = (max_count == 0) ? 0 : counts[i] * bar_width / max_count;
        std::string bar(len, '*');
        std::cout << std::format("{:4} | {:4} | {:4.1F}% |{}\n", i + 1, counts[i], percent, bar);

    }
    std::cout << "-------------------------------------------------\n";

}
void testAndPlot(const std::vector<dice>& dices) {
    const int rolls = 10000;
    const int bar_width = 90;

    int max_sum = 0;
    for (auto& d : dices) {
        max_sum += d.amount * d.faces + d.modifier;
    }

    std::vector<int> counts(max_sum, 0);

    for (size_t i = 0; i < rolls; ++i) {
        counts[throwDices(dices) - 1]++;
    }

    int max_count = *std::max_element(counts.begin(), counts.end());

    std::cout << std::format("Результат {} бросков: ", rolls);
    for (auto& d : dices) {
        std::cout << std::format("{}d{}{} ", d.amount, d.faces, d.modifier > 0 ? "+" + std::to_string(d.modifier) : "");
    }
    std::cout << "\n";

    std::cout << "Число|   Раз|     % | Гистограмма\n";

    for (size_t i = 0; i < counts.size(); ++i) {
        double percent = 100.0 * counts[i] / rolls;

        int len = (max_count == 0) ? 0 : counts[i] * bar_width / max_count;
        std::string bar(len, '*');
        std::cout << std::format("{:4} | {:4} | {:4.1F}% |{}\n", i + 1, counts[i], percent, bar);

    }

    std::cout << "-------------------------------------------------\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleOutputCP(866);
    srand(time(NULL));
    std::cout << "Бросок 2d6+2,3d10\n";
    std::cout << throwDices({ dice{2,6,2}, dice{3,10,0} }) << "\n";
    testAndPlot(dice{ 1, 6, 0 });
    testAndPlot(dice{ 2, 6, 0 });
    testAndPlot(dice{ 3, 6, 0 });
    testAndPlot(dice{ 1, 10, 0 });
    testAndPlot(dice{ 2, 10, 0 });
    testAndPlot(dice{ 3, 10, 0 });
    testAndPlot({ dice{2,6,2}, dice{3,10,0} });
    testAndPlot({ dice{3,8,0}, dice{1,20,0} });
}
