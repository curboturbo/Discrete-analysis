#include <iostream>
#include <string>

class DynArray
{
private:
    int* arr;
    int size;
public:
    DynArray();
    DynArray(int n);
    DynArray(const DynArray& other);
    ~DynArray();

    DynArray& operator = (const DynArray& other);

    void printAuthor() const;
    void print() const;

    int getSize() const { return size; }
    int getElement(int index) const { return (index >= 0 && index < size) ? arr[index] : 0; }
    int getMin() const;

    DynArray operator^(int power) const;

    friend DynArray operator&(const DynArray& a);
};

bool operator>(const DynArray& a1, const DynArray& a2);

void saveToFile(const DynArray& a, const std::string& filename);