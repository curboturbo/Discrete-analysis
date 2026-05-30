#include <iostream>
#include "din.cpp"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "=== Тестирование класса DynArray (Вариант 25) ===" << endl << endl;

    DynArray temp;
    temp.printAuthor();
    cout << endl;

    cout << "1. Конструктор по умолчанию (A):" << endl;
    DynArray* A = new DynArray();
    A->print();

    cout << "\n2. Конструктор с параметром (B = 8):" << endl;
    DynArray B(8);
    B.print();

    cout << "\n3. Конструктор копирования (C = B):" << endl;
    DynArray C(B);
    C.print();

    cout << "\n4. Оператор присваивания (D = C):" << endl;
    DynArray D(5);
    cout << "D до присваивания: ";
    D.print();
    D = C;
    cout << "D после присваивания: ";
    D.print();

    cout << "\n5. ОПЕРАЦИЯ ^ (возведение нечётных элементов в квадрат):" << endl;
    cout << "Исходный массив B: ";
    B.print();
    DynArray E = B ^ 2;
    cout << "B ^ 2 (нечётные в квадрате): ";
    E.print();

    cout << "\n6. ОПЕРАЦИЯ & (выделение неотрицательных элементов):" << endl;
    cout << "Исходный массив B: ";
    B.print();
    DynArray F = &B;
    cout << "&B (только неотрицательные): ";
    F.print();

    cout << "\n7. ОПЕРАЦИЯ > (сравнение по минимальному значению):" << endl;
    cout << "Массив A: ";
    A->print();
    cout << "Минимум в A: " << A->getMin() << endl;
    cout << "Массив B: ";
    B.print();
    cout << "Минимум в B: " << B.getMin() << endl;

    if (*A > B)
        cout << "Результат: A > B (минимум A больше минимума B)" << endl;
    else
        cout << "Результат: A <= B (минимум A не больше минимума B)" << endl;

    cout << "\n8. Запись массива E в файл:" << endl;
    saveToFile(E, "output.txt");

    delete A;

    cout << "\n=== Тестирование завершено ===" << endl;
    return 0;
}