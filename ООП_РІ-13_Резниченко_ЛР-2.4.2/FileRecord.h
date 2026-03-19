#pragma once
#include <iostream>
#include <string>

class FileRecord {
    std::string name;
    std::string ext;
    std::string createDate;
    long size;
    bool readOnly, hidden, systemAttr;
    bool selected, deleted;

public:
    FileRecord();
    FileRecord(std::string n, std::string e, long s);
    FileRecord(const FileRecord& other);

    // Гетери та сетери (контроль коректності)
    std::string getName() const { return name; }
    void setName(std::string n) { if (!n.empty()) name = n; }
    long getSize() const { return size; }
    void setSize(long s) { size = (s >= 0) ? s : 0; }
    bool getDeleted() const { return deleted; }

    // Операції - Методи класу (згідно таблиці)
    FileRecord& operator = (const FileRecord& other);
    FileRecord& operator ++ ();    // Префіксний
    FileRecord operator ++ (int);  // Постфіксний
    FileRecord& operator -- ();
    FileRecord operator -- (int);

    bool operator == (const FileRecord& other) const;
    operator std::string() const; // Приведення до рядка

    friend std::ostream& operator << (std::ostream& out, const FileRecord& f);
    friend std::istream& operator >> (std::istream& in, FileRecord& f);
};