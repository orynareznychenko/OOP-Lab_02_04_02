#pragma once
#include "FileRecord.h"
#include <vector>

class Directory {
    std::string parentName;
    FileRecord* files;
    int maxSize; // поле size
    int count;   // поточна кількість

public:
    Directory();
    Directory(std::string pName, int s);
    Directory(const Directory& other);
    ~Directory();

    int size() const { return maxSize; }
    int getCount() const { return count; }
    void addFile(const FileRecord& f);
    long calculateTotalVolume() const;

    Directory& operator = (const Directory& other);
    FileRecord& operator [] (int index); // Метод класу обов'язково

    // Бінарні - Зовнішні дружні (за таблицею)
    friend Directory operator + (const Directory& a, const Directory& b); // Об'єднання
    friend Directory operator * (const Directory& a, const Directory& b); // Перетин
    friend Directory operator - (const Directory& a, const Directory& b); // Різниця

    operator std::string() const;
    friend std::ostream& operator << (std::ostream& out, const Directory& d);
};

class Group {
    std::vector<FileRecord> selection;
public:
    Group(const Directory& dir, long minSize);
    void show() const;
};