#include <iostream>

using namespace std;

int binarySearch(const int arr[], int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int binarySearch(const double arr[], int size, double target) {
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

    int intArr[] = { 2, 5, 8, 12, 16, 23, 38, 56 };
    int intSize = sizeof(intArr) / sizeof(intArr[0]);
    int intTarget = 23;

    int resInt = binarySearch(intArr, intSize, intTarget);
    cout << "Поиск " << intTarget << " в массиве int: индекс = " << resInt << endl;

    double dblArr[] = { 1.1, 2.5, 3.8, 4.9, 7.2 };
    int dblSize = sizeof(dblArr) / sizeof(dblArr[0]);
    double dblTarget = 4.9;

    int resDbl = binarySearch(dblArr, dblSize, dblTarget);
    cout << "Поиск " << dblTarget << " в массиве double: индекс = " << resDbl << endl;

    return 0;
}