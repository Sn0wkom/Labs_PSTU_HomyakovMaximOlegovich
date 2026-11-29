#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cctype>
#include <clocale>

using namespace std;

const int MAX_LEN = 256;

struct DictEntry 
{
    const char* en;
    const char* ru;
};

const DictEntry DICTIONARY[] = 
{
    { "the", "" },
    { "a", "" },
    { "an", "" },
    { "is", "" },
    { "hello", "привет" },
    { "world", "мир" },
    { "cat", "кот" },
    { "sleeping", "спит" },
    { "on", "на" },
    { "sofa", "диване" },
    { "i", "я" },
    { "love", "люблю" },
    { "programming", "программирование" }
};

const int DICT_SIZE = sizeof(DICTIONARY) / sizeof(DictEntry);

int find(const char* word)
{
    for (int i = 0; i < DICT_SIZE; i++)
        if (_stricmp(word, DICTIONARY[i].en) == 0)
            return i;
    return -1;
}

int main() {
    setlocale(LC_ALL, "RU");

    char s[MAX_LEN];
    char result[MAX_LEN * 2] = "";

    cout << "Введите предложение на английском (слова через _ в конце точка):" << endl;

    gets_s(s, MAX_LEN);

    int len = strlen(s);
    bool Dot = false;
    if (len > 0 && s[len - 1] == '.') 
    {
        s[len - 1] = '\0';
        Dot = true;
    }

    const char* delimiters = "_ ";
    char* token = strtok(s, delimiters);
    bool isFirstWord = true;

    while (token != nullptr)
    {
        int index = find(token);

        if (index != -1)
        {
            if (strlen(DICTIONARY[index].ru) > 0)
            {
                if (!isFirstWord) strcat(result, " ");
                strcat(result, DICTIONARY[index].ru);
                isFirstWord = false;
            }
        }
        else
        {
            if (!isFirstWord) strcat(result, " ");
            strcat(result, token);
            isFirstWord = false;
        }

        token = strtok(nullptr, delimiters);
    }

    if (Dot)
        strcat(result, ".");

    cout << "\nРезультат перевода:" << endl;
    cout << result << endl;

    return 0;
}