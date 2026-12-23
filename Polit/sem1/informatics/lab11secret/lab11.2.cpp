#include <iostream>
#include <cstdarg>

using namespace std;

int countEven(int count, ...) {
    va_list args;
    va_start(args, count);

    int evenCount = 0;
    for (int i = 0; i < count; i++) {
        int val = va_arg(args, int);
        if (val % 2 == 0) {
            evenCount++;
        }
    }

    va_end(args);
    return evenCount;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Вызов с 3 параметрами (1, 2, 4): четных = "
        << countEven(3, 1, 2, 4) << endl;

    cout << "Вызов с 5 параметрами (10, 15, 22, 33, 40): четных = "
        << countEven(5, 10, 15, 22, 33, 40) << endl;

    cout << "Вызов с 7 параметрами (1, 3, 5, 7, 9, 11, 13): четных = "
        << countEven(7, 1, 3, 5, 7, 9, 11, 13) << endl;

    return 0;
}