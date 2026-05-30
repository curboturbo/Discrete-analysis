#include "avl.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <memory>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdint>
#ifdef DMALLOC
#include "dmalloc.h"
#endif

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string command;

    TreeNode* root = nullptr;
    AVL avl_tree;
    Preprocessor worker;

    while (std::cin >> command) {
        if (command == "!") {
            std::string action, path;
            if (!(std::cin >> action >> path)) break;

            if (action == "Save") {
                std::ofstream out(path, std::ios::binary);
                if (!out.is_open()) {
                    std::cout << "ERROR: Could not open file for saving\n";
                } else {
                    avl_tree.Serialize(root, out);
                    if (out.fail()) {
                        std::cout << "ERROR: Write failed\n";
                    } else {
                        //std::cout << "OK\n";
                    }
                    out.close();
                }
            } 
            else if (action == "Load") {
                std::ifstream in(path, std::ios::binary);
                if (!in.is_open()) {
                    std::cout << "ERROR: Could not open file\n";
                    continue;
                }

                TreeNode* new_root = nullptr;

                try {
                    new_root = avl_tree.Deserialize(in);
                    if (in.fail()) {
                        throw std::runtime_error("Read error");
                    }
                    avl_tree.Vacuum(root);
                    root = new_root;

                    //std::cout << "OK\n";
                }
                catch (...) {
                    avl_tree.Vacuum(new_root);
                    std::cout << "ERROR: Bad file format\n";
                }

                in.close();
            }
        } 
        else if (command == "+") {
            std::string word;
            unsigned long long number;
            bool flag = false;

            std::cin >> word >> number;
            worker.toLower(word);

            root = avl_tree.Add(root, word, number, flag);

            //if (flag) std::cout << "OK\n";
            //else std::cout << "Exist\n";
        } 
        else if (command == "-") {
            std::string word;
            std::cin >> word;

            worker.toLower(word);

            bool flag = false;
            root = avl_tree.Delete(root, word, flag);

            //if (flag) std::cout << "OK\n";
            //else std::cout << "NoSuchWord\n";
        } 
        else {
            worker.toLower(command);

            TreeNode* res = avl_tree.Find(root, command);

            if (res == nullptr) {
                std::cout << "NoSuchWord\n";
            } else {
                std::cout << "OK: " << res->int_value << "\n";
            }
        }
    }
    avl_tree.Vacuum(root);
    return 0;
}