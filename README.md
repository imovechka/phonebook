# Телефонный справочник

Курсовая работа по ООП. Qt 5.14.2 (MinGW 64-bit), PostgreSQL 16.

## Настройка

Скопировать `config.example.ini` в `config.ini`, выбрать `type=file` или `type=db`.
Для базы данных нужна пустая база `phonebook`, таблицы создаются сами.

## Сборка

    mkdir build
    cd build
    qmake ../phonebook.pro
    mingw32-make release
    cd ..
    build\release\phonebook.exe

Запускать из корня проекта: там лежит `config.ini`.
