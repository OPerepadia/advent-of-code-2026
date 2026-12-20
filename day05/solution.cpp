#include <iostream>
#include <string>
#include <set>
#include <vector>
#include <algorithm>
#include <sstream>

enum class ButtonType {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE
};

struct Button {
    ButtonType type;
    int a = 0;
    int b = 0;
};

void applyButtonPress(int& value, const Button& button);

int main()
{
    std::vector <Button> buttons = {
        {ButtonType::APPEND, 9},
        {ButtonType::REPLACE, 0, 2},
        {ButtonType::REPLACE, 1, 9},
        {ButtonType::MULTIPLY, 7},
        {ButtonType::BACKSPACE},
        {ButtonType::DIVIDE, 2},
        {ButtonType::MULTIPLY, 8},
        {ButtonType::APPEND, 4},
        {ButtonType::OCTAL}
    };

    std::set <int> numbers;

    for (const Button& b1 : buttons) {
        int v1 = 0;
        applyButtonPress(v1, b1);
        numbers.insert(v1);
        for (const Button& b2 : buttons) {
            int v2 = v1;
            applyButtonPress(v2, b2);
            numbers.insert(v2);
            for (const Button& b3 : buttons) {
                int v3 = v2;
                applyButtonPress(v3, b3);
                numbers.insert(v3);
            }
        }
    }

    int sum = 0;
    for (const auto n : numbers ) {
        sum += n;
        // std:: cout << n << " ";
    }   
    std:: cout << "sum = " << sum << "\n";

    // Part 2

    std::vector<int> pile {0};
    std::vector<bool> seen (10000, false);
    int sum2 = 0;

    while (!pile.empty()) {
        int shown = pile.back();
        pile.pop_back();

        if (seen[shown]) continue;
        seen[shown] = true;
        sum2 += shown;

        for (const Button& btn : buttons) {
            int candidate = shown;
            applyButtonPress(candidate, btn);

            if(candidate > 9999) continue;
            if(seen[candidate]) continue;
            pile.push_back(candidate);
        }
    }

    std::cout << "sum2 = " << sum2 << "\n";
}

void applyButtonPress(int& value, const Button& button) {

    switch (button.type){
        case ButtonType::APPEND:
            value = value * 10 + button.a;
            break;
        case ButtonType::MULTIPLY:
            value *= button.a;
            break;
        case ButtonType::DIVIDE:
            value /= button.a;
            break;
        case ButtonType::REPLACE:
        {
            std::string temp = std::to_string(value);
            std::replace(temp.begin(), temp.end(), button.a + '0', button.b + '0');
            value = std::stoi(temp);
            break;
        }
        case ButtonType::OCTAL:
        {
            std::ostringstream oss;
            oss << std::oct << value;
            value = std::stoi(oss.str());
            break;
        }
        case ButtonType::BACKSPACE:
            value = value / 10;
            break;
    }
}
