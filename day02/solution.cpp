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

int total_distance(const std::string& program){
    int distance = 0;
    char curr_wp = 'r';
    for(const char& wp : program){
        distance += get_travel_distance(curr_wp, wp);
        curr_wp = wp;
    }
    return distance;
}

void rearrange_program(std::string& program) {

    int counts[6] = {0};
    for(const char& wp : program){
        counts[sequence.find(wp)]++;
    }

    program = std::string(counts[0], sequence[0]);
    for(int i=5; i>0; i--) {
        program += std::string(counts[i], sequence[i]);
    }
}

int main()
{
    std::string program;

    while(std::cin) {
        char next_wp = std::cin.get();
        if (sequence.find(next_wp) != std::string::npos) {
            program += next_wp;
        }
    }

    int distance = total_distance(program);
    std::cout << "Total travel distance: " << distance << "\n";

    // Part two
    rearrange_program(program);

    distance = total_distance(program);
    std::cout << "Distance after rearrangement: " << distance << "\n";
}
