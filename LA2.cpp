#include "H2.hpp"
#include "H3.hpp"
struct Node{
    public:
    string key;
    Node* adj;
    Node(string a){
        key = a;
        adj = nullptr;
    }
};
class Graph{
    public:
    HashMap1 m;
    int end;
    Node* arr[100];
    Graph(){
        end = -1;
        for(int i=0;i<100;i++) arr[i] = nullptr;
    }
    void insertVertex(string a){
        if(m.getvalue(a)!=-1){
            cout<<"USER ALREADY EXISTS"<<endl;
            return;
        }
        arr[++end] = new Node(a);
        m.insert(a,end);
    }
    void insertEdge(string a, string b){
        if(a==b){
            cout<<"ENTERED SAME USERS"<<endl;
            return;
        }
        else if(isAdjacent(a,b)){
            cout<<"THESE TWO ARE ALREADY FRIENDS"<<endl;
            return;
        }
        else if(m.getvalue(a)!=-1 && m.getvalue(b)!=-1){
            Node* curr1 = arr[m.getvalue(a)];
            Node* curr2 = arr[m.getvalue(b)];
            Node* adj1 = curr1->adj;
            Node* adj2 = curr2->adj;
            curr1->adj = new Node(b);
            curr1->adj->adj = adj1;
            curr2->adj = new Node(a);
            curr2->adj->adj = adj2;
        }
        else{
            cout<<"EITHER OF GIVEN USER IS MISSING"<<endl;
            return;
        }
    }
    void deleteEdge(string a, string b){
        if(m.getvalue(a)!=-1 && m.getvalue(b)!=-1 && isAdjacent(a,b)){
            Node* curr1 = arr[m.getvalue(a)];
            Node* curr2 = arr[m.getvalue(b)];
            while(curr1->adj){
                if(curr1->adj->key==b){
                    Node* temp = curr1->adj;
                    curr1->adj = temp->adj;
                    delete temp;
                    break;
                }
                curr1 = curr1->adj;
            }
            while(curr2->adj){
                if(curr2->adj->key==a){
                    Node* temp = curr2->adj;
                    curr2->adj = temp->adj;
                    delete temp;
                    break;
                }
                curr2 = curr2->adj;
            }
        }
        else{
            cout<<"USER/RELATION BETWEEN TWO DOESN'T EXIST"<<endl;
            return;
        }
    }
    void deleteVertex(string a){
        if(m.getvalue(a)!=-1){
            for(int i=0;i<=end;i++){
                if(arr[i]!=nullptr && arr[i]->key==a){
                    arr[i] = nullptr;
                }
                else{
                    Node* curr = arr[i];
                    if(curr){
                        while(curr->adj){
                            if(curr->adj->key==a){
                                Node* temp = curr->adj;
                                curr->adj = temp->adj;
                                delete temp;
                                break;
                            }
                            curr = curr->adj;
                        }
                    }
                }
            }
            m.erase(a);
        }
        else{
            cout<<"USER DOESN'T EXIST"<<endl;
            return;
        }
    }
    bool isAdjacent(string a, string b){
        if(m.getvalue(a)!=-1 && m.getvalue(b)!=-1){
            Node* curr = arr[m.getvalue(a)]->adj;
            while(curr){
                if(curr->key==b){
                    return true;
                }
                curr = curr->adj;
            }
            return false;
        }
        else{
            return false;
        }
    }
    vector<string> neighbours(string a){
        vector<string> v = {};
        if(m.getvalue(a)!=-1){
            Node* curr = arr[m.getvalue(a)]->adj;
            while(curr){
                v.push_back(curr->key);
                curr = curr->adj;
            }
            return v;
        }
        else{
            cout<<"USER DOESN'T EXIST"<<" ";
            return v;
        }
    }
    vector<string> freq_cnt(vector<string> d){
        HashMap1 HM;
        BST bst;
        vector<string> keys = {};
        for(int i=0;i<d.size();i++){
            string s = d[i];
            if(HM.getvalue(s)==-1){
                int frequency = 0;
                for(int i=0;i<d.size();i++) if(d[i]==s) frequency++;
                HM.insert(s,frequency);
                keys.push_back(s);
            }
        }
        for(int i=0;i<keys.size();i++){
            BSTNode* a = new BSTNode(keys[i],HM.getvalue(keys[i]));
            bst.insert(a);
        }
        bst.inorder(bst.root);
        return bst.req_path;
        
    }
    vector<string> suggest_neighbours(string a){
        vector<string> v = {};
        vector<string> neigh = {};
        neigh = neighbours(a);
        for(string x : neigh){
            vector<string> n = {};
            n = neighbours(x);
            for(string y : n){
                if(find(neigh.begin(),neigh.end(),y)==neigh.end() && y!=a){
                    v.push_back(y);
                }
            }
        }
        return freq_cnt(v);
    }
    int dog(string a, string b){
        if(m.getvalue(a)==-1 || m.getvalue(b)==-1){
            return -1;
        }
        else{
            int dist[100];
            bool visited[100];
            for(int i=0;i<100;i++) {
                dist[i]=-1;
                visited[i] = false;
            }
            queue<string> q;
            int init = m.getvalue(a);
            q.push(a);
            dist[init] = 0;
            visited[init] = true;
            while(!q.empty()){
                string curr = q.front();
                q.pop();
                int now = m.getvalue(curr);
                if(curr==b){
                    return dist[now];
                }
                Node* temp = arr[now]->adj;
                while(temp){
                    int nextidx = m.getvalue(temp->key);
                    if(nextidx!=-1 && !visited[nextidx]){
                        visited[nextidx] = true;
                        dist[nextidx] = dist[now]+1;
                        q.push(temp->key);
                    }
                    temp = temp->adj;
                } 
            }
        }
        return -1;
    }
};
string alltosmall(string s){
    string a = "";
    for(char c : s) a += tolower(static_cast<unsigned char>(c));
    return a;
}
int main(){
    Graph graph;
    HashMap2 map2;
    while(true){
        string input;
        getline(cin,input);
        stringstream ss(input);
        string firstword;
        ss>>firstword;
        if(firstword=="ADD_USER"){
            string secondword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            graph.insertVertex(secondword);
        }
        else if(firstword=="ADD_FRIEND"){
            string secondword,thirdword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            getline(ss,thirdword);
            if(!thirdword.empty() && thirdword[0]==' '){
                thirdword = thirdword.substr(1);
            }
            thirdword = alltosmall(thirdword);
            graph.insertEdge(secondword,thirdword);
        }
        else if(firstword=="LIST_FRIENDS"){
            string secondword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            vector<string> v = graph.neighbours(secondword);
            if(v.empty()){
                cout<<"NO FRIENDS"<<endl;
                continue;
            }
            sort(v.begin(),v.end());
            for(int i=0;i<v.size();i++) cout<<v[i]<<" ";
            cout<<endl;
        }
        else if(firstword=="SUGGEST_FRIENDS"){
            string secondword,thirdword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            getline(ss,thirdword);
            if(!thirdword.empty() && thirdword[0]==' '){
                thirdword = thirdword.substr(1);
            }
            int N = stoi(thirdword);
            vector<string> v = graph.suggest_neighbours(secondword);
            if(N==0) continue;
            if(v.empty()) {
                cout<<"NO SUGGESTIONS"<<endl;
                continue;
            }
            else if(N>v.size()) for(int i=0;i<v.size();i++) {
                cout<<v[i]<<" ";
            }
            else{
                for(int i=0;i<N;i++){
                    cout<<v[i]<<" ";
                }
            }
            cout<<endl;
        }
        else if(firstword=="DEGREES_OF_SEPARATION"){
            string secondword,thirdword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            getline(ss,thirdword);
            if(!thirdword.empty() && thirdword[0]==' '){
                thirdword = thirdword.substr(1);
            }
            thirdword = alltosmall(thirdword);
            cout<<graph.dog(secondword,thirdword)<<endl;
        }
        else if(firstword=="ADD_POST"){
            string secondword,thirdword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            getline(ss,thirdword);
            if(!thirdword.empty() && thirdword[0]==' '){
                thirdword = thirdword.substr(1);
            }
            if(graph.m.getvalue(secondword)==-1){
                cout<<"USER DOESN'T EXIST"<<endl;
                continue;
            }
            int x = thirdword.length();
            thirdword = thirdword.substr(1,x-2);
            secondword = alltosmall(secondword);
            map2.insert(secondword,thirdword);
        }
        else if(firstword=="OUTPUT_POSTS"){
            string secondword,thirdword;
            ss>>secondword;
            secondword = alltosmall(secondword);
            getline(ss,thirdword);
            if(!thirdword.empty() && thirdword[0]==' '){
                thirdword = thirdword.substr(1);
            }
            if(graph.m.getvalue(secondword)==-1){
                cout<<"USER DOESN'T EXIST"<<endl;
                continue;
            }
            int N = stoi(thirdword);
            map2.allposts(map2.getvalue(secondword));
            vector<string> v = map2.totalposts;
            reverse(v.begin(),v.end());
            if(v.empty()){
                cout<<"NO POSTS DONE TILL NOW"<<endl;
                continue;
            }
            if(N==-1 || N>v.size()){
                for(int i=0;i<v.size();i++){
                    cout<<v[i]<<endl;
                }
            }
            else{
                for(int i=0;i<N;i++){
                    cout<<v[i]<<endl;
                }
            }
            map2.totalposts = {};
        }
        else if(firstword=="EXIT"){
            break;
        }
        else{
            cout<<"COMMAND NOT FOUND"<<endl;
        }
    }
}
