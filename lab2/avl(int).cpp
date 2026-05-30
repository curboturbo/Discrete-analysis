#include <iostream>
#include <vector>
#include <random>
#include <set>
#include <queue>
#include <iomanip>


class TreeNode{
public:
    int val;
    int balance;
    int height;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr),balance(0), height(1){}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right),balance(0),height(1) {}
    ~TreeNode(){}
};


class AVL {

private:
    TreeNode *root;

public:

    AVL(TreeNode *node = nullptr) : root(node) {}




    TreeNode* Delete(TreeNode* node, int key){
        if (node == nullptr){
            return node;
        }
        if (key < node->val){
            node->left = Delete(node->left,key);
        }
        else if (key > node->val){
            node->right = Delete(node->right, key);
        }
        else if (key == node -> val){
            // удаление листа
            if (node->left == nullptr && node->right==nullptr){
                delete node;
                return nullptr;
            }
            //смотрим в правое поддерево
            else if (node->right != nullptr){
                auto rightest = node->right;
                while (rightest->left != nullptr){
                    rightest = rightest->left;
                }
                int swapped_value = rightest->val;
                node->val = swapped_value;
                node->right = Delete(node->right, swapped_value);
            }
            else if (node->left != nullptr){
                auto leftest = node->left;
                while (leftest->right != nullptr){
                    leftest = leftest->right;
                }
                int swapped_value = leftest->val;
                node->val = swapped_value;
                node->left = Delete(node->left, swapped_value);
                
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

    TreeNode* Find(TreeNode* node, int key){
        if (node == nullptr){return node;}
        if (key == node->val){return node;}
        else if (key > node->val){return Find(node->right,key);}
        else if(key < node->val){return Find(node->left, key);}
    }

    TreeNode* Add(TreeNode* node, int key){
        if (node == nullptr) {return new TreeNode(key);}

        if (key > node->val){
            node->right = Add(node->right,key);
        }
        if (key < node->val){
            node->left = Add(node->left, key);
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
};

int main(){
    TreeNode* root = nullptr;
    AVL avl_tree;
    for (int i =0;i<11;i++){
        root = avl_tree.Add(root,i);
    }
    while (true){
        int num;
        std::cin >> num;
        root = avl_tree.Delete(root,num);
        std::cout<< "================= Дерево удалило вершину ====================="<<std::endl;
        avl_tree.PrintTree(root);
    }
    return 1;
}




