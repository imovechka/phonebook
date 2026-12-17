QT += widgets sql
CONFIG += c++14
TARGET = phonebook

SOURCES += src/main.cpp src/MainWindow.cpp src/ContactDialog.cpp \
           src/DbStorage.cpp src/FileStorage.cpp src/PhoneBook.cpp \
           src/Validator.cpp src/Utf8.cpp

HEADERS += src/MainWindow.h src/ContactDialog.h src/DbStorage.h \
           src/FileStorage.h src/ContactStorage.h src/PhoneBook.h \
           src/Contact.h src/Validator.h src/Utf8.h
