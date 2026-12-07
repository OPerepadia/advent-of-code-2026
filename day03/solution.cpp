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

    // Part 2 (count rotated squares as well)
    squares = 0;
    for (int i=0; i<rows-1; i++) {
        for (int j=0; j<cols; j++) { // first corner can be in the last column
            if(grid[i][j] != '#') continue;
            for (int bi=i+1; bi<rows; bi++) {
                for (int bj=j; bj<cols; bj++) {
                    
                    int d = bi - i;
                    int r = bj - j;

                    if ( (bi+r >= rows) || (bj-d < 0) || (j-d < 0) ) continue;

                    if(grid[bi][bj] == '#' && grid[bi+r][bj-d] == '#' && grid[i+r][j-d] == '#'){
                        squares++;
                    }
                }
            }
        }
    }
    
    std::cout << squares << "\n";
    
}
