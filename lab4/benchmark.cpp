#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <cctype>
#include "suffix_tree.h"


void SuffixTrie::buildSuffixTrie(){
    activeNode = root;
    for (size_t i = 0; i < text.length(); i++) {
        insert(i);
    }
}

int SuffixTrie::edgeLength(Node *node) {
    if (node == root) return 0;
    return *(node->end) - (node->start) + 1;
}

void SuffixTrie::insert(int position){
    *endInf = *endInf+1;
    lastCreatedInternalNode = nullptr;
    remain += 1;
    while (remain > 0){

        if (activeLength == 0){
            activeEdge = position;
        }
        auto it = activeNode->children.find(text[activeEdge]);
        if (it == activeNode->children.end()) {
            activeNode->children[text[activeEdge]] = new Node(root, position, endInf, position - remain + 1);
            if (lastCreatedInternalNode != nullptr) {
                lastCreatedInternalNode->suffix_link = activeNode;
                lastCreatedInternalNode = nullptr;
            }
        }else{
            Node* next = it->second;
            int length = edgeLength(next);
            if (activeLength >= length){
                activeEdge += length;
                activeLength-=length;
                activeNode = next;
                continue;
            }
            if (text[next->start+activeLength] == text[position]){
                if (lastCreatedInternalNode != nullptr && activeNode != root){
                    lastCreatedInternalNode->suffix_link = activeNode;
                    lastCreatedInternalNode = nullptr;
                }
                activeLength+=1;
                break;
            }
            int *split = new int(next->start + activeLength-1);
            Node *splitNode = new Node(root, next->start, split);
            activeNode->children[text[activeEdge]] = splitNode;

            splitNode->children[text[position]] = new Node(root, position, endInf, position - remain + 1);
            next->start += activeLength;
            splitNode->children[text[next->start]] = next;

            if (lastCreatedInternalNode != nullptr){
                lastCreatedInternalNode->suffix_link = splitNode;
            }
            lastCreatedInternalNode = splitNode;
        }
        remain-=1;
        if (activeNode == root && activeLength > 0){
            activeLength-=1;
            activeEdge = position-remain+1;
        }else if (activeNode != root){
            activeNode = activeNode->suffix_link;
        }
    }
}

void SuffixTrie::countIndex(Node *node, std::vector<int> &vec) {
    if (node == nullptr) return;
    if (node->suffix_index != -1) {
        vec.push_back(node->suffix_index);
    }
    for (auto const& [key, child] : node->children) {
        countIndex(child, vec);
    }
}

void SuffixTrie::collectNumbers(Node* node, std::vector<int>& vec){
    if (node->suffix_index != -1) {
        if (node->suffix_index < text.length() - 1)
            vec.push_back(node->suffix_index);
    }
    for (auto const& [ch, child] : node->children) {
            collectNumbers(child, vec);
    }
}

std::vector<int>SuffixTrie::find(std::string& pattern){
    auto cur = root;
    int i = 0;
    while (i<pattern.size()){
        auto it = cur->children.find(pattern[i]);
        if (it == cur->children.end()){return {};}
        Node* next = it->second;
        int j = next->start;
        int len = edgeLength(next);
        for (int k = 0; k < len && i < pattern.size(); k++, i++, j++) {
                if (text[j] != pattern[i]) return {};
            }
        cur = next;
    }
    std::vector<int> positions;
    collectNumbers(cur, positions);
    std::sort(positions.begin(), positions.end());
    return positions;
}

using duration_t = std::chrono::microseconds;
const std::string DURATION_PREFIX = "us";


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


std::vector<int>SuffixTrie::find_first(std::string& pattern){
    auto cur = root;
    int i = 0;
    while (i<pattern.size()){
        auto it = cur->children.find(pattern[i]);
        if (it == cur->children.end()){return {};}
        Node* next = it->second;
        int j = next->start;
        int len = edgeLength(next);
        for (int k = 0; k < len && i < pattern.size(); k++, i++, j++) {
                if (text[j] != pattern[i]) return {};
            }
        cur = next;
    }
    std::vector<int> positions;
    return positions;
}



int main() {
    std::string pattern, text;
    std::cin >> pattern;
    std::cin >> text;

    std::cout << "Pattern: '" << pattern << "' (len=" << pattern.size() << ")\n";
    std::cout << "Text length: " << text.size() << "\n";
    std::cout << "=========================================\n";
    
    volatile size_t total_count = 0; 

    // посик через суффиксный массив
    auto trie_start = std::chrono::high_resolution_clock::now();
    SuffixTrie st(text);
    std::vector<int> ans = st.find_first(pattern);
    if (ans.size() != 0){
        std::cout<<"Вхождение были найдены\n";

    }

    auto trie_end = std::chrono::high_resolution_clock::now();
    uint64_t trie_time = std::chrono::duration_cast<duration_t>(trie_end - trie_start).count();
    

    
    // ===== Наивный поиск =====
    auto naive_start = std::chrono::high_resolution_clock::now();
    auto positions = NaiveSearch(text, pattern);
    auto naive_end = std::chrono::high_resolution_clock::now();
    uint64_t naive_time = std::chrono::duration_cast<duration_t>(naive_end - naive_start).count();


    auto std_start = std::chrono::high_resolution_clock::now();
    auto it = std::search(text.begin(), text.end(), pattern.begin(), pattern.end());
    auto std_end = std::chrono::high_resolution_clock::now();
    uint64_t std_time = std::chrono::duration_cast<duration_t>(std_end - std_start).count();

    std::cout << "=========================================\n";
    std::cout << "Suffix Trie:            " << trie_time << " " << DURATION_PREFIX << "\n";
    std::cout << "Brute-force (naive):   " << naive_time << " " << DURATION_PREFIX << "\n";
    std::cout << "std::search():   " << std_time << " " << DURATION_PREFIX << "\n";
    std::cout << "=========================================\n";

    return 0;
}