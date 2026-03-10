//1.6.Домино(6)
//Имеется N костей игры домино.На каждой кости имеется 2 числа(каждое от 0 до 6).
// Требуется написать программу, которая  будет определять максимальное число, 
// составленное из цифр на костях цепочки, составленной по правилам домино из имеющихся костей.
//Ввод.Первая строка входного файла содержит целое число  N – количество костей(2 ≤ N ≤ 20).
//Следующие N строк содержат два целых числа X и Y(0 ≤ X, Y ≤ 6), разделенные пробелом.
//Вывод.В выходной файл необходимо вывести максимальное целое число, 
// цифры которого соответствуют значению костей в цепочке.
//
// Примеры
//Ввод 1         Ввод 2         Ввод 3
//3              2              5
//1 6            6 6            1 5
//0 0            3 6            3 4
//2 5                           4 1
//                              1 6
//                              1 0
//Вывод 1        Вывод 2        Вывод 3   
//61             6663           611443

//Николаева Анастасия, ПС-23
//
//Информация о среде выполнения:
//Visual Studio 2022

//Источники: https://www.geeksforgeeks.org/dsa/longest-chain-of-dominoes-game/ , 
// deepseek, https://stackoverflow.com/questions/26189818/longest-domino-chain-sequence, 


#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <map>
#include <cstring>
#include <set>

const std::string INPUT_FILE = "input.txt";
const std::string OUTPUT_FILE = "output.txt";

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

struct Domino 
{
    int x, y;
    Domino(int x, int y) : x(x), y(y) {}
};

struct MemoInfo {
    int length;    
    int nextIndex;
    int nextDigit;
    bool reversed;

    MemoInfo() : length(0), nextIndex(-1), nextDigit(-1), reversed(false) {}
    MemoInfo(int len, int idx, int digit, bool rev) :
        length(len), nextIndex(idx), nextDigit(digit), reversed(rev) {
    }
};

std::vector<Domino> dominoes;
std::vector<int> MassivNumberBonesUsed;
std::vector<std::vector<int>> dominoesByDigit;
std::map<std::pair<int, int>, MemoInfo> memo;

void CountNumberBonesUsed(int maxMask) {
    MassivNumberBonesUsed.resize(maxMask + 1, 0);
    for (int i = 1; i <= maxMask; i++) {
        MassivNumberBonesUsed[i] = MassivNumberBonesUsed[i >> 1] + (i & 1);
    }
}

void GroupByDigit(int cntDominoes) {
    dominoesByDigit.resize(7);
    for (int i = 0; i < cntDominoes; i++) {
        dominoesByDigit[dominoes[i].x].push_back(i);
        if (dominoes[i].y != dominoes[i].x) {
            dominoesByDigit[dominoes[i].y].push_back(i);
        }
    }

    for (int k = 0; k < 7; k++) {
        std::sort(dominoesByDigit[k].begin(), dominoesByDigit[k].end(),
            [](int i, int j) {
                int max_i = std::max(dominoes[i].x, dominoes[i].y);
                int max_j = std::max(dominoes[j].x, dominoes[j].y);
                if (max_i != max_j) return max_i > max_j;
                return (dominoes[i].x + dominoes[i].y) > (dominoes[j].x + dominoes[j].y);
            });
    }
}

std::vector<Domino> ReadInput(const std::string& file)
{
    std::ifstream input = CheckInputFile(file);
    std::vector<Domino> dominoes;
    std::string line;
    int cnt = 0;

    if (std::getline(input, line))
    {
        std::istringstream iss(line);
        if (!(iss >> cnt))
        {
            Error("Отсутствует количество костей");
        }
        else if (cnt < 2 || cnt > 20) {
            Error("Количество костей должно быть от 2 до 20");
        }
    }

    for (int i = 0; i < cnt; i++)
    {
        if (std::getline(input, line))
        {
            std::istringstream iss(line);
            int x, y;

            if (iss >> x >> y) {
                if (x < 0 || x > 6 || y < 0 || y > 6) {
                    Error("Числа на кости должны быть от 0 до 6 (строка " + std::to_string(i + 2) + ").");
                }

                dominoes.emplace_back(x, y);
            }
            else {
                Error("Ошибка формата в строке " + std::to_string(i + 2));
            }
        }
        else {
            Error("Ошибка: файл содержит меньше " + std::to_string(cnt) + " костей");
            break;
        }
    }

    input.close();

    if (dominoes.size() < 2)
    {
        Error("После удаления дубликатов осталось меньше 2 костей");
    }

    return dominoes;
}

