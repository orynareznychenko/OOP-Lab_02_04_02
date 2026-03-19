#include <iostream>
#include "Directory.h"

using namespace std;

#pragma pack(push, 1)
struct PackedTest {
    char c;
    long l;
};
#pragma pack(pop)

int main() {
    cout << "Class Directory size: " << sizeof(Directory) << " bytes" << endl;
    cout << "Packed struct size: " << sizeof(PackedTest) << " bytes" << endl << endl;

    Directory d1("Source", 5);
    d1.addFile(FileRecord("main", "cpp", 2000));
    d1.addFile(FileRecord("util", "h", 500));

    Directory d2("Backup", 5);
    d2.addFile(FileRecord("main", "cpp", 2000)); // дублікат для перетину
    d2.addFile(FileRecord("readme", "md", 100));

    cout << "--- Directory 1 ---\n" << d1;
    cout << "--- Directory 2 ---\n" << d2;

    Directory u = d1 + d2;
    cout << "\n--- Union result ---\n" << u;

    cout << "\nTotal Volume of Union: " << u.calculateTotalVolume() << " bytes" << endl;

    // Перевірка індексування та унарної операції
    cout << "\nTesting ++ on first file in d1:" << endl;
    cout << "Before: " << d1[0] << endl;
    d1[0]++;
    cout << "After:  " << d1[0] << endl;

    return 0;
}