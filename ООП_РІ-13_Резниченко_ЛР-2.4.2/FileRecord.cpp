#include "FileRecord.h"
#include <sstream>

using namespace std;

FileRecord::FileRecord() : name("empty"), ext("tmp"), size(0), readOnly(false), hidden(false), systemAttr(false), deleted(false), selected(false) {
    createDate = "2026-03-19";
}

FileRecord::FileRecord(string n, string e, long s) : name(n), ext(e) {
    setSize(s);
    createDate = "2026-03-19";
    readOnly = hidden = systemAttr = deleted = selected = false;
}

FileRecord::FileRecord(const FileRecord& other) { *this = other; }

FileRecord& FileRecord::operator=(const FileRecord& other) {
    if (this != &other) {
        name = other.name; ext = other.ext; size = other.size;
        createDate = other.createDate; deleted = other.deleted;
    }
    return *this;
}

FileRecord& FileRecord::operator++() { size++; return *this; }
FileRecord FileRecord::operator++(int) { FileRecord temp = *this; size++; return temp; }
FileRecord& FileRecord::operator--() { if (size > 0) size--; return *this; }
FileRecord FileRecord::operator--(int) { FileRecord temp = *this; if (size > 0) size--; return temp; }

bool FileRecord::operator==(const FileRecord& other) const {
    return (name == other.name && ext == other.ext);
}

FileRecord::operator string() const {
    stringstream ss;
    ss << name << "." << ext << " (" << size << " bytes)";
    return ss.str();
}

ostream& operator << (ostream& out, const FileRecord& f) {
    out << string(f);
    return out;
}

istream& operator >> (istream& in, FileRecord& f) {
    cout << "Name: "; in >> f.name;
    cout << "Ext: "; in >> f.ext;
    cout << "Size: "; in >> f.size;
    return in;
}