MemoInfo FindTheLongestChain(int usedMask, int lastDigit, int currentLength, std::string& maxNumber, int cntDominoes, int fullMask) {
    int cntRemainingBones = cntDominoes - MassivNumberBonesUsed[usedMask];

    if (currentLength + cntRemainingBones * 2 < (int)maxNumber.length()) {
        return MemoInfo(0, -1, -1, false);
    }

    if (usedMask == fullMask) {
        return MemoInfo(0, -1, -1, false);
    }

    auto key = std::make_pair(usedMask, lastDigit);
    auto it = memo.find(key);
    if (it != memo.end()) {
        return it->second;
    }

    MemoInfo maxLocal;
    int maxLocalLength = 0;

    const auto& candidates = dominoesByDigit[lastDigit];
    for (int i : candidates) {
        if (!(usedMask & (1 << i))) 
        {
            const Domino& bone = dominoes[i];

            if (bone.x == lastDigit) {
                int newMask = usedMask | (1 << i);
                MemoInfo next = FindTheLongestChain(newMask, bone.y, currentLength + 2, maxNumber, cntDominoes, fullMask);

                int lengthCandidate = 2 + next.length;
                if (lengthCandidate > maxLocalLength) {
                    maxLocalLength = lengthCandidate;
                    maxLocal = MemoInfo(lengthCandidate, i, bone.y, false);

                    if (lengthCandidate == cntRemainingBones * 2)
                    {
                        break;
                    }
                }
            }

            if (bone.y == lastDigit && bone.x != bone.y) {
                int newMask = usedMask | (1 << i);
                MemoInfo next = FindTheLongestChain(newMask, bone.x, currentLength + 2, maxNumber, cntDominoes, fullMask);

                int lengthCandidate = 2 + next.length;
                if (lengthCandidate > maxLocalLength) {
                    maxLocalLength = lengthCandidate;
                    maxLocal = MemoInfo(lengthCandidate, i, bone.x, true);

                    if (lengthCandidate == cntRemainingBones * 2) 
                    {
                        break;
                    }
                }
            }
        }
    }

    memo[key] = maxLocal;
    return maxLocal;
}

void BuildNumber(int usedMask, int lastDigit, std::string& result) {
    auto key = std::make_pair(usedMask, lastDigit);
    auto it = memo.find(key);

    if (it == memo.end() || it->second.nextIndex == -1) {
        return;
    }

    int i = it->second.nextIndex;
    bool rev = it->second.reversed;
    const Domino& d = dominoes[i];

    if (!rev) {
        result += char('0' + d.x);
        result += char('0' + d.y);
        BuildNumber(usedMask | (1 << i), d.y, result);
    }
    else {
        result += char('0' + d.y);
        result += char('0' + d.x);
        BuildNumber(usedMask | (1 << i), d.x, result);
    }

    size_t pos = result.find_first_not_of('0');

    if (pos != std::string::npos) {
        result.erase(0, pos); 
    }
    else {
        result.erase(0, pos - 1);
    }
}

std::string FindResult() 
{
    std::string maxNumber = "0";
    memo.clear();
    int cntDominoes = dominoes.size();
    int fullMask = (1 << cntDominoes) - 1;

    CountNumberBonesUsed(fullMask);
    GroupByDigit(cntDominoes);

    for (int i = 0; i < cntDominoes; i++) 
    {
        int mask = 1 << i;
        const Domino& bone = dominoes[i];

        size_t maxPossible = 2 + (cntDominoes - 1) * 2;
        if (maxPossible < maxNumber.length())
        {
            continue;
        }

        std::string startNum;
        startNum.reserve(2);
        startNum += char('0' + bone.x);
        startNum += char('0' + bone.y);

        MemoInfo resultMaxNumber = FindTheLongestChain(mask, bone.y, 2, maxNumber, cntDominoes, fullMask);
        size_t currentLength = startNum.length() + resultMaxNumber.length;

        if (currentLength > maxNumber.length() ||
            (currentLength == maxNumber.length() && startNum > maxNumber.substr(0, startNum.length()))) 
        {

            std::string candidate;
            candidate.reserve(currentLength);
            candidate = startNum;
            BuildNumber(mask, bone.y, candidate);

            if (candidate > maxNumber || candidate.length() > maxNumber.length() ||
                (candidate.length() == maxNumber.length() && candidate > maxNumber)) {
                maxNumber = std::move(candidate);
            }
        }

        if (bone.x != bone.y) {
            startNum.clear();
            startNum += char('0' + bone.y);
            startNum += char('0' + bone.x);

            resultMaxNumber = FindTheLongestChain(mask, bone.x, 2, maxNumber, cntDominoes, fullMask);
            currentLength = startNum.length() + resultMaxNumber.length;

            if (currentLength > maxNumber.length() ||
                (currentLength == maxNumber.length() && startNum > maxNumber.substr(0, startNum.length()))) {

                std::string candidate;
                candidate.reserve(currentLength);
                candidate = startNum;
                BuildNumber(mask, bone.x, candidate);

                if (candidate.length() > maxNumber.length() ||
                    (candidate.length() == maxNumber.length() && candidate > maxNumber)) {
                    maxNumber = std::move(candidate);
                }
            }
        }
    }

    return maxNumber;
}

void PrintOutput(const std::string& file, const std::string& result)
{
    std::ofstream outFile = CheckOutputFile(file);
    outFile << result;
    outFile.close();
}

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "");

    std::string inputFile, outputFile;

    if (argc == 3)
    {
        inputFile = argv[1];
        outputFile = argv[2];
    }
    else
    {
        inputFile = INPUT_FILE;
        outputFile = OUTPUT_FILE;
    }

    dominoes = ReadInput(inputFile);

    auto start = std::chrono::high_resolution_clock::now(); //начало
    std::string result = FindResult();
    auto end = std::chrono::high_resolution_clock::now(); //конец

    PrintOutput(outputFile, result);

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Time: " << duration.count() / 1000.0 << " c" << std::endl;
    std::cout << "Number: " << result << std::endl;
    std::cout <<"Count digit in number: " << result.length() << std::endl;;

    return duration.count() / 1000.0 >= 1;
}