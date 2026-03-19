#include "Directory.h"

using namespace std;

Directory::Directory() : parentName("Root"), maxSize(10), count(0) {
    files = new FileRecord[maxSize];
}

Directory::Directory(string pName, int s) : parentName(pName), maxSize(s), count(0) {
    files = new FileRecord[maxSize];
}

Directory::Directory(const Directory& other) : files(nullptr) { *this = other; }

Directory::~Directory() { delete[] files; }

void Directory::addFile(const FileRecord& f) {
    if (count < maxSize) files[count++] = f;
}

long Directory::calculateTotalVolume() const {
    long total = 0;
    for (int i = 0; i < count; i++) total += files[i].getSize();
    return total;
}

Directory& Directory::operator=(const Directory& other) {
    if (this == &other) return *this;
    delete[] files;
    parentName = other.parentName;
    maxSize = other.maxSize;
    count = other.count;
    files = new FileRecord[maxSize];
    for (int i = 0; i < count; i++) files[i] = other.files[i];
    return *this;
}

FileRecord& Directory::operator[](int index) {
    return files[index];
}

Directory operator+(const Directory& a, const Directory& b) {
    Directory res("Union", a.maxSize + b.maxSize);
    for (int i = 0; i < a.count; i++) res.addFile(a.files[i]);
    for (int i = 0; i < b.count; i++) {
        bool exists = false;
        for (int j = 0; j < a.count; j++) if (a.files[j] == b.files[i]) exists = true;
        if (!exists) res.addFile(b.files[i]);
    }
    return res;
}

Directory operator*(const Directory& a, const Directory& b) {
    Directory res("Intersection", a.maxSize);
    for (int i = 0; i < a.count; i++) {
        for (int j = 0; j < b.count; j++) if (a.files[i] == b.files[j]) res.addFile(a.files[i]);
    }
    return res;
}

Directory::operator string() const {
    return "Dir: " + parentName + " (" + to_string(count) + " files)";
}

ostream& operator << (ostream& out, const Directory& d) {
    out << string(d) << endl;
    for (int i = 0; i < d.count; i++) out << "  - " << d.files[i] << endl;
    return out;
}

Group::Group(const Directory& dir, long minSize) {
    Directory& d = const_cast<Directory&>(dir);
    for (int i = 0; i < d.size(); i++) {
        if (d[i].getSize() >= minSize) selection.push_back(d[i]);
    }
}

void Group::show() const {
    cout << "Group (Size >= limit):\n";
    for (const auto& f : selection) cout << "  " << string(f) << endl;
}