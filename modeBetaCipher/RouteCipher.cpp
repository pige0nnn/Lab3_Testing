/**
 * @file RouteCipher.cpp
 * @brief Реализация шифра маршрутной перестановки.
 * @author Архипова Анастасия Михайловна
 * @version 1.0
 */

#include "RouteCipher.h"
#include "cipher_error.h"
#include <iostream>
#include <algorithm>
#include <cwctype>

/**
 * @brief Преобразование строчной русской буквы в прописную.
 * @param c Входной символ.
 * @return Прописная русская буква или исходный символ без изменений.
 */
static wchar_t toUpperRussian(wchar_t c) {
    if (c >= L'а' && c <= L'я') return c - L'а' + L'А';
    if (c == L'ё') return L'Ё';
    return c;
}

/**
 * @brief Валидация ключа.
 * @param s Исходная строка ключа.
 * @return Проверенная строка ключа.
 * @throw cipher_error, если строка пуста или содержит нецифровые символы.
 */
std::wstring RouteCipher::getValidKey(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Пустой ключ");
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (!iswdigit(c)) throw cipher_error("Ключ должен состоять только из цифр");
    }
    return tmp;
}

/**
 * @brief Валидация открытого текста.
 * @param s Исходный открытый текст.
 * @return Строка из русских прописных букв.
 * @throw cipher_error, если после фильтрации не осталось допустимых букв.
 */
std::wstring RouteCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (auto c : s) {
        wchar_t upperC = toUpperRussian(c);
        if ((upperC >= L'А' && upperC <= L'Я') || upperC == L'Ё') {
            tmp.push_back(upperC);
        }
    }
    if (tmp.empty()) throw cipher_error("В тексте нет допустимых русских букв");
    return tmp;
}

/**
 * @brief Валидация шифрованного текста.
 * @param s Исходный шифротекст.
 * @return Проверенная строка.
 * @throw cipher_error, если строка пуста или содержит недопустимые символы.
 */
std::wstring RouteCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Пустой шифротекст");
    std::wstring tmp;
    for (auto c : s) {
        if (c == L' ') {
            tmp.push_back(c);
        } else if ((c >= L'А' && c <= L'Я') || c == L'Ё') {
            tmp.push_back(c);
        } else {
            throw cipher_error("Шифротекст содержит недопустимые символы (только русские заглавные буквы)");
        }
    }
    return tmp;
}

/**
 * @brief Конструктор с установкой ключа.
 * @param skey Ключ шифрования — строка из цифр.
 * @throw cipher_error, если ключ некорректен.
 */
RouteCipher::RouteCipher(const std::wstring& skey) {
    std::wstring validKeyStr = getValidKey(skey);
    try { key = std::stoi(validKeyStr); }
    catch (...) { throw cipher_error("Ключ слишком большой"); }
    if (key <= 0) throw cipher_error("Ключ должен быть положительным числом");
}

/**
 * @brief Зашифровка текста методом маршрутной перестановки.
 * @param [in] open_text Открытый текст.
 * @return Зашифрованная строка.
 * @throw cipher_error, если в тексте нет допустимых русских букв.
 */
std::wstring RouteCipher::encrypt(const std::wstring& open_text) {
    std::wstring validText = getValidOpenText(open_text);
    if (validText.empty()) return L"";

    int rows = (validText.length() + key - 1) / key;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));

    int index = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < key; j++)
            if (index < (int)validText.length())
                table[i][j] = validText[index++];

    std::wstring result;
    for (int j = key - 1; j >= 0; j--)
        for (int i = 0; i < rows; i++)
            result += table[i][j];

    return result;
}

/**
 * @brief Расшифровка текста методом маршрутной перестановки.
 * @param [in] cipher_text Шифрованный текст.
 * @return Расшифрованная строка.
 * @throw cipher_error, если шифротекст пуст или содержит недопустимые символы.
 */
std::wstring RouteCipher::decrypt(const std::wstring& cipher_text) {
    std::wstring validText = getValidCipherText(cipher_text);
    if (validText.empty()) return L"";

    int rows = (validText.length() + key - 1) / key;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));

    int index = 0;
    for (int j = key - 1; j >= 0; j--)
        for (int i = 0; i < rows; i++)
            if (index < (int)validText.length())
                table[i][j] = validText[index++];

    std::wstring result;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < key; j++)
            result += table[i][j];

    while (!result.empty() && result.back() == L' ') result.pop_back();
    return result;
}
