#include <bits/stdc++.h>
using namespace std;


struct Node{
    Node *links[26] = {nullptr};
    bool end = false;

    bool containsKey(char c){
        return (links[c - 'a'] != nullptr);
    }

    void put(char c, Node *node){
        links[c - 'a'] = node;
        return;
    }

    Node *get(char c){
        return links[c - 'a'];
    }

    void setEnd(){
        end = true;
    }

    bool isEnd(){
        return (end);
    }

    ~Node(){
        for (int i = 0; i < 26; i++){
            if (links[i] != nullptr){
                delete links[i];
                links[i] = nullptr;
            }
        }
    }
};

class Trie{
private:
    Node *root;

public:
    Trie(){
        root = new Node();
    }

    ~Trie(){
        delete root;
    }

    void insert(string word){
        Node *node = root;

        for (char c : word){
            if (!node->containsKey(c)){
                node->put(c, new Node());
            }
            node = node->get(c); // move to next node
        }
        node->setEnd();
    }

    bool search(string word){
        Node *node = root;
        for (char c : word){
            if (!node->containsKey(c)){
                return false; // nahiye te
            }
            node = node->get(c);
        }
        return node->isEnd(); // jar end nasel tar toh word nahiye tithe as whole
    }

    bool startsWith(string prefix){
        Node *node = root;
        for (char c : prefix){
            if (!node->containsKey(c)){
                return false; // nahiye akha
            }
            node = node->get(c);
        }
        return true;
    }
};

int main(){ 
    Trie *trie = new Trie();

    vector<string> operations = {"Trie", "insert", "search", "search", "startsWith", "insert", "search"};
    vector<vector<string>> arguments = {{}, {"apple"}, {"apple"}, {"app"}, {"app"}, {"app"}, {"app"}};

    vector<string> output;
    for (int i = 0; i < operations.size(); i++){
        if (operations[i] == "Trie")
        {
            output.push_back("null");
        }
        else if (operations[i] == "insert")
        {
            trie->insert(arguments[i][0]);
            output.push_back("null");
        }
        else if (operations[i] == "search")
        {
            bool result = trie->search(arguments[i][0]);
            output.push_back(result ? "true" : "false");
        }
        else if (operations[i] == "startsWith")
        {
            bool result = trie->startsWith(arguments[i][0]);
            output.push_back(result ? "true" : "false");
        }
    }

    for (string res : output){
        cout << res << endl;
    }

    delete trie;
    return 0;
}