#include <iostream>

using namespace std;

template <typename T>
int binarySearch(const T arr[], int size, T target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int intArr[] = { 10, 20, 30, 40, 50 };
    cout << "Поиск 30 (int): индекс = " << binarySearch(intArr, 5, 30) << endl;

    double dblArr[] = { 0.5, 1.5, 2.5, 3.5 };
    cout << "Поиск 2.5 (double): индекс = " << binarySearch(dblArr, 4, 2.5) << endl;

    char charArr[] = { 'a', 'c', 'e', 'g', 'z' };
    cout << "Поиск 'g' (char): индекс = " << binarySearch(charArr, 5, 'g') << endl;

    return 0;
}