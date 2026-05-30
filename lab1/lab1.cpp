#include <iostream>
#include <string>
#include <cmath>


struct keyValue {
    double key;
    std::string value;
    std::string key_str;
    keyValue(double k, std::string ks, std::string v) :key(k), key_str(std::move(ks)), value(std::move(v)) {}
    keyValue() = default;
};


template <typename T>
class Array{
private:
    T* data;
    int capacity;
    size_t size;
public:

    Array() : capacity(1), size(0) {
        data = new T[capacity];
    }

    ~Array(){delete[] data;}

    void push_back(T value) {
        if (size == capacity) {
            capacity *= 2;
            T* new_data = new T[capacity];
            for (size_t i = 0; i < size; i++) {
                new_data[i]=data[i];
            }
            delete[] data;
            data=new_data;
        }
        data[size]=value;
        size++;
    }

    size_t get_size(){
        return size;
    }

    void show() {
        for (size_t i = 0; i < size; i++) {
            std::cout << data[i] << std::endl;
        }
    }

    T& operator[](int index) {
    return data[index];
    }

    T* begin() {return data;}
    T* end() {return data + size;}
};



void insert_sort(Array<keyValue>& element){
    for (int i=1;i<element.get_size();i++){
        int j = i-1;
        keyValue temporary = element[i];
        while (j>=0 && element[j].key > temporary.key){
            element[j+1]=element[j];
            j-=1;
        }
        element[j+1] = temporary;
    }
}

void bucket_sort(Array<keyValue>* buckets, int bucket_count) {
    for (int i = 0; i < bucket_count; i++) {
        if (buckets[i].get_size() > 1)
            insert_sort(buckets[i]);
    }
}

void main_simulation(){
    Array<keyValue>* array = new Array<keyValue>[201];
    std::string value;
    float number;
    std::string key_str;
    while (std::cin >> key_str >> value) {
        double number = std::stod(key_str);
        int index = static_cast<int>(number+100.0);
        if (index < 0) index = 0;
        if (index > 200) index = 200;
        keyValue current(number, key_str, std::move(value));
        array[index].push_back(current);
    }
    bucket_sort(array,1);
    delete[] array;
}


int main_simulation_real() {
    Array<keyValue> all;
    std::string key_str, value;
    while (std::cin >> key_str >> value) {
        double number = std::stod(key_str);
        all.push_back(keyValue(number, key_str, value));
    }
    int n=all.get_size();
    if (n==0) return 0;
    Array<keyValue>* buckets = new Array<keyValue>[n];
    for (int i = 0; i < n; i++) {
        double number = all[i].key;
        int index = static_cast<int>((number+100.0)/200.0*n);
        if (index >= n) index=n-1;
        buckets[index].push_back(all[i]);
    }
    bucket_sort(buckets, n);
    for (int i = 0; i < n; i++){
        for (int j = 0; j < buckets[i].get_size(); j++){
            std::cout << buckets[i][j].key_str <<"\t"<< buckets[i][j].value <<"\n";
        }
    }
    delete[] buckets;
    return 0;
}