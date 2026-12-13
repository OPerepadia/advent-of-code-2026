#include <iostream>
#include <string>
#include <vector>

int min_instruction_length(const std::string& barcode) {
    int blen = barcode.size();
    int min_len = 0;

    // Try instructions with increasing length
    for (int len=1; len<=blen; len++) {
        
        bool found = true;

        // Check each position within the instruction
        for (int k=0; k<len; k++) {
            char color = '?';
            // Positions k, k+len, k+2*len, ... must be the same color
            for (int i=k; i<blen; i+=len) {
                if (barcode[i] == '?') continue;
                if (color == '?') color = barcode[i];
                if (barcode[i] != color) {
                    // If colors don't match, this length doesn't work
                    found = false;
                    break;
                }
            }
            if (!found) break;
        }
        if (found) {
            min_len = len;
            break;
        }
    }
    return min_len;
}

int main()
{
    std::string barcode;
    std::vector<std::string> barcodes;
    while(std::getline(std::cin, barcode)) {
        barcodes.push_back(barcode);
    }

    int bnum = barcodes.size();
    int sum = 0;

    for (int b=0; b<bnum; b++) {
        sum += min_instruction_length(barcodes[b]);
    }

    std::cout << sum << "\n";

    // Part 2

    std::string combined_barcode;
    for (int b=0; b<bnum; b++) {
        combined_barcode += barcodes[b];
    }

    std::cout << min_instruction_length(combined_barcode) << "\n";
    
}
