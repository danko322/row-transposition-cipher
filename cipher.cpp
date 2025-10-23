#include "cipher.hpp"
#include "algorithm"

bool RowTranspositionCipher::isValidKey(std::vector<int>& key){
    if (key.empty()) {
        return false;
    }
    
    std::vector<bool> used(key.size() + 1, false);
    
    for (size_t i = 0; i < key.size(); ++i) {
        int k = key[i];
        if (k < 1 || k > static_cast<int>(key.size())) {
            return false;
        }
        if (used[k]) {
            return false;
        }
        used[k] = true;
    }
    
    return true;
}

bool RowTranspositionCipher::isValidKey(std::vector<int>& key, int text_length){
    if (key.empty()) {
        return false;
    }
    
    std::vector<bool> used(key.size() + 1, false);
    
    for (size_t i = 0; i < key.size(); ++i) {
        int k = key[i];
        if (k < 1 || k > static_cast<int>(key.size())) {
            return false;
        }
        if (used[k]) {
            return false;
        }
        used[k] = true;
    }

    if (text_length % key.size() == 0){
        return true;
    }
    
    else return false;
    
    return true;
}

bool RowTranspositionCipher::isCurrentKeyValid() {
    return isValidKey(this->key);
}

std::vector<int> RowTranspositionCipher::getKey(){
    return key;
}

void RowTranspositionCipher::setKey(std::vector<int>& new_key){
    if(!isValidKey(new_key)){
        throw InvalidKeyException("Ключ должен быть положительным числом");
    }
    key = new_key;
}

RowTranspositionCipher::RowTranspositionCipher(std::vector<int>& key) {
    if (!isValidKey(key)) {
        throw InvalidKeyException("Ключ должен быть перестановкой чисел от 1 до N без повторений");
    }
    this->key = key;
}

std::wstring RowTranspositionCipher::removeSpaces(std::wstring& text) {
    if (text.empty()) {
        throw EmptyTextException("Текст не может быть пустым");
    }
    std::wstring result;
    for (wchar_t c : text) {
        if (c != ' ') {
            result += c;
        }
    }
    return result;
}

std::wstring RowTranspositionCipher::removeSpaces1(std::wstring& text){
    return(this->removeSpaces(text));
}

int round_digit(double digit){
    if (digit > int(digit)) return int(digit)+1;
    else return int(digit);
}

std::vector<std::vector<wchar_t>> RowTranspositionCipher::TableCreate(std::wstring& text){
    std::wstring prepared_text = removeSpaces(text);
    int text_length = prepared_text.length();
    int key_size = key.size(); // key size = количество строк

    int cols = round_digit((float)(text_length / key_size)); // Количество столбцов
    std::vector<std::vector<wchar_t>> table(key_size, std::vector<wchar_t>(cols,' '));

    for (int i = 0; i < text_length; i++) {
        int row = i / cols;
        int col = i % cols;
        table[row][col] = prepared_text[i];
    }
    
    return table;
}

    std::wstring RowTranspositionCipher::readTableByRowOrder(std::vector<std::vector<wchar_t>>& table) {
    std::wstring result;
    int key_size = key.size();
    int cols = table.empty() ? 0 : table[0].size();
    
    // Читаем строки в порядке ключа перестановки
    for (int key_index = 0; key_index < key_size; key_index++) {
        int row = key[key_index] - 1;

        for (int col = 0; col < cols; col++) {
            if (table[row][col] != ' ') {
                result += table[row][col];
            }
         }
    }
    
    return result;
}

std::wstring RowTranspositionCipher::encrypt(std::wstring& text) {
    if (text.empty()) {
        throw EmptyTextException("Текст для шифрования не может быть пустым");
    }
    
    std::vector<std::vector<wchar_t>> table = TableCreate(text);
    return readTableByRowOrder(table);
}

std::wstring RowTranspositionCipher::decrypt(std::wstring& cipher_text) {
    if (cipher_text.empty()) {
        throw EmptyTextException("Текст для дешифрования не может быть пустым");
    }
    
    size_t key_size = key.size();
    int text_length = cipher_text.length();
    
    // Вычисляем количество столбцов в исходной таблице
    int cols = (text_length + static_cast<int>(key_size) - 1) / static_cast<int>(key_size);
    
    // Определяем длину каждой строки в зашифрованном тексте
    std::vector<int> row_lengths(key_size, cols);
    int total_cells = static_cast<int>(key_size) * cols;
    if (total_cells > text_length) {
        row_lengths[key_size - 1] = cols - (total_cells - text_length);
    }
    
    // Распределяем зашифрованный текст по строкам в порядке ключа
    std::vector<std::wstring> encrypted_rows(key_size);
    int current_pos = 0;
    
    for (size_t key_index = 0; key_index < key_size; ++key_index) {
        int row_idx = key[key_index] - 1;
        int length = row_lengths[row_idx];
        
        if (current_pos + length <= text_length) {
            encrypted_rows[row_idx] = cipher_text.substr(current_pos, length);
            current_pos += length;
        }
    }
    
    // Восстанавливаем исходную таблицу
    std::wstring result;
    for (size_t row = 0; row < key_size; ++row) {
        result += encrypted_rows[row];
    }
    
    return result;
}

void RowTranspositionCipher::printTable(std::wstring& text) {
    auto table = TableCreate(text);
    
    std::wcout << L"\n=== ПРОМЕЖУТОЧНАЯ ТАБЛИЦА ===" << std::endl;
    std::wcout << L"Текст: " << text << std::endl;
    std::wcout << L"Ключ: ";
    for (int k : key) std::wcout << k << L" ";
    std::wcout << std::endl;
    std::wcout << L"Размер: " << table.size() << L"x" << (table.empty() ? 0 : table[0].size()) << std::endl;
    
    // Вывод таблицы с рамкой
    std::wcout << L"\n   ";
    for (size_t col = 0; col < (table.empty() ? 0 : table[0].size()); ++col) {
        std::wcout << L"---";
    }
    std::wcout << L"-" << std::endl;
    
    for (size_t row = 0; row < table.size(); ++row) {
        std::wcout << L" " << (row + 1) << L" |";
        for (size_t col = 0; col < table[row].size(); ++col) {
            wchar_t c = table[row][col];
            std::wcout << L" " << (c == L' ' ? L'.' : c) << L" ";
        }
        std::wcout << L"|" << std::endl;
    }
    
    std::wcout << L"   ";
    for (size_t col = 0; col < (table.empty() ? 0 : table[0].size()); ++col) {
        std::wcout << L"---";
    }
    std::wcout << L"-" << std::endl;
    
    // Номера столбцов
    std::wcout << L"    ";
    for (size_t col = 0; col < (table.empty() ? 0 : table[0].size()); ++col) {
        std::wcout << (col + 1) << L"  ";
    }
    std::wcout << std::endl;
    
    // Демонстрация процесса шифрования
    std::wcout << L"\nПроцесс шифрования:" << std::endl;
    std::wstring cipher_demo;
    for (int k : key) {
        size_t row = static_cast<size_t>(k - 1);
        if (row < table.size()) {
            std::wstring row_content;
            for (wchar_t c : table[row]) {
                if (c != L' ') {
                    row_content += c;
                }
            }
            cipher_demo += row_content;
            std::wcout << L"Строка " << k << L": \"" << row_content << L"\" -> \"" << cipher_demo << L"\"" << std::endl;
        }
    }
    
    std::wcout << L"==============================" << std::endl;
}
