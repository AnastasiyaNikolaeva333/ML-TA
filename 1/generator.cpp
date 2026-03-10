#include <iostream>
#include <fstream>
#include <random>

int main() 
{
    std::random_device rd;  
    std::mt19937 gen(rd()); 
    std::uniform_int_distribution<int> boneCountDist(2, 20);
    int n = boneCountDist(gen);

    std::ofstream out("input.txt");
    if (!out.is_open()) {
        std::cerr << "Error creating file" << std::endl;
        return 1;
    }

    out << n << std::endl;

    std::uniform_int_distribution<int> digitDist(0, 6);

    for (int i = 0; i < n; i++) {
        int x = digitDist(gen);
        int y = digitDist(gen);
        out << x << " " << y << std::endl;
    }

    out.close();

    return 0;
}