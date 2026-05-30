#include <iostream>
#include <chrono>
#include "lab1.cpp"
#include <algorithm>

using duration_t = std::chrono::microseconds;
const std::string DURATION_PREFIX = "us";


int main(){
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
    std::cout<< "========================================="<<std::endl;

    std::cout<<"starting self-written bucket sort"<<std::endl;
    // измеряем карманную сортировку
    std::chrono::time_point<std::chrono::system_clock> start_ts = std::chrono::system_clock::now();
    bucket_sort(buckets, n);
    auto end_ts = std::chrono::system_clock::now();
    uint64_t counting_sort_ts = std::chrono::duration_cast<duration_t>( end_ts - start_ts ).count();
    // Измеряем время работы stl сортировки.
    std::cout<<"starting STL sort"<<std::endl;
    start_ts = std::chrono::system_clock::now();
    std::sort(all.begin(), all.end(),
          [](const keyValue& a, const keyValue& b) {
              return a.key < b.key;
          });
    end_ts = std::chrono::system_clock::now();

    uint64_t stl_sort_ts = std::chrono::duration_cast<duration_t>( end_ts - start_ts ).count();
    std::cout << "Bucket sort time: " << counting_sort_ts << DURATION_PREFIX << std::endl;
    std::cout << "STL stable sort time: " << stl_sort_ts << DURATION_PREFIX << std::endl;
    std::cout<< "========================================="<<std::endl;
    delete[] buckets;
    return 0;
}