#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>


class Node {
public:
    friend class SuffixTrie; // нарушаем инкапсуляицию у SuffixTrie
    Node(Node* link, int start, int* end, int ind) 
        : suffix_link(link), start(start), end(end), suffix_index(ind) {}

    Node(Node* link, int start, int* end) 
        : Node(link, start, end, -1) {}

private:
    std::map<char, Node*> children;
    Node *suffix_link;
    int start;
    int *end;
    int suffix_index; // индекс для суффикса (позиция)
};




class SuffixTrie {
public:
    SuffixTrie(std::string& inputText){
        text = inputText + sentinel;
        root = new Node(nullptr, -1, new int(-1));
        activeNode = root;
        buildSuffixTrie();
    }

    std::vector<int> find(std::string& pattern);
    std::vector<int> find_first(std::string& pattern);
    void buildSuffixTrie();

private:
    void insert(int pos);
    int edgeLength(Node *node);
    void countIndex(Node *node, std::vector<int> &vec);
    void collectNumbers(Node* node, std::vector<int>& vec);

    Node *root;
    std::string text;
    char sentinel = '$';
    Node *lastCreatedInternalNode = nullptr; // наша внтурення нода

    Node *activeNode;
    int activeEdge = -1; // индекс символа задающей движение
    int activeLength = 0;
    
    int remain = 0; // сколько суффкисов должны вставить
    int* endInf = new int(-1);
};