#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

void newword(string*& words, int& n, int p)
{
    string* nwords = new string[n-1];

    for (int i = 0; i < p; i++)
        nwords[i] = words[i];

    for (int i = p + 1; i < n; i++)
        nwords[i - 1] = words[i];

    delete[] words;
    words = nwords;
    n--;
}

void delw(string*& words, int& n, int k)
{
    string* nwords = new string[n - k + 1];

    for (int i = 0; i < n - k; i++)
        nwords[i] = words[i];

    delete[] words;
    words = nwords;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "RU");
    int n,k;

    cout << "Введите количество массива: ";
    cin >> n;
    cout << "Введите слова: ";

    string* words = new string[n];
    for (int i = 0; i < n; i++)
        cin >> words[i];

    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (words[i] == words[j])
            {
                newword(words, n, j);
                j--;
            }

    for (int i = 0; i < n; i++)
        cout << words[i] << " ";
    cout << endl;

    cout << "Сколько хотите удалить последних строк: ";
    cin >> k;
    if (k < n)
        delw(words, n, k);
    else return 1;

    for (int i = 0; i < n; i++)
        cout <<  words[i] << " ";

    delete[] words;
    return 0;
}