#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <cctype>



using duration_t = std::chrono::microseconds;
const std::string DURATION_PREFIX = "us";

// Z-функция
std::vector<int> BuildZ(const std::string& s) {
    int n = s.size();
    std::vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i <= r) {
            z[i] = std::min(r - i + 1, z[i - l]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

// Поиск всех вхождений через Z
std::vector<size_t> SearchZ(const std::string& text, const std::string& pattern) {
    std::vector<size_t> positions;
    if (pattern.empty()) return positions;
    
    std::string combined = pattern + "$" + text;
    std::vector<int> z = BuildZ(combined);
    size_t offset = pattern.size() + 1;
    
    for (size_t i = offset; i < z.size(); i++) {
        if (z[i] == static_cast<int>(pattern.size())) {
            positions.push_back(i - offset);
        }
    }
    return positions;
}

// Первое вхождение через std::search
std::vector<size_t> SearchFirst(const std::string& text, const std::string& pattern) {
    std::vector<size_t> positions;
    auto it = std::search(text.begin(), text.end(), 
                          pattern.begin(), pattern.end());
    if (it != text.end()) {
        positions.push_back(std::distance(text.begin(), it));
    }
    return positions;
}

// Все вхождения через std::search
std::vector<size_t> SearchAll(const std::string& text, const std::string& pattern) {
    std::vector<size_t> positions;
    if (pattern.empty()) return positions;
    
    auto it = text.begin();
    while (it != text.end()) {
        auto result = std::search(it, text.end(), 
                                  pattern.begin(), pattern.end());
        if (result == text.end()) break;
        positions.push_back(std::distance(text.begin(), result));
        it = result + 1;
    }
    return positions;
}

// Наивный поиск
std::vector<size_t> NaiveSearch(const std::string& text, const std::string& pattern) {
    std::vector<size_t> positions;
    if (pattern.empty() || text.size() < pattern.size()) return positions;
    
    for (size_t i = 0; i <= text.size() - pattern.size(); i++) {
        bool found = true;
        for (size_t j = 0; j < pattern.size(); j++) {
            if (text[i + j] != pattern[j]) {
                found = false;
                break;
            }
        }
        if (found) positions.push_back(i);
    }
    return positions;
}

void ToLower(std::string& s) {
    for (char& c : s) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
}
void CleanString(std::string& s) {
    // Удаляем символы \r, \n и пробелы с конца строки
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) {
        s.pop_back();
    }
}


int main() {
    std::string pattern, text;

    // 1. Считываем паттерн
    if (!std::getline(std::cin, pattern)) return 0;
    CleanString(pattern); // Удаляем \r и пробелы на конце
    ToLower(pattern);    // Приводим к нижнему регистру для поиска

    // 2. Считываем текст
    if (!std::getline(std::cin, text)) return 0;
    CleanString(text);    // Удаляем \r и пробелы на конце
    ToLower(text);       // Приводим к нижнему регистру

    // Если ввод пустой, выходим
    if (pattern.empty() || text.empty()) {
        std::cout << "Error: Empty pattern or text." << std::endl;
        return 0;
    }

    std::cout << "Pattern: '" << pattern << "' (len=" << pattern.size() << ")\n";
    std::cout << "Text length: " << text.size() << "\n";
    std::cout << "=========================================\n";
    
    // Количество повторений для точности замеров
    const int ITERATIONS = 100;
    volatile size_t total_count = 0; 
    
    // ===== Z-function =====
    auto z_start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; i++) {
        auto positions = SearchZ(text, pattern);
        total_count += positions.size();
    }
    auto z_end = std::chrono::high_resolution_clock::now();
    uint64_t z_time = std::chrono::duration_cast<duration_t>(z_end - z_start).count() / ITERATIONS;
    
    // ===== std::search (первое вхождение) =====
    auto first_start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; i++) {
        auto positions = SearchFirst(text, pattern);
        total_count += positions.size();
    }
    auto first_end = std::chrono::high_resolution_clock::now();
    uint64_t first_time = std::chrono::duration_cast<duration_t>(first_end - first_start).count() / ITERATIONS;
    
    // ===== std::search (все вхождения) =====
    auto all_start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; i++) {
        auto positions = SearchAll(text, pattern);
        total_count += positions.size();
    }
    auto all_end = std::chrono::high_resolution_clock::now();
    uint64_t all_time = std::chrono::duration_cast<duration_t>(all_end - all_start).count() / ITERATIONS;
    
    // ===== Наивный поиск =====
    auto naive_start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; i++) {
        auto positions = NaiveSearch(text, pattern);
        total_count += positions.size();
    }
    auto naive_end = std::chrono::high_resolution_clock::now();
    uint64_t naive_time = std::chrono::duration_cast<duration_t>(naive_end - naive_start).count() / ITERATIONS;
    
    // Вывод результатов (берем результат последнего прогона Z-функции)
    auto z_positions = SearchZ(text, pattern);
    std::cout << "Found " << z_positions.size() << " occurrences:\n";
    for (size_t pos : z_positions) {
        std::cout << "  at position " << pos << "\n";
    }
    
    // Вывод времени
    std::cout << "=========================================\n";
    std::cout << "Average time over " << ITERATIONS << " iterations:\n";
    std::cout << "Z-function:            " << z_time << " " << DURATION_PREFIX << "\n";
    std::cout << "std::search (first):   " << first_time << " " << DURATION_PREFIX << "\n";
    std::cout << "std::search (all):     " << all_time << " " << DURATION_PREFIX << "\n";
    std::cout << "Brute-force (naive):   " << naive_time << " " << DURATION_PREFIX << "\n";
    std::cout << "=========================================\n";

    return 0;
}