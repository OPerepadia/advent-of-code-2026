#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

int main()
{
    // Read the values from stdin
    std::string line;
    std::vector<int> IDs;
    while(std::getline(std::cin, line)) {
        IDs.push_back(std::stoi(line));
    }

    // Find frequencies
    std::unordered_map<int, int> freqs;
    for(const int& id : IDs) {
        freqs[id]++;
    }

    // Sort the IDs by decreasing frequency
    std::vector<std::pair<int, int>> sorted (freqs.begin(), freqs.end());
    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b){
            return a.second > b.second;
        });
    
    std::cout << "Most common IDs: \n";
    for(int i=0; i<3; i++) {
        std::cout << sorted[i].first << "\n";
    }
    int answer = sorted[0].first * sorted[1].first * sorted[2].first;
    std::cout << "Answer 1: " << answer << "\n";

    // Part 2
    std::cout << "\nLeast common IDs: \n";
    for(int i=1; i<=3; i++) {
        std::cout << sorted[sorted.size()-i].first << "\n";
    }
    int answer2 = sorted[sorted.size()-1].first * sorted[sorted.size()-2].first * sorted[sorted.size()-3].first;
    std::cout << "Answer 2: " << answer2 << "\n";
}
