# Лабораторная работа №4: Документирование программы

## Структура проекта
- `modeAlphaCipher/` — реализация шифра Гронсфельда.
- `modeBetaCipher/` — реализация шифра маршрутной перестановки.
- `main.cpp` — тесты UnitTest++ для обоих шифров.
- `Makefile` — сборка проекта и генерация документации.
- `Doxyfile` — конфигурация Doxygen.
- `cipher_error.h` — класс исключений.

## Сборка и запуск тестов
```bash
make clean
make
./lab3_tests
```
## Генерация документации (Doxygen)
### HTML (результат: html/index.html):
```bash
make docs
```
### PDF (результат: latex/refman.pdf):
```bash
make pdf
```
