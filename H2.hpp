#include "H1.hpp"
struct Entry{
    public:
    string key;
    int value;
    Entry* next;
    Entry(string k, int v){
        key = k;
        value = v;
        next = nullptr;
    }
};
class HashMap1{
    public:
    Entry* arr[100];
    HashMap1(){
        for(int i=0;i<100;i++){
            arr[i] = nullptr;
        }
    }
    int hashcode(const string& a){
        int t = 0;
        for (unsigned char c : a) {
            t = ((t*31)%100+c)%100;
        }
        return t;
    }

    void insert(string a, int b){
        int idx = hashcode(a);
        Entry* curr = arr[idx];
        while(curr){
            if(curr->key==a){
                curr->value = b;
                return;
            }
            curr = curr->next;
        }
        Entry* newentry = new Entry(a,b);
        newentry->next = arr[idx];
        arr[idx] = newentry;
    }
    void erase(string a){
        int idx = hashcode(a);
        Entry* curr = arr[idx];
        if(curr){
            if(curr->key==a){
                arr[idx]=curr->next;
                delete curr;
                return;
            }
            else if(curr->next){
                while(curr->next){
                    if(curr->next->key==a){
                        Entry* temp = curr->next;
                        curr->next = temp->next;
                        delete temp;
                        return;
                    }
                    curr = curr->next;
                }
            }
            else{
                return;
            }
        }
        else{
            return;
        }
        
    }
    int getvalue(string a){
        int idx = hashcode(a);
        Entry* curr = arr[idx];
        while(curr){
            if(curr->key==a){
                return curr->value;
            }
            curr = curr->next;
        }
        return -1;
    }
};