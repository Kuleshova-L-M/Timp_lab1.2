/**
 * @file TableCipher.h
 * @brief Заголовочный файл модуля шифрования табличной маршрутной перестановкой
 * @details Содержит объявление класса исключения cipher_error и класса TableCipher,
 *          реализующего зашифрование и расшифрование по таблице с заданным числом столбцов.
 */

#pragma once
#include <string>
#include <stdexcept> // Для std::invalid_argument

/**
 * @brief Класс-исключение для модуля шифрования
 * @details Наследуется от std::invalid_argument и возбуждается при ошибках
 *          валидации ключа или входных текстовых данных.
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор исключения от строки std::string
     * @param [in] what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}

    /**
     * @brief Конструктор исключения от C-строки
     * @param [in] what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Шифрование методом табличной маршрутной перестановки
 * @details Количество столбцов таблицы задаётся в конструкторе. Запись выполняется
 *          по горизонтали слева направо и сверху вниз, считывание — сверху вниз и справа налево.
 */
class TableCipher {
private:
    int key; ///< Количество столбцов таблицы (ключ)

    /**
     * @brief Проверка корректности открытого текста
     * @param [in] s Исходный открытый текст
     * @return Проверенный открытый текст
     * @throw cipher_error Если открытый текст пуст или некорректен
     */
    std::wstring getValidOpenText(const std::wstring& s) const;

    /**
     * @brief Проверка корректности зашифрованного текста
     * @param [in] s Исходный зашифрованный текст
     * @return Проверенный шифротекст
     * @throw cipher_error Если шифротекст пуст или содержит недопустимые символы
     */
    std::wstring getValidCipherText(const std::wstring& s) const;

public:
    TableCipher() = delete; ///< Запрет конструктора по умолчанию

    /**
     * @brief Конструктор для установки ключа (количества столбцов)
     * @param [in] k Количество столбцов таблицы
     * @throw cipher_error Если количество столбцов некорректно (например, меньше или равно нулю)
     */
    explicit TableCipher(int k);

    /**
     * @brief Зашифрование открытого текста
     * @param [in] open_text Открытый текст
     * @return Зашифрованная строка
     * @throw cipher_error Если открытый текст некорректен или ключ не подходит для текста
     */
    std::wstring encrypt(const std::wstring& open_text) const;

    /**
     * @brief Расшифрование шифротекста
     * @param [in] cipher_text Зашифрованный текст
     * @return Расшифрованная строка
     * @throw cipher_error Если шифротекст некорректен или ключ не подходит для текста
     */
    std::wstring decrypt(const std::wstring& cipher_text) const;
};
