#include <iostream>
#include <string>

// Common sequence for all robots
std::string sequence = "roygbv";

int get_travel_distance(const char& curr, const char& next){

    int curr_index = sequence.find(curr);
    int next_index = sequence.find(next);

    if(next_index > curr_index){
        return next_index - curr_index;
    }
    else {
        return sequence.size() - curr_index + next_index;
    }
}

int main()
{
    int distance = 0;
    char curr_wp = 'r';
    char next_wp;

    while(std::cin) {
        next_wp = std::cin.get();
        
        if (next_wp == EOF) break;
        
        distance += get_travel_distance(curr_wp, next_wp);
        curr_wp = next_wp;
    }

    std::cout << distance << "\n";
}
