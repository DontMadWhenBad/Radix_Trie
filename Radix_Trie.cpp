#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

struct radix_node {
    map <string, radix_node*> children;
    string meaning;
    bool isendofword;

    radix_node() : meaning(""), isendofword(false) {}
};

class radix_tree {
private:
    radix_node* root;

    int getcommonword(const string& word1, const string& word2) {
        int i = 0;
        while (i < word1.size() && i < word2.size() && word1[i] == word2[i]) {
            i++;
        }
        return i;
    }
public:
    radix_tree() {
        root = new radix_node();
    }

    void print_recursive(radix_node* node, string prefix, string edge_label) {
        if(node->isendofword) {
            cout<< prefix + edge_label << ": " << node->meaning << endl;
        }
        for(auto const& [child_edge, childnode] : node->children) {
            print_recursive(childnode, prefix + edge_label, child_edge);
        }
    }

    void insert(string word, string meaning) {
        radix_node* current = root;
        string remaining = word;
        while(remaining.length() > 0){
            bool found = false;
            for(auto const& [edge_label,childnode]: current->children) {
                int commonlength = getcommonword(remaining, edge_label);
                if(commonlength > 0) {
                    found = true;
                    if(commonlength == edge_label.length()){
                        current = childnode;
                        remaining = remaining.substr(commonlength);
                        break;
                    } else {
                        string common_prefix = edge_label.substr(0, commonlength);
                        string suffix_in_tree = edge_label.substr(commonlength);
                        string suffix_in_word = remaining.substr(commonlength);
                        radix_node * newnode = new radix_node();
                        
                        current->children.erase(edge_label);
                        current->children[common_prefix] = newnode;
                        newnode->children[suffix_in_tree] = childnode;

                        if(suffix_in_word.length() > 0) {
                            radix_node* wordnode = new radix_node();
                            wordnode->meaning = meaning;
                            wordnode->isendofword = true;
                            newnode->children[suffix_in_word] = wordnode;
                        } else {
                            newnode->meaning = meaning;
                            newnode->isendofword = true;
                        }
                        return;
                    }                    
                }
            }
            if(!found) {
                radix_node* newnode = new radix_node();
                newnode->meaning = meaning;
                newnode->isendofword = true;
                current->children[remaining] = newnode;
                return;
            }
        }
        current->isendofword = true;
        current->meaning = meaning;
    }

    string search_word(string word){
        radix_node* current = root;
        string remaining = word;
        while (remaining.length() > 0) {
            bool found = false;
            for (auto const& [edge_label, childnode] : current->children) {
                int commonlength = getcommonword(remaining, edge_label);
                if (commonlength > 0) {
                    found = true;
                    if (commonlength == edge_label.length()) {
                        current = childnode;
                        remaining = remaining.substr(commonlength);
                    } else {
                        return "Word not found";
                    }
                    break;
                }
            }
            if (!found) {
                return "Word not found";
            }
        }
        // FIX 3: Thêm lệnh return kết quả ở cuối hàm
        if (current->isendofword) {
            return current->meaning;
        } else {
            return "Word not found";
        }
    }

    bool delete_word(string word) {
        radix_node* current = root;
        string remaining = word;

        vector<pair<radix_node*, string>> path;
        while (remaining.length() > 0) {
            bool found = false;
            for (auto const& [edge_label, childnode] : current->children) {
                if(remaining.find(edge_label) == 0) {
                    found = true;
                    path.push_back({current, edge_label});
                    current = childnode;
                    remaining = remaining.substr(edge_label.length());
                    break;
                }
            }
            if(!found) {
                return false;
            }
        }
        
        if (!current->isendofword) {
            return false;
        }
        current->isendofword = false;
        current->meaning = "";

        for(int i = path.size() - 1; i >= 0; i--) {
            radix_node* parent = path[i].first;
            string edge_label = path[i].second;
            if(current->children.empty() && !current->isendofword) {
                delete current;
                parent->children.erase(edge_label);
                current = parent;
            } else {
                break;
            }
        }
        return true;
    }

    void print() {
        cout << "Cau truc hien tai:" << endl;
        if(root->children.empty()) {
            cout << "Cay rong" << endl;
            return;
        }
        print_recursive(root, "", "");
    }
};

int main() {
    radix_tree tree;
    int choice;
    string word;
    string meaning;
    
    while(true) {
        cout << "\n1. Insert word" << endl;
        cout << "2. Search word" << endl;
        cout << "3. Delete word" << endl;
        cout << "4. Print tree" << endl;
        cout << "5. Exit" << endl;
        cout << "Nhap lua chon: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Nhap tu can them: ";
                cin >> word;
                cout << "Nhap nghia cua tu: ";
                cin.ignore();
                getline(cin, meaning); 
                tree.insert(word, meaning);
                cout << "Them thanh cong!" << endl;
                break;
            case 2:
                cout << "Nhap tu can tim: ";
                cin >> word;
                cout << "Nghia cua tu: " << tree.search_word(word) << endl;
                break;
            case 3:
                cout << "Nhap tu can xoa: ";
                cin >> word;
                if(tree.delete_word(word)) {
                    cout << "Xoa thanh cong" << endl;
                } else {
                    cout << "Tu khong ton tai" << endl;
                }
                break;
            case 4:
                tree.print();
                break;
            case 5:
                return 0;
            default:
                cout << "Lua chon khong hop le, vui long thu lai." << endl;
        }
    }
    return 0;
}