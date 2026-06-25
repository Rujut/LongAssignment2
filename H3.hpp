#include<iostream>
using namespace std;
struct post{
    public:
    string message;
    time_t cretxn;
    post *parent,*left,*right;
    int height;
    post(string s){
        message = s;
        height = 0;
        cretxn = time(nullptr);
        parent = left = right = nullptr;
    } 
};
class AVL{
    public:
    post* root;
    vector<string> totalposts;
    AVL(){
        totalposts = {};
        root = nullptr;
    }
    post* rightRotate(post* y) {
        post* x = y->left;
        post* T2 = x->right;
        x->right = y;
        y->left = T2;
        x->parent = y->parent;
        y->parent = x;
        if (T2 != nullptr)
            T2->parent = y;
        if (x->parent != nullptr) {
            if (x->parent->left == y)
                x->parent->left = x;
            else
                x->parent->right = x;
        } else {
            root = x;
        }
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        return x;
    }
    post* leftRotate(post* y) {
        post* x = y->right;
        post* T2 = x->left;
        x->left = y;
        y->right = T2;
        x->parent = y->parent;
        y->parent = x;
        if (T2 != nullptr)
            T2->parent = y;
        if (x->parent != nullptr) {
            if (x->parent->left == y)
                x->parent->left = x;
            else
                x->parent->right = x;
        } else {
            root = x;
        }
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        return x;
    }
    int getHeight(post* node) {
        return node ? node->height : -1;
    }
    void addpost(string content){
        post* newpost = new post(content);
        if(root == nullptr){
            root = newpost;
            return;
        }
        post* curr = root;
        while(curr!=nullptr){
            if(curr->cretxn>newpost->cretxn){
                if(curr->left) curr = curr->left;
                else{
                    curr->left = newpost;
                    curr->left->parent = curr;
                    post* temp = curr;
                    while(temp!=nullptr){
                        temp->height = 1 + max(getHeight(temp->left), getHeight(temp->right));
                        temp = temp->parent;
                    }
                    break;
                }
            }
            else{
                if(curr->right) curr = curr->right;
                else{
                    curr->right = newpost;
                    curr->right->parent = curr;
                    post* temp = curr;
                    while(temp!=nullptr){
                        temp->height = 1 + max(getHeight(temp->left), getHeight(temp->right));
                        temp = temp->parent;
                    }
                    break;
                }
            }
        }
        if(curr->parent){ 
            curr = curr->parent;
            if(getHeight(curr->left)-getHeight(curr->right)==2){
                post* leftnode = curr->left;
                if(getHeight(leftnode->left)-getHeight(leftnode->right)<=1){
                    curr = rightRotate(curr);
                }
                else{
                    leftnode = leftRotate(leftnode);
                    curr = rightRotate(curr);
                }
            }
            else if(getHeight(curr->left)-getHeight(curr->right)==-2){
                post* rightnode = curr->right;
                if(getHeight(rightnode->left)-getHeight(rightnode->right)<=1){
                    curr = leftRotate(curr);
                }
                else{
                    rightnode = rightRotate(rightnode);
                    curr = leftRotate(curr);
                }
            }
        }
    }
    void allposts(post* root){
        if(root==nullptr){
            return;
        }
        allposts(root->left);
        totalposts.push_back(root->message);
        allposts(root->right);
    }
};
struct user{
    public:
    string key;
    AVL avl;
    post* value;
    user* next;
    user(string k, string x){
        avl.addpost(x);
        value = avl.root;
        key = k;
        next = nullptr;
    }
};
class HashMap2 : public AVL
{
    public:
    user* arr[100];
    HashMap2(){
        for(int i=0;i<100;i++){
            arr[i] = nullptr;
        }
    }
    int hashcode(const string& a){
        int t = 0;
        for (unsigned char c:a){
            t=((t*31)%100+c)%100;
        }
        return t;
    }

    void insert(string a, string b){
        int idx = hashcode(a);
        user* curr = arr[idx];
        while(curr){
            if(curr->key==a){
                curr->avl.addpost(b);
                curr->value = curr->avl.root;
                return;
            }
            curr = curr->next;
        }
        user* newentry = new user(a,b);
        newentry->next = arr[idx];
        arr[idx] = newentry;
    }
    post* getvalue(string a){
        int idx = hashcode(a);
        user* curr = arr[idx];
        while(curr){
            if(curr->key==a){
                return curr->value;
            }
            curr = curr->next;
        }
        return nullptr;
    }
};