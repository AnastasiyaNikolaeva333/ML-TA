#include <iostream>
#include <fstream>
#include <random>

int main() 
{
    /*2 3 10
      1 2 3*/
    //if (n < 2 || n > 2000 || m < 2 || m > 2000 || r < 2 || r > 1000000000) //10^9
    std::random_device rd;  
    std::mt19937 gen(rd()); 
    std::uniform_int_distribution<int> count(2, 2000);
    int n = count(gen);
    int m = count(gen);

    std::ofstream out("input.txt");
    if (!out.is_open()) {
        std::cerr << "Error creating file" << std::endl;
        return 1;
    }

    std::uniform_int_distribution<int> num(2, 1000000000);
    unsigned long long r = num(gen);
    out << n << " " << m << " " << r << std::endl;

    for (int i = 0; i < m; i++) 
    {
        int x = num(gen);
        out << x << " ";
    }

    out.close();

    return 0;
}