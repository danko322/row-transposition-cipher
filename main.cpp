#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <windows.h>
#include <locale>
#include "cipher.hpp"

using namespace std;

// Настройка консоли для русского языка
void setRussianLocale() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");
}

// Функция для ввода ключа с клавиатуры
vector<int> inputKey() {
    vector<int> key;
    string input;
    
    wcout << L"Введите ключ (числа через пробел, например: 2 1 3): ";
    getline(cin, input);
    
    stringstream ss(input);
    int number;
    while (ss >> number) {
        key.push_back(number);
    }
    
    return key;
}

// Функция для ввода широкого текста
wstring inputText(const wstring& prompt) {
    wstring text;
    wcout << prompt;
    getline(wcin, text);
    return text;
}

// Функция для вывода ключа
void printKey(const vector<int>& key) {
    wcout << L"[";
    for (size_t i = 0; i < key.size(); ++i) {
        wcout << key[i];
        if (i < key.size() - 1) wcout << L" ";
    }
    wcout << L"]";
}

int main() {
    // Настраиваем русскую кодировку
    setRussianLocale();
    
    try {
        wcout << L"=== ШИФР СТРОЧНОЙ ПЕРЕСТАНОВКИ ===" << endl;

        wstring plain_text = inputText(L"Введите текст для шифрования: ");
        int len = (RowTranspositionCipher::removeSpaces(plain_text)).length();

        vector<int> key = inputKey();
        
        // Проверка ключа
        if (!RowTranspositionCipher::isValidKey(key,len)) {
            wcerr << L"Ошибка: Неверный ключ! Ключ должен быть перестановкой чисел от 1 до N без повторений." << endl;
            wcerr << L"А так же ключ должен быть делителем количества символов в тексте(без учета пробелов)" << endl;
            wcerr << L"Количество символов в тексте в данный момент = " << len << endl;
            key = inputKey();
        }
        
        // Создание шифратора
        RowTranspositionCipher cipher(key);
        
        wcout << L"Ключ установлен: ";
        printKey(key);
        wcout << L" (размер: " << key.size() << L")" << endl << endl;
        
        // Главное меню
        while (true) {
            wcout << L"Выберите действие:" << endl;
            wcout << L"1. Зашифровать текст" << endl;
            wcout << L"2. Расшифровать текст" << endl;
            wcout << L"3. Сменить ключ" << endl;
            wcout << L"4. Показать текущий ключ" << endl;
            wcout << L"5. Выход" << endl;
            wcout << L"Ваш выбор: ";
            
            string choice;
            getline(cin, choice);
            
            if (choice == "1") {
                // Шифрование
                
                try {
                    wstring encrypted = cipher.encrypt(plain_text);
                    wcout << L"Зашифрованный текст: " << encrypted << endl;
                    cipher.printTable(plain_text);
                } catch (const exception& e) {
                    wcerr << L"Ошибка при шифровании: " << e.what() << endl;
                }
                
            } else if (choice == "2") {
                // Дешифрование
                wstring cipher_text = inputText(L"Введите текст для дешифрования: ");
                
                try {
                    wstring decrypted = cipher.decrypt(cipher_text);
                    wcout << L"Расшифрованный текст: " << decrypted << endl;
                } catch (const exception& e) {
                    wcerr << L"Ошибка при дешифровании: " << e.what() << endl;
                }
                
            } else if (choice == "3") {
                // Смена ключа
                vector<int> new_key = inputKey();
                
                if (!RowTranspositionCipher::isValidKey(new_key,len)) {
                    wcerr << L"Ошибка: Неверный ключ!" << endl;
                } else {
                    cipher.setKey(new_key);
                    wcout << L"Ключ изменен на: ";
                    printKey(new_key);
                    wcout << endl;
                }
                
            } else if (choice == "4") {
                // Показать ключ
                wcout << L"Текущий ключ: ";
                printKey(cipher.getKey());
                wcout << endl;
                
            } else if (choice == "5") {
                // Выход
                wcout << L"Выход из программы." << endl;
                break;
                
            } else {
                wcout << L"Неверный выбор! Попробуйте снова." << endl;
            }
            
            wcout << endl << L"----------------------------------------" << endl << endl;
        }
        
    } catch (const exception& e) {
        wcerr << L"Критическая ошибка: " << e.what() << endl;
        wcout << L"Нажмите Enter для выхода...";
        wcin.get();
        return 1;
    }
    
    wcout << L"Нажмите Enter для выхода...";
    wcin.get();
    return 0;
}