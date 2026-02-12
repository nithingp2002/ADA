 
#include <iostream> 
#include <vector> 
using namespace std; 
 
class Node { 
public: 
    bool leaf; 
    vector<int> keys; 
    vector<Node*> children; 
 
    Node(bool isLeaf = false) { 
        leaf = isLeaf; 
    } 
}; 
 
class TwoThreeFourTree { 
private: 
    Node* root; 
 
    void splitChild(Node* parent, int index) { 
        Node* nodeToSplit = parent->children[index]; 
        Node* newNode = new Node(nodeToSplit->leaf); 
 
        // Middle key moves up 
        int midKey = nodeToSplit->keys[1]; 
 
        // New node gets right key(s) 
        newNode->keys.assign( 
            nodeToSplit->keys.begin() + 2, 
            nodeToSplit->keys.end() 
        ); 
 
        // Original node keeps left key 
        nodeToSplit->keys.resize(1); 
 
        // Move children if not leaf 
        if (!nodeToSplit->leaf) { 
            newNode->children.assign( 
                nodeToSplit->children.begin() + 2, 
                nodeToSplit->children.end() 
            ); 

            nodeToSplit->children.resize(2); 
        } 
 
        // Insert new child and key into parent 
        parent->children.insert(parent->children.begin() + index + 1, newNode); 
        parent->keys.insert(parent->keys.begin() + index, midKey); 
    } 
 
    void insertNonFull(Node* node, int key) { 
        int i = node->keys.size() - 1; 
 
        // Duplicate check 
        for (int k : node->keys) { 
            if (k == key) { 
                cout << "Key " << key << " already exists.\n"; 
                return; 
            } 
        } 
 
        if (node->leaf) { 
            node->keys.push_back(0); 
            while (i >= 0 && key < node->keys[i]) { 
                node->keys[i + 1] = node->keys[i]; 
                i--; 
            } 
            node->keys[i + 1] = key; 
        } else { 
            while (i >= 0 && key < node->keys[i]) { 
                i--; 
            } 
            i++; 
 
            if (node->children[i]->keys.size() == 3) { 
                splitChild(node, i); 
                if (key > node->keys[i]) { 
                    i++; 
                } 
            } 
            insertNonFull(node->children[i], key); 
        } 
    } 
 
    void traverse(Node* node, int level) { 
 
        cout << "Level " << level << ": "; 
        for (int k : node->keys) cout << k << " "; 
        cout << endl; 
 
        if (!node->leaf) { 
            for (Node* child : node->children) { 
                traverse(child, level + 1); 
            } 
        } 
    } 
 
public: 
    TwoThreeFourTree() { 
        root = new Node(true); 
    } 
 
    bool search(int key) { 
        Node* current = root; 
        while (true) { 
            for (int k : current->keys) { 
                if (k == key) return true; 
            } 
            if (current->leaf) return false; 
 
            int i = 0; 
            while (i < current->keys.size() && key > current->keys[i]) { 
                i++; 
            } 
            current = current->children[i]; 
        } 
    } 
 
    void insert(int key) { 
        if (root->keys.size() == 3) { 
            Node* newRoot = new Node(false); 
            newRoot->children.push_back(root); 
            splitChild(newRoot, 0); 
            root = newRoot; 
        } 
        insertNonFull(root, key); 
    } 
 
    void display() { 
  
        if (root->keys.empty()) { 
            cout << "Tree is empty.\n"; 
        } else { 
            traverse(root, 0); 
        } 
    } 
}; 
 
int main() { 
    TwoThreeFourTree tree; 
    int choice, value; 
 
    while (true) { 
        cout << "\n--- 2-3-4 Tree Operations ---\n"; 
        cout << "1. Insert\n"; 
        cout << "2. Search\n"; 
        cout << "3. Display\n"; 
        cout << "4. Exit\n"; 
        cout << "Enter your choice: "; 
        cin >> choice; 
 
        switch (choice) { 
        case 1: 
            cout << "Enter key to insert: "; 
            cin >> value; 
            tree.insert(value); 
            cout << "Inserted " << value << endl; 
            break; 
 
        case 2: 
            cout << "Enter key to search: "; 
            cin >> value; 
            if (tree.search(value)) 
                cout << "Key " << value << " FOUND in the tree.\n"; 
            else 
                cout << "Key " << value << " NOT FOUND in the tree.\n"; 
            break; 
 
        case 3: 
            cout << "Tree Structure:\n"; 
            tree.display(); 
            break; 

        case 4: 
            cout << "Exiting...\n"; 
            return 0; 
 
        default: 
            cout << "Invalid choice. Try again.\n"; 
        } 
    } 
} 