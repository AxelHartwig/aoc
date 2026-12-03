#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <numeric>

int main() {
    std::ifstream file("input.txt");
    std::unordered_map<int, int> counts;
    
    int id;
    while (file >> id) {
        counts[id]++;
    }

    std::vector<std::pair<int, int>> items(counts.begin(), counts.end());

    auto multiply_top_3 = [&items](auto comparator) {
        std::partial_sort(items.begin(), items.begin() + 3, items.end(), comparator);
        
        return std::accumulate(items.begin(), items.begin() + 3, 1LL, 
            [](long long acc, const auto& item) {
                return acc * item.first;
            });
    };

    long long part1 = multiply_top_3([](const auto& a, const auto& b) {
        return a.second > b.second; 
    });

    long long part2 = multiply_top_3([](const auto& a, const auto& b) {
        return a.second < b.second; 
    });

    std::cout << "Part 1: " << part1 << '\n';
    std::cout << "Part 2: " << part2 << '\n';

    return 0;
}