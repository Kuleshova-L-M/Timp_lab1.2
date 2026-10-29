#include <iostream>
#include <locale>
#include <clocale>
#include <iostream>
#include <locale>
#include <clocale>
#include <limits>
#include <string>
#include "TableCipher.h"

int main() {
    std::setlocale(LC_ALL, "");
    std::wcin.imbue(std::locale(""));
    std::wcout.imbue(std::locale(""));

    //Внешний блок try-catch для обработки ошибок ввода ключа и запуска
    try {
        int key;
        std::wcout << L"Введите ключ (число столбцов): ";
        if (!(std::wcin >> key))
            throw cipher_error("Invalid key input"); //Защита от букв вместо цифр

        TableCipher cipher(key); // Конструктор может выбросить исключение

        int choice = -1;
        while (choice != 0) {
            // Вывод операции теперь в скобочках, точно как в первой программе
            std::wcout << L"Шифратор готов. Введите операцию (0-выход, 1-зашифровать, 2-расшифровать): ";
            
            if (!(std::wcin >> choice))
                throw cipher_error("Invalid operation input"); // Защита от неверного ввода

            if (choice > 2) {
                std::wcout << L"Недопустимая операция\n";
                continue;
            }

            if (choice > 0) {
                std::wstring text;
                std::wcout << L"Введите текст: ";

                //Очистка буфера перед getline для корректного чтения строки
                std::wcin.ignore(std::numeric_limits<std::streamsize>::max(), L'\n');
                std::getline(std::wcin, text);

                //Внутренний try-catch для перехвата ошибок шифрования/расшифрования
                try {
                    if (choice == 1) {
                        std::wcout << L"Зашифрованный текст: ["
                                   << cipher.encrypt(text) << L"]\n";
                    } else {
                        std::wcout << L"Расшифрованный текст: ["
                                   << cipher.decrypt(text) << L"]\n";
                    }
                } catch (const cipher_error& e) {
                    std::wcerr << L"Ошибка: " << e.what() << L"\n";
                }
            }
        }
        std::wcout << L"Программа завершена.\n";
    } catch (const cipher_error& e) {
        std::wcerr << L"Ошибка: " << e.what() << L"\n";
    } catch (const std::exception& e) {
        std::wcerr << L"Ошибка: " << e.what() << L"\n";
    }

    return 0;
}

