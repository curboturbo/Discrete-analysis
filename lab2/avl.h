#ifndef AVL_H
#define AVL_H

#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

class TreeNode {
public:
    std::string val;
    unsigned long long int_value;
    int height;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(""), int_value(0), height(1), left(nullptr), right(nullptr) {}
    
    TreeNode(std::string x, unsigned long long int_val) 
        : val(std::move(x)), int_value(int_val), height(1), left(nullptr), right(nullptr) {}

    ~TreeNode() {
    }
};


class AVL {
private:
    TreeNode *root;
public:
    AVL() : root(nullptr) {}
    ~AVL() {
        Vacuum(root);
        root = nullptr;
    }

    TreeNode* Add(TreeNode* node, const std::string& key, unsigned long long int_value, bool& flag);
    TreeNode* Delete(TreeNode* node, const std::string& key, bool& flag);
    TreeNode* Find(TreeNode* node, const std::string& key);

    void PrintTree(TreeNode* node, int space = 0, int indent = 4);

    void Serialize(TreeNode* node, std::ofstream& outChannel);
    TreeNode* Deserialize(std::ifstream& inChannel);

    void SetHeight(TreeNode *node);
    int GetHeight(TreeNode* node);
    int TakeBalance(TreeNode* node);

    TreeNode* RightRotate(TreeNode *node);
    TreeNode* LeftRotate(TreeNode *node);
    
    void Vacuum(TreeNode* node);
};

class Preprocessor {
public:
    void toLower(std::string& s);
    Preprocessor() {}
    ~Preprocessor() {}
};

#endif