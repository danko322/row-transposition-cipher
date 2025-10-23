#include <iostream>
#include <sstream>
#include "cipher.hpp"
#include "windows.h"
using namespace std;

// Функция для ввода ключа с клавиатуры
vector<int> inputKey() {
    vector<int> key;
    string input;
    
    wcout << L"Введите ключ (числа через пробел, например: 2 1 3): ";
    
    // Считываем всю строку
    getline(cin, input);
    
    // Разбиваем строку на числа
    stringstream ss(input);
    int number;
    
    while (ss >> number) {
        key.push_back(number);
    }
    
    return key;
}

// Функция для ввода текста
wstring inputText(const wstring& prompt) {
    wstring text;
    wcout << prompt;
    getline(wcin, text);
    return text;
}

// Функция для вывода ключа
void printKey(const vector<int>& key) {
    cout << "[";
    for (size_t i = 0; i < key.size(); ++i) {
        cout << key[i];
        if (i < key.size() - 1) cout << " ";
    }
    cout << "]";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    try {
        wcout << L"Шифр строчной перестановки" << endl << endl;
        
        // Ввод ключа
        vector<int> key = inputKey();
        
        // Проверка ключа
        if (!RowTranspositionCipher::isValidKey(key)) {
            wcerr << L"Ошибка: Неверный ключ! Ключ должен быть перестановкой чисел от 1 до N без повторений." << endl;
            return 1;
        }
        
        // Создание шифратора
        RowTranspositionCipher cipher(key);
        
        wcout << L"Ключ установлен: ";
        printKey(key);
        cout << endl << endl;
        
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
                wstring plain_text = inputText(L"Введите текст для шифрования: ");
                
                try {
                   wstring encrypted = cipher.encrypt(plain_text);
                    wcout << L"Зашифрованный текст: " << encrypted << endl;
                } catch (const exception& e) {
                    wcerr << L"Ошибка при шифровании: " << e.what() << endl;
                }
                
            } else if (choice == "2") {
                // Дешифрование
                wstring cipher_text = inputText(L"Введите текст для дешифрования: ");
                
                try {
                    //wstring decrypted = cipher.decrypt(cipher_text);
                    //cout << "Расшифрованный текст: " << decrypted << endl;
                } catch (const exception& e) {
                    wcerr << L"Ошибка при дешифровании: " << e.what() << endl;
                }
                
            } else if (choice == "3") {
                // Смена ключа
                vector<int> new_key = inputKey();
                
                if (!RowTranspositionCipher::isValidKey(new_key)) {
                    wcerr << L"Ошибка: Неверный ключ!" << endl;
                } else {
                    cipher.setKey(new_key);
                    wcout << L"Ключ изменен на: ";
                    printKey(new_key);
                    cout << endl;
                }
                
            } else if (choice == "4") {
                // Показать ключ
                wcout << L"Текущий ключ: ";
                printKey(cipher.getKey());
                cout << endl;
                
            } else if (choice == "5") {
                // Выход
                wcout << L"Выход из программы." << endl;
                break;
                
            } else {
                wcout << L"Неверный выбор! Попробуйте снова." << endl;
            }
            
            cout << endl << "----------------------------------------" << endl << endl;
        }
        
    } catch (const exception& e) {
        wcerr << L"Критическая ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}