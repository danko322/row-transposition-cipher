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

std::vector<std::vector<wchar_t>> RowTranspositionCipher::TableCreate(std::wstring& text){
    std::wstring prepared_text = removeSpaces(text);
    int text_length = prepared_text.length();
    int key_size = key.size(); // key size = количество строк

    int cols = (text_length / key_size); // Количество столбцов
    std::vector<std::vector<wchar_t>> table(key_size, std::vector<wchar_t>(cols,' '));

    for (int i = 0; i < text_length; i++) {
        int row = i / cols;
        int col = i % cols;
        table[row][col] = prepared_text[i];
    }
    
    return table;
}

std::wstring RowTranspositionCipher::encrypt(std::wstring& plain_text) {
    int row_count = key.size();
    int len = plain_text.length();
    int col_count = len / row_count;
    
    auto table = TableCreate(plain_text);
    
    std::wcout << L"=== ПРОЦЕСС ШИФРОВАНИЯ ===" << std::endl;
    std::wcout << L"Исходная таблица:" << std::endl;
    printMatrix(table);
    
    std::vector<std::vector<wchar_t>> temp_table = table; 
    
    for (int original_row = 0; original_row < row_count; original_row++) {
        int new_row_position = key[original_row] - 1; 
        
        table[new_row_position] = temp_table[original_row];
        
        std::wcout << L"Перемещаем строку " << (original_row + 1) 
                   << L" в позицию " << (new_row_position + 1) << std::endl;
        printMatrix(table);
    }
    
    std::wstring result;
    for (size_t row = 0; row < row_count; row++) {
        for (size_t col = 0; col < col_count; col++) {
            result += table[row][col];
        }
    }
    
    std::wcout << L"Итоговый шифротекст: " << result << std::endl;
    std::wcout << L"=========================" << std::endl;
    
    return result;
}

std::wstring RowTranspositionCipher::decrypt(std::wstring& cipher_text) {
    int row_count = key.size();
    int col_count = cipher_text.length() / row_count;
    
    auto table = TableCreate(cipher_text);
    
    std::wcout << L"=== ПРОЦЕСС ДЕШИФРОВАНИЯ ===" << std::endl;
    std::wcout << L"Зашифрованная таблица:" << std::endl;
    printMatrix(table);
    
    std::vector<std::vector<wchar_t>> temp_table = table;
    
    for (int current_row = 0; current_row < row_count; current_row++) {
        
        int original_row = -1;
        for (int i = 0; i < row_count; i++) {
            if (key[i] - 1 == (current_row)) {
                original_row = i;
                break;
            }
        }
        
        if (original_row != -1) {
            table[original_row] = temp_table[current_row];
            
            std::wcout << L"Возвращаем строку из позиции " << (current_row + 1) 
                       << L" в исходную позицию " << (original_row + 1) << std::endl;
            printMatrix(table);
        }
    }
    
    std::wstring result;
    for (int row = 0; row < row_count; row++) {
        for (int col = 0; col < col_count; col++) {
            result += table[row][col];
        }
    }
    
    std::wcout << L"Исходный текст: " << result << std::endl;
    std::wcout << L"==========================" << std::endl;
    
    return result;
}


void RowTranspositionCipher::printMatrix(std::vector<std::vector<wchar_t>>& matrix) {
    if (matrix.empty()) return;
    
    int rows = matrix.size();
    int cols = matrix[0].size();
    
    std::wcout << L"   ";
    for (int col = 0; col < cols; col++) {
        std::wcout << L"[" << (col + 1) << L"] ";
    }
    std::wcout << std::endl;
    
    for (int row = 0; row < rows; row++) {
        std::wcout << L"[" << (row + 1) << L"] ";
        for (int col = 0; col < cols; col++) {
            std::wcout << L" " << matrix[row][col] << L"  ";
        }
        std::wcout << std::endl;
    }
    std::wcout << std::endl;
}