#include <iostream>
#include <chrono>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include "avl.h"

using duration_t = std::chrono::microseconds;
const std::string DURATION_PREFIX = "us";

struct Action {
    char type;
    std::string key;
    unsigned long long value;
};

int main() {
    std::vector<Action> actions;
    char t;
    std::string k;
    unsigned long long v;
    while (std::cin >> t >> k >> v) {
        actions.push_back({t, k, v});
    }

    if (actions.empty()) return 0;

    std::cout << "=========================================" << std::endl;

    std::map<std::string, unsigned long long> regular_map;
    std::cout << "Starting std::map benchmark..." << std::endl;
    
    auto start_map = std::chrono::system_clock::now();
    for (const auto& a : actions) {
        if (a.type == '+') regular_map[a.key] = a.value;
        else if (a.type == '-') regular_map.erase(a.key);
    }
    auto end_map = std::chrono::system_clock::now();
    
    uint64_t map_ts = std::chrono::duration_cast<duration_t>(end_map - start_map).count();

    std::unordered_map<std::string, unsigned long long> unordered_map;
    std::cout << "Starting std::unordered_map benchmark..." << std::endl;
    
    auto start_unord = std::chrono::system_clock::now();
    for (const auto& a : actions) {
        if (a.type == '+') unordered_map[a.key] = a.value;
        else if (a.type == '-') unordered_map.erase(a.key);
    }
    auto end_unord = std::chrono::system_clock::now();

    auto start_avl = std::chrono::system_clock::now();
    AVL avl_tree;
    TreeNode* root = nullptr;
    auto flag = false;
    for (const auto& a : actions) {
        if (a.type == '+'){
            root = avl_tree.Add(root, a.key, a.value,flag);
        }else{
            root = avl_tree.Delete(root,a.key,flag);
        }
    }
    auto end_avl = std::chrono::system_clock::now();
    uint64_t avl_ts = std::chrono::duration_cast<duration_t>(end_avl-start_avl).count();
    
    uint64_t unord_ts = std::chrono::duration_cast<duration_t>(end_unord - start_unord).count();

    std::cout << "std::map time:           " << map_ts << DURATION_PREFIX << std::endl;
    std::cout << "std::unordered_map time: " << unord_ts << DURATION_PREFIX << std::endl;
    std::cout << "AVL tree map time:       " << avl_ts << DURATION_PREFIX <<std::endl;
    std::cout << "=========================================" << std::endl;

    return 0;
}