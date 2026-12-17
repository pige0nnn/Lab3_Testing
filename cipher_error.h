/**
 * @file cipher_error.h
 * @brief Заголовочный файл класса исключений cipher_error.
 * @author Архипова Анастасия Михайловна
 */

#pragma once
#include <stdexcept>
#include <string>

/**
 * @brief Класс исключений для модулей шифрования.
 * @details Наследуется от std::invalid_argument и используется для сигнализации
 * об ошибках входных данных (пустой ключ, недопустимые символы и т. п.).
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор исключения со строковым описанием ошибки.
     * @param what_arg Описание ошибки.
     */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}

    /**
     * @brief Конструктор исключения с C-строкой описания ошибки.
     * @param what_arg Описание ошибки.
     */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};
