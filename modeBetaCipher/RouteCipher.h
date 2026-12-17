/**
 * @file RouteCipher.h
 * @brief Заголовочный файл для модуля шифрования маршрутной перестановкой.
 * @author Архипова Анастасия Михайловна
 * @version 1.0
 */

#pragma once
#include <string>
#include <vector>

/**
 * @brief Шифрование методом маршрутной перестановки.
 * @details Ключ — целое положительное число, задающее число столбцов таблицы.
 * Текст записывается в таблицу построчно и считывается по столбцам справа налево.
 * @warning Реализация только для русского алфавита.
 */
class RouteCipher {
private:
    int key; ///< Ключ шифрования — число столбцов таблицы.

    /**
     * @brief Валидация ключа.
     * @param s Строка ключа.
     * @return Проверенная строка ключа (только цифры).
     * @throw cipher_error, если строка пуста или содержит нецифровые символы.
     */
    std::wstring getValidKey(const std::wstring& s);

    /**
     * @brief Валидация открытого текста.
     * @param s Открытый текст.
     * @return Строка из русских прописных букв.
     * @throw cipher_error, если допустимых букв нет.
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /**
     * @brief Валидация шифрованного текста.
     * @param s Шифротекст.
     * @return Проверенная строка.
     * @throw cipher_error, если строка пуста или содержит недопустимые символы.
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    /**
     * @brief Конструктор без параметров (удалён).
     */
    RouteCipher() = delete;

    /**
     * @brief Конструктор с установкой ключа.
     * @param skey Ключ (строка из цифр).
     * @throw cipher_error при некорректном ключе.
     */
    RouteCipher(const std::wstring& skey);

    /**
     * @brief Зашифровка текста методом маршрутной перестановки.
     * @param [in] open_text Открытый текст.
     * @return Зашифрованная строка.
     * @throw cipher_error при отсутствии допустимых букв.
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифровка текста методом маршрутной перестановки.
     * @param [in] cipher_text Шифрованный текст.
     * @return Расшифрованная строка.
     * @throw cipher_error при недопустимых символах или пустой строке.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
