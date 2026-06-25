#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
#include<sstream>
using namespace std;
struct BSTNode{
    string name;
    int freq;
    BSTNode* parent;
    BSTNode* left;
    BSTNode* right;
    BSTNode(string a, int c){
        name = a;
        freq = c;
        left=right=parent=nullptr;
    }
};
class BST{
    public:
    BSTNode* root;
    vector<string> req_path;
    BST(){
        req_path = {};
        root = nullptr;
    }
    BSTNode* search(BSTNode* a, BSTNode* root){
        BSTNode* curr = root;
        while(curr!=nullptr){
            if(curr->name==a->name){
                return curr;
            }
            else if(curr->freq>a->freq){
                curr = curr->left;
            }
            else if(curr->freq<a->freq){
                curr = curr->left;
            }
            else{
                if(curr->name<a->name){
                    curr = curr->left;
                }
                else{
                    curr = curr->right;
                }
            }
        }
        return nullptr;
    }
    void insert(BSTNode* a){
        BSTNode* curr = root;
        BSTNode* Par = nullptr;
        if(root==nullptr){
            root = a;
            return;
        }
        while(curr!=nullptr){
            Par = curr;
            if(curr->freq>a->freq) {
                curr = curr->left;
            }
            else if(curr->freq<a->freq){
                curr = curr->right;
            }
            else{
                if(curr->name<a->name){
                    curr = curr->left;
                }
                else{
                    curr = curr->right;
                }
            }
        }
        curr = a;
        curr->parent = Par;
        if(a->freq < Par->freq || (a->freq==Par->freq && a->name>Par->name)){
            Par->left = curr;
        } 
        else if(a->freq > Par->freq || (a->freq==Par->freq && a->name<Par->name)){
            Par->right = curr;
        }
        
    }
    void inorder(BSTNode* root){
        if(root==nullptr) return;
        inorder(root->right);
        req_path.push_back(root->name);
        inorder(root->left);
    }
};