#include "TableCipher.h"

//Вспомогательные функции для работы с русским алфавитом
namespace {
const std::wstring UPPER = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const std::wstring LOWER = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";

bool isUpperRussian(wchar_t c) { return UPPER.find(c) != std::wstring::npos; }
bool isLowerRussian(wchar_t c) { return LOWER.find(c) != std::wstring::npos; }
wchar_t toUpperRussian(wchar_t c) {
    size_t pos = LOWER.find(c);
    return (pos == std::wstring::npos) ? c : UPPER[pos];
}
}

//  Добавлена проверка корректности ключа
TableCipher::TableCipher(int k) {
    if (k <= 0)
        throw cipher_error("Key must be positive"); // [ДОБАВЛЕНО]
    key = k;
}

//Валидация открытого текста
std::wstring TableCipher::getValidOpenText(const std::wstring& s) const {
    std::wstring tmp;
    for (wchar_t c : s) {
        if (isLowerRussian(c))
            tmp.push_back(toUpperRussian(c));
        else if (isUpperRussian(c))
            tmp.push_back(c);
        else
            throw cipher_error("Invalid character in open text"); //
    }
    if (tmp.empty())
        throw cipher_error("Empty open text"); // 
    return tmp;
}

// Валидация шифротекста
std::wstring TableCipher::getValidCipherText(const std::wstring& s) const {
    if (s.empty())
        throw cipher_error("Empty cipher text");
    for (wchar_t c : s) {
        if (!isUpperRussian(c))
            throw cipher_error("Invalid cipher text: only uppercase Russian letters are allowed");
    }
    return s;
}

// убран паддинг пробелами
std::wstring TableCipher::encrypt(const std::wstring& open_text) const {
    std::wstring text = getValidOpenText(open_text); //  Валидация

    int n = static_cast<int>(text.size());
    int rows = (n + key - 1) / key; //  Безопасное вычисление строк

    std::wstring result;
    result.reserve(n);

    // Считывание: сверху вниз, справа налево
    for (int c = key - 1; c >= 0; --c) {
        for (int r = 0; r < rows; ++r) {
            int idx = r * key + c;
            if (idx < n) // [ИЗМЕНЕНО] Проверка, чтобы не добавлять лишние символы
                result.push_back(text[idx]);
        }
    }
    return result;
}

// Переписана логика расшифрования без учета пробелов
std::wstring TableCipher::decrypt(const std::wstring& cipher_text) const {
    std::wstring ctext = getValidCipherText(cipher_text); //  Валидация

    int n = static_cast<int>(ctext.size());
    int rows = (n + key - 1) / key;

    std::wstring result(n, L' ');
    size_t pos = 0;

    for (int c = key - 1; c >= 0; --c) {
        for (int r = 0; r < rows; ++r) {
            int idx = r * key + c;
            if (idx < n) {
                // Защита от выхода за границы
                if (pos >= ctext.size()) throw cipher_error("Invalid cipher text length");
                result[idx] = ctext[pos++];
            }
        }
    }
    //Проверка, что весь текст был использован
    if (pos != ctext.size()) throw cipher_error("Invalid cipher text length");

    return result;
}
