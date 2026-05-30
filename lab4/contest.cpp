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

    std::vector<int> find(std::string& pattern){
    auto cur = root;
    int i = 0;
    while (i<pattern.size()){
        auto it = cur->children.find(pattern[i]);
        if (it == cur->children.end()){return {};} // вхождений в суффиксах нету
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
    void buildSuffixTrie(){
    activeNode = root;
    for (size_t i = 0; i < text.length(); i++) {
        insert(i);
    }
}

private:
    int edgeLength(Node *node) {
    if (node == root) return 0;
    return *(node->end) - (node->start) + 1;
    }

    void insert(int position){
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
            // путешествуем по ребру, если еще не прошли его все
            // начинаем заново (что гооврил макаров в лекции сравниваем только первый символ и длину)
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
                // 3-ий случай ничего не делаем
            }

            // режем наше ребро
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

    void countIndex(Node *node, std::vector<int> &vec) {
    if (node == nullptr) return;
    if (node->suffix_index != -1) {
        vec.push_back(node->suffix_index);
    }
    for (auto const& [key, child] : node->children) {
        countIndex(child, vec);
    }
    }

    void collectNumbers(Node* node, std::vector<int>& vec){
    if (node->suffix_index != -1) {
        if (node->suffix_index < text.length() - 1)
            vec.push_back(node->suffix_index);
    }
    for (auto const& [ch, child] : node->children) {
            collectNumbers(child, vec);
    }
    }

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





int main() {
    std::string t, p;
    if (!(std::cin >> t)) return 0;
    SuffixTrie st(t);
    int count = 1;
    while (std::cin >> p) {
        std::vector<int> pos = st.find(p);
        if (!pos.empty()) {
            std::cout << count << ": ";
            for (int i = 0; i < pos.size(); i++) {
                std::cout << pos[i] + 1 << (i == pos.size() - 1 ? "" : ", ");
            }
            std::cout << std::endl;
        }
        count++;
    }
    return 0;
}