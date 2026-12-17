/**
 * @file modAlphaCipher.h
 * @brief Заголовочный файл для модуля шифрования методом Гронсфельда.
 * @author Архипова Анастасия Михайловна
 * @version 1.0
 */

#pragma once
#include <vector>
#include <string>
#include <map>

/**
 * @brief Шифрование методом Гронсфельда (русский алфавит).
 * @details Ключ устанавливается в конструкторе. Для зашифровки и расшифровки
 * предназначены методы encrypt и decrypt. Все операции выполняются над
 * русскими буквами; регистр открытого текста и ключа нормализуется к прописному.
 * @warning Реализация только для русского алфавита.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит: буква → индекс.
    std::map<wchar_t, int> alphaNum; ///< Обратное отображение: буква → код.
    std::vector<int> key;            ///< Числовой ключ (последовательность кодов букв).

    std::vector<int> convert(const std::wstring& s);        ///< Преобразование «строка → вектор кодов».
    std::wstring convert(const std::vector<int>& v);        ///< Преобразование «вектор кодов → строка».
    std::wstring getValidKey(const std::wstring& s);        ///< Валидация ключа.
    std::wstring getValidOpenText(const std::wstring& s);   ///< Валидация открытого текста.
    std::wstring getValidCipherText(const std::wstring& s); ///< Валидация шифрованного текста.

public:
    /**
     * @brief Конструктор без параметров (удалён).
     * @details Ключ должен быть задан явно, поэтому конструктор по умолчанию запрещён.
     */
    modAlphaCipher() = delete;

    /**
     * @brief Конструктор с установкой ключа.
     * @param skey Ключ шифрования (строка русских букв).
     * @throw cipher_error, если ключ пуст или содержит недопустимые символы.
     */
    modAlphaCipher(const std::wstring& skey);

    /**
     * @brief Зашифровка текста методом Гронсфельда.
     * @param [in] open_text Открытый текст. Не должен быть пустой строкой.
     * @return Зашифрованная строка (русские прописные буквы).
     * @throw cipher_error, если в тексте нет допустимых русских букв.
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифровка текста методом Гронсфельда.
     * @param [in] cipher_text Шифрованный текст (только русские прописные буквы).
     * @return Расшифрованная строка.
     * @throw cipher_error, если шифротекст пуст или содержит недопустимые символы.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
