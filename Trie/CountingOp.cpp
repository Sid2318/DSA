#include<bits/stdc++.h>
using namespace std;

struct Node{
    Node* links[26] = {nullptr};
    int cntEndWith = 0;
    int cntPrefix =0;

    bool containsKey(char c){
        return (links[c-'a'] != nullptr);
    }

    void put(char c, Node* node){
        links[c-'a']= node;
        return;
    }

    Node* get(char c){
        return links[c-'a'];
    }

    void increaseEnd(){
        cntEndWith++;
    }

    void increasePrefix(){
        cntPrefix++;
    }

    void deleteEnd(){
        cntEndWith--;
    }

    void reducePrefix(){
        cntPrefix--;
    }

    ~Node(){
        for(int i=0;i<26;i++){
            if(links[i] != nullptr){
                delete links[i];
                links[i] = nullptr;
            }
        }
    }
};

class Trie{
private:
    Node* root;

    void displayHelper(Node* node, string word){
        if(node->cntEndWith > 0){
            cout << word << endl;
        }
        for(int i=0;i<26;i++){
            if(node->links[i] != nullptr){
                char c = i + 'a';
                displayHelper(node->links[i], word + c);
            }
        }
    }
public: 
    Trie(){
        root = new Node();
    }

    ~Trie(){
        delete root;
    }

    void display(){
        cout << "Words inside Trie:\n";
        displayHelper(root, "");
    }

    void insert(string word){
        Node* node = root;
        for(char c: word){
            if(!node->containsKey(c)){
                node->put(c,new Node());
            }
            node = node->get(c);
            node->increasePrefix();
        }
        node->increaseEnd();
    }

    bool search(string word){
        Node* node = root;
        for(char c: word){
            if(!node->containsKey(c)){
                return false;
            }
            node = node->get(c);
        }
        return (node->cntEndWith > 0);
    }

    bool startsWith(string pref){
        Node* node = root;
        for(char c: pref){
            if(!node->containsKey(c)){
                return false;
            }
            node = node->get(c);
        }
        return true; // akha ahe
    }

    int countWordsEqualTo(string words){
        Node* node = root;
        for(char c: words){
            if(!node->containsKey(c)){
                return 0;
            }
            node = node->get(c);
        }
        return (node->cntEndWith);
    }

    int countWordsStartingWith(string pref){
        Node* node = root;
        for(char c: pref){
            if(!node->containsKey(c)){
                return 0;
            }
            node = node->get(c);
        }
        return node->cntPrefix; // akha ahe
    }

    void erase(string word){
        Node* node = root;
        for(char c: word){
            if(!node->containsKey(c)){
                return;
            }
            node = node->get(c);
            node->reducePrefix();
        }
        node->deleteEnd();
    }

};

int main(){

     Trie trie;

    /*
    ------------------------------------
            INSERTION
    ------------------------------------
    */

    trie.insert("apple");
    trie.insert("apple");
    trie.insert("app");
    trie.insert("ape");

    cout << "Inserted:\n";
    cout << "apple, apple, app, ape\n\n";

     /*
    ------------------------------------
            DISPLAY
    ------------------------------------
    */

    trie.display();

    cout << endl;


    /*
    ------------------------------------
            SEARCH
    ------------------------------------
    */

    cout << "Search apple : ";
    cout << (trie.search("apple") ? "true" : "false") << endl;

    cout << "Search app : ";
    cout << (trie.search("app") ? "true" : "false") << endl;

    cout << "Search bat : ";
    cout << (trie.search("bat") ? "true" : "false") << endl;

    cout << endl;

    /*
    ------------------------------------
            PREFIX
    ------------------------------------
    */

    cout << "StartsWith ap : ";
    cout << (trie.startsWith("ap") ? "true" : "false") << endl;

    cout << "StartsWith ba : ";
    cout << (trie.startsWith("ba") ? "true" : "false") << endl;

    cout << endl;

    /*
    ------------------------------------
        COUNT EXACT WORDS
    ------------------------------------
    */

    cout << "Count apple : ";
    cout << trie.countWordsEqualTo("apple") << endl;

    cout << "Count app : ";
    cout << trie.countWordsEqualTo("app") << endl;

    cout << endl;

    /*
    ------------------------------------
        COUNT PREFIX WORDS
    ------------------------------------
    */

    cout << "Words starting with ap : ";
    cout << trie.countWordsStartingWith("ap") << endl;

    cout << "Words starting with app : ";
    cout << trie.countWordsStartingWith("app") << endl;

    cout << endl;

    /*
    ------------------------------------
            ERASE
    ------------------------------------
    */

    cout << "Erasing apple...\n";

    trie.erase("apple");

    cout << "Count apple : ";
    cout << trie.countWordsEqualTo("apple") << endl;

    cout << "Words starting with ap : ";
    cout << trie.countWordsStartingWith("ap") << endl;

    return 0;
}