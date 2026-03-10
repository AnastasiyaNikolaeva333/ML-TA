//10.4.Таблица(8)
//Рассмотрим прямоугольную таблицу размером n × m.Занумеруем строки таблицы числами от 1 до n, 
//а столбцы – числами от 1 до m.Будем такую таблицу последовательно заполнять числами следующим образом.
//Обозначим через aij  число, стоящее на пересечении i - ой строки и j - ого столбца.
//Первая строка таблицы заполняется заданными числами – a11, a12, …, a1m.Затем заполняются строки с номерами от 2 до n.
//Число aij вычисляется как сумма всех чисел таблицы, находящихся в «треугольнике» над элементом aij.
//Все вычисления при этом выполняются по модулю r.

//Требуется написать программу, которая по заданной первой строке таблицы(a11, a12, …, a1m), 
//вычисляет последнюю строку, как описано выше.
//Ввод из файла INPUT.TXT.В первой строке содержатся 
//числа n, m и r(2 ≤ n, m ≤ 2000, 2 ≤ r ≤ 10^9) – число строк и столбцов таблицы соответственно, 
//а также число, по модулю которого надо посчитать ответ.Следующая строка содержит 
//m целых чисел – первую строку таблицы : a11, a12, …, a1m.Все a1i неотрицательны и не превосходят 10^9.
//Вывод в файл OUTPUT.TXT.В единственной строке необходимо 
//вывести m чисел – последнюю строку таблицы : a_n1, a_n2, …, a_nm.
//
//Пример
//
//Ввод
//2 3 10
//1 2 3
//
//Вывод
//3 6 5

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <chrono>
#include <numeric>

const std::string INPUT_FILE = "input.txt";
const std::string OUTPUT_FILE = "output.txt";

struct Number
{
    unsigned long long value = 0;
    unsigned long long leftSum = 0;
    unsigned long long rightSum = 0;
};
using Massiv = std::vector<std::vector<Number>>;

void Error(const std::string& e)
{
    std::cout << std::endl;
    std::cout << "Ошибка: " << e << std::endl;
    exit(0);
}

std::ifstream CheckInputFile(const std::string& inFile)
{
    std::ifstream input(inFile);
    if (!input.is_open())
    {
        Error("Отсутствует входной файл");
    }
    return input;
}

std::ofstream CheckOutputFile(const std::string& outFile)
{
    std::ofstream output(outFile);
    if (!output.is_open())
    {
        Error("Отсутствует выходной файл");
    }
    return output;
}

Massiv ReadInput(const std::string& inputFile, size_t& n, size_t& m, unsigned long long& r)
{
    std::ifstream input = CheckInputFile(inputFile);
    std::string line;
    std::getline(input, line);
    std::stringstream input1(line);
    if (input1 >> n >> m >> r)
    {
        if (n < 2 || n > 2000 || m < 2 || m > 2000 || r < 2 || r > 1000000000) //10^9
        {
            Error("числа должны быть 2 ≤ n, m ≤ 2000, 2 ≤ r ≤ 10^9");
        }
    }
    else
    {
        Error("Недостаточно параметров в 1 строке файла");
    }

    Massiv table(n, std::vector<Number>(m));
    std::getline(input, line);
    std::stringstream input2(line);
    for (size_t i = 0; i < m; i++)
    {
        if (!(input2 >> table[0][i].value))
        {
            Error("Недостаточно чисел в 2 строке файла");
        }
    }

    return table;
}

void FillTable(Massiv& table, size_t n, size_t m, unsigned long long& r)
{
    if (table.empty())
    {
        Error("Таблица пуста");
    }
    size_t numRow = 0;
    size_t numСolumn = 0;
    size_t sum = 0;

    for (size_t i = 1; i < n; i++)
    {
        for (size_t j = 0; j < m; j++)
        {
            sum = 0;
            numRow = i;
            numСolumn = j;
            if (numRow > 0 && numСolumn > 0)
            {
                numRow -= 1;
                numСolumn -= 1;
                table[i][j].leftSum += (table[numRow][numСolumn].value + table[numRow][numСolumn].leftSum) % r;
            }

            numRow = i;
            numСolumn = j;

            numRow == 1
                ? sum += table[numRow - 1][numСolumn].value % r
                : sum += (table[numRow - 1][numСolumn].value * 2) % r;

            if (numRow > 0 && numСolumn >= 0 && numСolumn < m - 1)
            {
                numRow -= 1;
                numСolumn += 1;
                table[i][j].rightSum += (table[numRow][numСolumn].value + table[numRow][numСolumn].rightSum) % r;
            }
            sum += (table[i][j].rightSum + table[i][j].leftSum) % r;
            table[i][j].value = sum % r;
        }
    }
}

void PrintOutput(const std::string& outputFile, size_t& n, size_t& m, Massiv& table)
{
    std::ofstream output = CheckOutputFile(outputFile);
    for (size_t j = 0; j < m; j++)
    {
        output << table[n - 1][j].value;
        if (j < m - 1)
        {
            output << " ";
        }
    }
    output << "\n";
}

int main(int cntArgs, char* args[])
{
    setlocale(LC_ALL, "");

    size_t n = 0, m = 0;
    unsigned long long r = 0;
    std::string inputFile;
    std::string outFile;
    Massiv table;

    if (cntArgs == 3)
    {
        inputFile = args[1];
        outFile = args[2];
    }
    else
    {
        inputFile = INPUT_FILE;
        outFile = OUTPUT_FILE;
    }

    auto start = std::chrono::high_resolution_clock::now(); //начало
    table = ReadInput(inputFile, n, m, r);
    FillTable(table, n, m, r);
    PrintOutput(outFile, n, m, table);
    auto end = std::chrono::high_resolution_clock::now(); //конец

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    /*std::cout << "Time: " << duration.count() / 1000.0 << " c" << std::endl;*/

    return (duration.count() / 1000.0) >= 1;
}

