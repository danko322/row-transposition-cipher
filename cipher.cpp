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
    for (char c : text) {
        if (c != ' ') {
            result += c;
        }
    }
    return result;
}

int round_digit(double digit){
    if (digit > int(digit)) return int(digit)+1;
    else return int(digit);
}

std::vector<std::vector<char>> RowTranspositionCipher::TableCreate(std::wstring& text){
    std::wstring prepared_text = removeSpaces(text);
    int text_length = prepared_text.length();
    int key_size = key.size(); // key size = row count

    int cols = round_digit((float)(text_length / key_size)); // cols count
    std::vector<std::vector<char>> table(key_size, std::vector<char>(cols,' '));

    for (int i = 0; i < text_length; i++) {
        int row = i / cols;
        int col = i % cols;
        table[row][col] = prepared_text[i];
    }
    
    return table;
}

    std::wstring RowTranspositionCipher::readTableByRowOrder(std::vector<std::vector<char>>& table) {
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
    
    std::vector<std::vector<char>> table = TableCreate(text);
    return readTableByRowOrder(table);
}
