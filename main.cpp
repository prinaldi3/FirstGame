#include <iostream>
#include "Window.h"

int main() {
    Choice choice = RunChoiceWindow();

    switch (choice) {
    case Choice::Circle:
        std::cout << "Circle selected\n";
        break;
    case Choice::Triangle:
        std::cout << "Triangle selected\n";
        break;
    case Choice::Square:
        std::cout << "Square selected\n";
        break;
    default:
        std::cout << "No selection made\n";
        break;
    }

    return 0;
}
