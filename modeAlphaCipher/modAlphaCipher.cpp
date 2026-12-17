/**
 * @file modAlphaCipher.cpp
 * @brief Реализация шифра Гронсфельда для русских букв.
 * @author Архипова Анастасия Михайловна
 * @version 1.0
 */

#include "modAlphaCipher.h"
#include "cipher_error.h"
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
 * @return Нормализованный ключ (все буквы прописные).
 * @throw cipher_error, если ключ пустой или содержит недопустимые символы.
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Пустой ключ");
    std::wstring tmp;
    for (auto c : s) {
        wchar_t upperC = toUpperRussian(c);
        if (numAlpha.find(upperC) == std::wstring::npos)
            throw cipher_error("Недопустимый символ в ключе (только русские буквы)");
        tmp.push_back(upperC);
    }
    return tmp;
}

/**
 * @brief Валидация открытого текста.
 * @param s Исходный открытый текст.
 * @return Строка из русских прописных букв.
 * @throw cipher_error, если после фильтрации не осталось допустимых букв.
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (auto c : s) {
        wchar_t upperC = toUpperRussian(c);
        if (numAlpha.find(upperC) != std::wstring::npos)
            tmp.push_back(upperC);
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
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Пустой шифротекст");
    std::wstring tmp;
    for (auto c : s) {
        if (numAlpha.find(c) == std::wstring::npos)
            throw cipher_error("Шифротекст содержит недопустимые символы");
        tmp.push_back(c);
    }
    return tmp;
}

/**
 * @brief Конструктор с установкой ключа.
 * @param skey Ключ шифрования (строка русских букв).
 * @throw cipher_error, если ключ некорректен.
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    std::wstring validKey = getValidKey(skey);
    key = convert(validKey);
}

/**
 * @brief Преобразование строки в вектор числовых кодов букв.
 * @param s Строка русских букв.
 * @return Вектор целых кодов.
 */
std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (auto c : s) result.push_back(alphaNum[c]);
    return result;
}

/**
 * @brief Преобразование вектора числовых кодов обратно в строку.
 * @param v Вектор кодов.
 * @return Строка русских букв.
 */
std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (auto i : v) result.push_back(numAlpha[i]);
    return result;
}

/**
 * @brief Зашифровка методом Гронсфельда.
 * @param [in] open_text Открытый текст.
 * @return Зашифрованная строка.
 * @throw cipher_error, если открытый текст пуст или не содержит допустимых букв.
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % numAlpha.size();
    }
    return convert(work);
}

/**
 * @brief Расшифровка методом Гронсфельда.
 * @param [in] cipher_text Шифрованный текст.
 * @return Расшифрованная строка.
 * @throw cipher_error, если шифротекст пуст или содержит недопустимые символы.
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + numAlpha.size() - key[i % key.size()]) % numAlpha.size();
    }
    return convert(work);
}
