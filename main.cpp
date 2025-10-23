#include <iostream>
#include <sstream>
#include "cipher.hpp"
#include "windows.h"
using namespace std;

// Функция для ввода ключа с клавиатуры
vector<int> inputKey() {
    vector<int> key;
    string input;
    
    cout << "Введите ключ (числа через пробел, например: 2 1 3): ";
    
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
string inputText(const string& prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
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

    try {
        cout << "Шифр строчной перестановки" << endl << endl;
        
        // Ввод ключа
        vector<int> key = inputKey();
        
        // Проверка ключа
        if (!RowTranspositionCipher::isValidKey(key)) {
            cerr << "Ошибка: Неверный ключ! Ключ должен быть перестановкой чисел от 1 до N без повторений." << endl;
            return 1;
        }
        
        // Создание шифратора
        RowTranspositionCipher cipher(key);
        
        cout << "Ключ установлен: ";
        printKey(key);
        cout << endl << endl;
        
        // Главное меню
        while (true) {
            cout << "Выберите действие:" << endl;
            cout << "1. Зашифровать текст" << endl;
            cout << "2. Расшифровать текст" << endl;
            cout << "3. Сменить ключ" << endl;
            cout << "4. Показать текущий ключ" << endl;
            cout << "5. Выход" << endl;
            cout << "Ваш выбор: ";
            
            string choice;
            getline(cin, choice);
            
            if (choice == "1") {
                // Шифрование
                string plain_text = inputText("Введите текст для шифрования: ");
                
                try {
                    string encrypted = cipher.encrypt(plain_text);
                    cout << "Зашифрованный текст: " << encrypted << endl;
                } catch (const exception& e) {
                    cerr << "Ошибка при шифровании: " << e.what() << endl;
                }
                
            } else if (choice == "2") {
                // Дешифрование
                string cipher_text = inputText("Введите текст для дешифрования: ");
                
                try {
                    //string decrypted = cipher.decrypt(cipher_text);
                    //cout << "Расшифрованный текст: " << decrypted << endl;
                } catch (const exception& e) {
                    cerr << "Ошибка при дешифровании: " << e.what() << endl;
                }
                
            } else if (choice == "3") {
                // Смена ключа
                vector<int> new_key = inputKey();
                
                if (!RowTranspositionCipher::isValidKey(new_key)) {
                    cerr << "Ошибка: Неверный ключ!" << endl;
                } else {
                    cipher.setKey(new_key);
                    cout << "Ключ изменен на: ";
                    printKey(new_key);
                    cout << endl;
                }
                
            } else if (choice == "4") {
                // Показать ключ
                cout << "Текущий ключ: ";
                printKey(cipher.getKey());
                cout << endl;
                
            } else if (choice == "5") {
                // Выход
                cout << "Выход из программы." << endl;
                break;
                
            } else {
                cout << "Неверный выбор! Попробуйте снова." << endl;
            }
            
            cout << endl << "----------------------------------------" << endl << endl;
        }
        
    } catch (const exception& e) {
        cerr << "Критическая ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}