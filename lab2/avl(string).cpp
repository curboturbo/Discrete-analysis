#include <iostream>
#include <iomanip>
#include <fstream>


class TreeNode{
public:
    std::string val;
    unsigned long long int_value;
    int balance;
    int height;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(std::string x, unsigned long long int_value) : val(x), left(nullptr), right(nullptr),balance(0), height(1), int_value(int_value){}
    TreeNode(std::string x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right),balance(0),height(1),int_value(0) {}
    ~TreeNode(){}
};


class AVL {

private:
    TreeNode *root;

public:

    AVL(TreeNode *node = nullptr) : root(node) {}

    TreeNode* Delete(TreeNode* node, std::string key, bool& flag){
        if (node == nullptr){
            return node;
        }
        if (key < node->val){
            node->left = Delete(node->left,key,flag);
        }
        else if (key > node->val){
            node->right = Delete(node->right, key,flag);
        }
        else if (key == node -> val){
            // удаление листа
            if (node->left == nullptr && node->right==nullptr){
                flag = true;
                delete node;
                return nullptr;
            }
            //смотрим в правое поддерево
            else if (node->right != nullptr){
                auto rightest = node->right;
                while (rightest->left != nullptr){
                    rightest = rightest->left;
                }
                std::string swapped_value = rightest->val;
                unsigned long long swapped_int = rightest->int_value;
                node->val = swapped_value;
                node->int_value = swapped_int;
                node->right = Delete(node->right, swapped_value,flag);
            }
            //смотрим в левое если правого нет
            else if (node->left != nullptr){
                auto leftest = node->left;
                while (leftest->right != nullptr){
                    leftest = leftest->right;
                }
                std::string swapped_value = leftest->val;
                unsigned long long swapped_int = leftest->int_value;
                node->val = swapped_value;
                node->int_value = swapped_int;
                node->left = Delete(node->left, swapped_value, flag);
                
            }
        }

        SetHeight(node);

        int newBalance = TakeBalance(node);
        if (newBalance == -2){
            if (TakeBalance(node->right)<=0){return LeftRotate(node);}
            else{
                node->right = RightRotate(node->right);
                return LeftRotate(node);
            }
            
        }
        if (newBalance == 2){
            if (TakeBalance(node->left)>=0){return RightRotate(node);}
            else{
                node->left = LeftRotate(node->left);
                return RightRotate(node);
            }
        }
        return node;
    }

    TreeNode* Find(TreeNode* node, std::string key){
        if (node == nullptr){return node;}
        if (key == node->val){return node;}
        else if (key > node->val){return Find(node->right,key);}
        return Find(node->left, key);
    }

    TreeNode* Add(TreeNode* node, std::string key, unsigned long long int_value, bool& flag){
        if (node == nullptr) {
            flag = true;
            return new TreeNode(key, int_value);
        }
        if (key > node->val){
            node->right = Add(node->right,key, int_value,flag);
        }
        if (key < node->val){
            node->left = Add(node->left, key, int_value,flag);
        }
        if (key == node->val){
            return node;
        }

        SetHeight(node);

        int newBalance = TakeBalance(node);
        if (newBalance == -2){
            if (TakeBalance(node->right)<=0){return LeftRotate(node);}
            else{
                node->right = RightRotate(node->right);
                return LeftRotate(node);
            }
            
        }
        if (newBalance == 2){
            if (TakeBalance(node->left)>=0){return RightRotate(node);}
            else{
                node->left = LeftRotate(node->left);
                return RightRotate(node);
            }
        }
        return node;
    }

    int GetHeight(TreeNode* node){
        return node ? node->height : 0;
    }

    int TakeBalance(TreeNode* node) {
        return node ? GetHeight(node->left) - GetHeight(node->right) : 0;
    }

    void SetHeight(TreeNode *node){
        if (node == nullptr){return;}
        int leftHeight,rightHeight;
        if (node->left!= nullptr){
            leftHeight = node->left->height;
        }else{leftHeight = 0;}

        if (node->right!= nullptr){
            rightHeight = node->right->height;
        }else{rightHeight = 0;}
        node->height = 1 + std::max(leftHeight, rightHeight);
    }


    TreeNode* RightRotate(TreeNode *node){
        auto x = node->left;
        auto beta = x ->right;
        x ->right = node;
        node->left =beta;
        SetHeight(node);
        SetHeight(x);
        return x;

    }

    TreeNode* LeftRotate(TreeNode *node){
        auto y = node->right;
        auto beta = y->left;
        y->left = node;
        node->right = beta;
        SetHeight(node);
        SetHeight(y);
        return y;
    }


    void PrintTree(TreeNode* root, int space = 0, int indent = 4) {
        if (!root) return;
        space += indent;
        PrintTree(root->right, space);
        std::cout << std::endl;
        for (int i = indent; i < space; i++) std::cout << " ";
        std::cout << root->val << "(" << TakeBalance(root) << ")" << std::endl;
        PrintTree(root->left, space);
    }


    void Vacuum(TreeNode* root){
        if (root == nullptr){return;}
        Vacuum(root->left);
        Vacuum(root->right);
        delete root;
        root = nullptr;
    }

    void Serialize(TreeNode* node, std::ofstream& outChannel){
        bool hasNode = (node!= nullptr);
        outChannel.write(reinterpret_cast<const char*>(&hasNode),sizeof(hasNode));
        if (!hasNode){
            return;
        }

        size_t len = node->val.size();
        outChannel.write(reinterpret_cast<const char*>(&len),sizeof(len));
        if (len > 0 ){outChannel.write(node->val.data(), len);}
        outChannel.write(reinterpret_cast<const char*>(&node->int_value), sizeof(node->int_value));
        outChannel.write(reinterpret_cast<const char*>(&node->height), sizeof(node->height));

        Serialize(node->left,outChannel);
        Serialize(node->right, outChannel);
    }

    TreeNode* Deserialize(std::ifstream& inChannel) {
        bool hasNode;
        if (!inChannel.read(reinterpret_cast<char*>(&hasNode), sizeof(hasNode))){
            return nullptr; 
        }
        if (!hasNode) {
            return nullptr;
        }
        size_t len;
        inChannel.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string key(len, '\0');
        if (len > 0) {
            inChannel.read(&key[0], len);
        }
        unsigned long long int_value;
        inChannel.read(reinterpret_cast<char*>(&int_value), sizeof(int_value));

        int height;
        inChannel.read(reinterpret_cast<char*>(&height), sizeof(height));

        TreeNode* node = new TreeNode(key, int_value);
        node->height = height;

        node->left = Deserialize(inChannel);
        node->right = Deserialize(inChannel);

        return node;
    }

};

class Preprocessor{
public:
    void toLower(std::string& s){
        for (int i=0; i < s.length(); i++) {
            s[i] = std::tolower(s[i]);
        }
    }
    Preprocessor() {}
    ~Preprocessor(){}
};


