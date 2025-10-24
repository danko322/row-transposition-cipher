#include <string>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <iomanip>



class RowTranspositionCipher {
private:
    std::vector<int> key;


public:
    RowTranspositionCipher(std::vector<int>& key);
    RowTranspositionCipher() = default;
    static bool isValidKey(std::vector<int>& key); 
    static bool isValidKey(std::vector<int>& key,int text_length);
    bool isCurrentKeyValid();
    static std::wstring removeSpaces(std::wstring& text);
    std::wstring removeSpaces1(std::wstring& text);
    std::vector<std::vector<wchar_t>> TableCreate(std::wstring& text);
    std::wstring encrypt(std::wstring& text);
    std::wstring readTableByRowOrder(std::vector<std::vector<wchar_t>>& table);
    std::wstring decrypt(std::wstring& cipherText);
    void printMatrix(std::vector<std::vector<wchar_t>>& matrix);




    std::vector<int> getKey();
    void setKey(std::vector<int>& new_key);

};

class InvalidKeyException : public std::invalid_argument {
public:
    InvalidKeyException(const std::string& message) : std::invalid_argument(message) {}
};

class EmptyTextException : public std::invalid_argument {
public:
    EmptyTextException(const std::string& message) : std::invalid_argument(message) {}
};