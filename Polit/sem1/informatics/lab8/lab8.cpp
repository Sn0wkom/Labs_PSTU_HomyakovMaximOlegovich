#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>

using namespace std;

struct Stadium {
    char name[60];
    int buildYear;
    int courtsCount;
    char sports[100];
};

Stadium inputStadium() {
    Stadium s;
    cout << "  Название стадиона: ";
    cin.getline(s.name, 60);

    cout << "  Год постройки: ";
    cin >> s.buildYear;

    cout << "  Количество площадок: ";
    cin >> s.courtsCount;
    cin.ignore(1000, '\n');

    cout << "  Виды спорта: ";
    cin.getline(s.sports, 100);

    return s;
}

void createFile(const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Ошибка при открытии файла для записи");
        exit(1);
    }

    int n;
    do {
        cout << "Введите количество стадионов для записи (не менее 5): ";
        cin >> n;
        if (n < 5) {
            cout << "По методическим указаниям необходимо ввести минимум 5 записей!\n";
        }
    } while (n < 5);
    cin.ignore(1000, '\n');

    for (int i = 0; i < n; i++) {
        cout << "\nСтадион #" << i + 1 << ":\n";
        Stadium s = inputStadium();

        if (fwrite(&s, sizeof(Stadium), 1, fp) != 1 || ferror(fp)) {
            perror("Ошибка при записи данных в файл");
            fclose(fp);
            exit(2);
        }
    }

    fclose(fp);
    cout << "\nФайл успешно сформирован!\n";
}

void printFile(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Ошибка при открытии файла для чтения");
        exit(3);
    }

    Stadium s;
    int index = 1;
    cout << "\n================ СПИСОК СТАДИОНОВ ================\n";
    while (fread(&s, sizeof(Stadium), 1, fp) == 1) {
        cout << index++ << ". Название: " << s.name
            << " | Год: " << s.buildYear
            << " | Площадок: " << s.courtsCount
            << " | Виды спорта: " << s.sports << "\n";
    }

    if (ferror(fp)) {
        perror("Ошибка при чтении файла");
        fclose(fp);
        exit(4);
    }

    if (index == 1) {
        cout << "Файл пуст.\n";
    }
    cout << "==================================================\n";

    fclose(fp);
}

bool isOlderThan(const Stadium& s, int minYear) {
    return s.buildYear < minYear;
}

void deleteStadiumsBeforeYear(const char* filename, int minYear) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Ошибка открытия исходного файла при удалении");
        exit(5);
    }

    const char* tempFilename = "temp.dat";
    FILE* tempFp = fopen(tempFilename, "wb");
    if (tempFp == NULL) {
        perror("Ошибка создания вспомогательного файла");
        fclose(fp);
        exit(6);
    }

    Stadium s;
    int deletedCount = 0;

    while (fread(&s, sizeof(Stadium), 1, fp) == 1) {
        if (!isOlderThan(s, minYear)) {
            if (fwrite(&s, sizeof(Stadium), 1, tempFp) != 1 || ferror(tempFp)) {
                perror("Ошибка записи во вспомогательный файл");
                fclose(fp);
                fclose(tempFp);
                exit(7);
            }
        }
        else {
            deletedCount++;
        }
    }

    if (ferror(fp)) {
        perror("Ошибка чтения исходного файла при удалении");
        fclose(fp);
        fclose(tempFp);
        exit(8);
    }

    fclose(fp);
    fclose(tempFp);

    if (remove(filename) != 0 || rename(tempFilename, filename) != 0) {
        perror("Ошибка при обновлении основного файла после удаления");
        exit(9);
    }

    cout << "\nУдалено записей: " << deletedCount << "\n";
}

void insertTwoBeforeIndex(const char* filename, int targetIndex) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Ошибка открытия исходного файла при добавлении");
        exit(10);
    }

    const char* tempFilename = "temp.dat";
    FILE* tempFp = fopen(tempFilename, "wb");
    if (tempFp == NULL) {
        perror("Ошибка создания вспомогательного файла");
        fclose(fp);
        exit(11);
    }

    Stadium s;
    int currentIndex = 1;
    bool inserted = false;

    while (fread(&s, sizeof(Stadium), 1, fp) == 1) {
        if (currentIndex == targetIndex) {
            cout << "\nВведите данные для 2 новых стадионов (вставка перед #" << targetIndex << "):\n";
            for (int k = 1; k <= 2; k++) {
                cout << "Новый стадион " << k << ":\n";
                Stadium newS = inputStadium();
                if (fwrite(&newS, sizeof(Stadium), 1, tempFp) != 1 || ferror(tempFp)) {
                    perror("Ошибка записи нового элемента во вспомогательный файл");
                    fclose(fp);
                    fclose(tempFp);
                    exit(12);
                }
            }
            inserted = true;
        }

        if (fwrite(&s, sizeof(Stadium), 1, tempFp) != 1 || ferror(tempFp)) {
            perror("Ошибка копирования записи во вспомогательный файл");
            fclose(fp);
            fclose(tempFp);
            exit(13);
        }
        currentIndex++;
    }

    if (ferror(fp)) {
        perror("Ошибка чтения файла при добавлении");
        fclose(fp);
        fclose(tempFp);
        exit(14);
    }

    fclose(fp);
    fclose(tempFp);

    if (!inserted) {
        cout << "\nЭлемент с номером " << targetIndex << " не найден. Вставка не выполнена.\n";
        remove(tempFilename);
        return;
    }

    if (remove(filename) != 0 || rename(tempFilename, filename) != 0) {
        perror("Ошибка при обновлении основного файла после вставки");
        exit(15);
    }

    cout << "\n2 элемента успешно добавлены перед записью #" << targetIndex << "!\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* filename = "stadiums.dat";

    createFile(filename);
    printFile(filename);

    int yearLimit;
    cout << "\nВведите год постройки (стадионы старше этого года будут удалены): ";
    cin >> yearLimit;
    deleteStadiumsBeforeYear(filename, yearLimit);
    printFile(filename);

    int position;
    cout << "\nВведите номер элемента, перед которым нужно добавить 2 новых стадиона: ";
    cin >> position;
    cin.ignore(1000, '\n');
    insertTwoBeforeIndex(filename, position);
    printFile(filename);

    return 0;
}
