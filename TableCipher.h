#pragma once
#include <string>
#include <stdexcept> // 

//  Класс исключения
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

class TableCipher {
private:
    int key; // Количество столбцов

    // Методы валидации
    std::wstring getValidOpenText(const std::wstring& s) const;
    std::wstring getValidCipherText(const std::wstring& s) const;

public:
    TableCipher() = delete; //  Запрет конструктора по умолчанию
    explicit TableCipher(int k);

    std::wstring encrypt(const std::wstring& open_text) const; // Принимает/возвращает константные ссылки для эффективности
    std::wstring decrypt(const std::wstring& cipher_text) const;
};
