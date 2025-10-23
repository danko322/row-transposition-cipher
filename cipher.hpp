#include <string>
#include <vector>
#include <stdexcept>



class RowTranspositionCipher {
private:
    std::vector<int> key;


public:
    RowTranspositionCipher(std::vector<int>& key);
    RowTranspositionCipher() = delete;
    static bool isValidKey(std::vector<int>& key); 
    bool isCurrentKeyValid();
    std::string removeSpaces(std::string& text);
    std::vector<std::vector<char>> TableCreate(std::string& text);
    std::string encrypt(std::string& text);
    std::string readTableByRowOrder(std::vector<std::vector<char>>& table);
    std::string decrypt(std::string& cipherText);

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