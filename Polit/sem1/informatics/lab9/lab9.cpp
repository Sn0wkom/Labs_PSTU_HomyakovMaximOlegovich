#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

int countConsonants(const string& word) 
{
    const string consonants =
        "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ"
        "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ";

    int count = 0;
    for (char ch : word)
        if (consonants.find(ch) != string::npos) 
            count++;
    return count;
}

int main() 
{
    setlocale(LC_ALL, "Russian");

    const string file1 = "F1.txt";
    const string file2 = "F2.txt";

    ofstream outF1(file1);
    if (!outF1.is_open()) {
        cerr << "Ошибка создания файла F1!" << endl;
        return 1;
    }

    vector<string> initialLines = 
    {
        "Программирование",
        "Язык C++ очень мощный",
        "Алгоритм",
        "Работа с текстовыми файлами",
        "Компилятор",
        "Переменная и константа",
        "Массив",
        "Строка из нескольких слов",
        "Функция",
        "Завершение работы программы"
    };

    for (const string& line : initialLines) 
    {
        outF1 << line << "\n";
    }
    outF1.close();
    cout << "Файл F1 успешно создан и заполнен (10 строк).\n\n";

    ifstream inF1(file1);
    ofstream outF2(file2);

    if (!inF1.is_open() || !outF2.is_open()) {
        cerr << "Ошибка открытия файлов для чтения/записи!" << endl;
        return 1;
    }

    string line;
    int globalWordIndex = 0;
    int maxConsonants = -1;
    int bestWordNumber = 0;
    string bestWordText = "";

    cout << "Содержимое файла F2 (строки из одного слова):\n";
    cout << "---------------------------------------------\n";

    while (getline(inF1, line)) {
        stringstream ss(line);
        string word;
        vector<string> wordsInLine;

        while (ss >> word) {
            wordsInLine.push_back(word);
            globalWordIndex++;

            int currentConsonants = countConsonants(word);
            if (currentConsonants > maxConsonants) {
                maxConsonants = currentConsonants;
                bestWordNumber = globalWordIndex;
                bestWordText = word;
            }
        }

        if (wordsInLine.size() == 1) {
            outF2 << line << "\n";
            cout << line << "\n";
        }
    }

    inF1.close();
    outF2.close();

    cout << "---------------------------------------------\n";
    if (bestWordNumber > 0) {
        cout << "\nРезультат поиска по файлу F1:\n";
        cout << "Номер слова с наибольшим количеством согласных: " << bestWordNumber << "\n";
        cout << "Это слово: \"" << bestWordText << "\" (согласных букв: " << maxConsonants << ")\n";
    }
    else {
        cout << "\nВ файле не найдено ни одного слова.\n";
    }

    return 0;
}
