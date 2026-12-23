#include <iostream>
#include <string>

using namespace std;

void printFIO(string surname = "Иванов", string name = "Иван", string patronymic = "Иванович") {
    cout << surname << " " << name << " " << patronymic << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "1. Все параметры заданы явно:\n";
    printFIO("Петров", "Алексей", "Сергеевич");

    cout << "\n2. Все параметры опущены (значения по умолчанию):\n";
    printFIO();

    cout << "\n3. Часть параметров задана явно, часть опущена:\n";
    printFIO("Сидоров");
    printFIO("Смирнова", "Елена");

    return 0;
}