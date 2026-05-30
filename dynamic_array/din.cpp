#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "din.h"
#include <memory>


static bool initialized = false;
void initRandom()
{
    if (!initialized)
    {
        srand(static_cast<unsigned int>(time(0)));
        initialized = true;
    }
}

DynArray::DynArray()
{
    initRandom();
    size = 5;
    arr = new int[size];
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 201 - 100;
}

DynArray::DynArray(int n)
{
    initRandom();
    size = (n > 0) ? n : 5;
    arr = new int[size];
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 201 - 100;
}

DynArray::DynArray(const DynArray& other)
{
    size = other.size;
    arr = new int[size];
    for (int i = 0; i < size; i++)
        arr[i] = other.arr[i];
}

DynArray::~DynArray()
{
    delete[] arr;
    arr = nullptr;
}

DynArray& DynArray::operator=(const DynArray& other){
    if (this != std::addressof(other)){
        delete[] arr;
        size = other.size;
        arr = new int[size];
        for (int i = 0; i < size; i++)
            arr[i] = other.arr[i];
    }
    return *this;
}

void DynArray::printAuthor() const
{
    std::cout << "Автор программы: Студент группы XXX" << std::endl;
}

void DynArray::print() const
{
    std::cout << "Array (" << size << " elements): ";
    for (int i = 0; i < size; i++)
        std::cout << arr[i] << " ";
    std::cout << std::endl;
}

int DynArray::getMin() const
{
    if (size == 0) return 0;
    int min = arr[0];
    for (int i = 1; i < size; i++)
        if (arr[i] < min) min = arr[i];
    return min;
}

DynArray DynArray::operator^(int power) const
{
    DynArray result(*this);
    for (int i = 0; i < size; i++)
    {
        if (arr[i] % 2 != 0) 
        {
            result.arr[i] = static_cast<int>(pow(arr[i], power));
        }
    }
    return result;
}

DynArray operator&(const DynArray& a)
{
    int count = 0;
    for (int i = 0; i < a.size; i++)
        if (a.arr[i] >= 0) count++;

    DynArray result(count);
    int j = 0;
    for (int i = 0; i < a.size; i++)
    {
        if (a.arr[i] >= 0)
            result.arr[j++] = a.arr[i];
    }
    return result;
}

bool operator>(const DynArray& a1, const DynArray& a2)
{
    return a1.getMin() > a2.getMin();
}

void saveToFile(const DynArray& a, const std::string& filename)
{
    std::ofstream fout(filename);
    if (!fout)
    {
        std::cout << "Error: cannot open file " << filename << std::endl;
        return;
    }
    for (int i = 0; i < a.getSize(); i++)
        fout << a.getElement(i) << " ";
    fout.close();
    std::cout << "Array saved to file: " << filename << std::endl;
}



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