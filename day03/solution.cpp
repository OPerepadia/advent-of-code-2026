#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main()
{
    std::string line;
    std::vector<std::string> grid;
    while(std::getline(std::cin, line)) {
        grid.push_back(line);
    }

    int rows = grid.size();
    int cols = grid[0].size();   
    int squares = 0;
    
    for (int i=0; i<rows-1; i++) {
        for (int j=0; j<cols-1; j++) {
            if(grid[i][j] != '#') continue;
            for (int k=1; k<rows-std::max(i,j); k++) {
                if(grid[i][j+k] == '#' && grid[i+k][j] == '#' && grid[i+k][j+k] == '#') {
                    squares++;
                }
            }
        }
    }
    
    std::cout << squares << "\n";
}
