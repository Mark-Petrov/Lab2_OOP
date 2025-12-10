#include <iostream>
#include "BitString.h"

using namespace std;

int main() {
    try {
        cout << "Тесты конструктора" << endl;

        BitString bs1;
        cout << "Пустая строка: " << bs1.toString() << endl;
        
        BitString bs2(5, 1);
        cout << "5 единиц: " << bs2.toString() << endl;
        
        BitString bs3({1, 0, 1, 0, 1});
        cout << "Из листа: " << bs3.toString() << endl;
        
        BitString bs4("11001");
        cout << "Из строки: " << bs4.toString() << endl;
        
        cout << "\nТест копий" << endl;
        BitString bs5 = bs4;
        cout << "Скопировано: " << bs5.toString() << endl;
        
        cout << "\nТесты операций" << endl;
        BitString a("1010");
        BitString b("1100");
        
        cout << "a: " << a.toString() << endl;
        cout << "b: " << b.toString() << endl;
        
        BitString andResult = a.logicalAnd(b);
        cout << "a AND b: " << andResult.toString() << endl;
        
        BitString orResult = a.logicalOr(b);
        cout << "a OR b: " << orResult.toString() << endl;
        
        BitString xorResult = a.logicalXor(b);
        cout << "a XOR b: " << xorResult.toString() << endl;
        
        BitString notResult = a.logicalNot();
        cout << "NOT a: " << notResult.toString() << endl;
        
        cout << "\nТесты исключений" << endl;
        try {
            BitString invalid({1, 2, 3});  // невалидный бит
        } catch (const std::exception& e) {
            cout << "Исключение: " << e.what() << endl;
        }
        
        try {
            BitString diff1("101");
            BitString diff2("1010");
            diff1.logicalAnd(diff2);  // разные размеры
        } catch (const std::exception& e) {
            cout << "Исключение: " << e.what() << endl;
        }
        
    } catch (const std::exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}