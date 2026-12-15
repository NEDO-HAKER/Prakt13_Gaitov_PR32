#include <iostream>
#include <cmath>
#include <cstdlib>

using namespace std;

bool Check(int n) {
    if (n < 2) return false;
    for (int i = 2; i <= (int)sqrt((double)n); ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

int main(int argc, char* argv[]) 
{
    setlocale(LC_ALL, "Russian");

    if (argc != 3) {
        cout << "Передано некорректное количество аргументов" << endl;
        return 1;
    }

    int start = atoi(argv[1]);
    int end = atoi(argv[2]);
    int count = 0;

    for (int i = start; i <= end; ++i) if (Check(i)) count++;

    return 0;
}