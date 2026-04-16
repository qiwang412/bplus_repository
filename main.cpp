#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    bool isLeaf;
    vector<int> keys;
    vector<int> values;
    vector<Node*> children;
    Node* next;
    Node(bool leaf) : isLeaf(leaf), next(nullptr) {
        cout << "  创建了一个节点" << endl; // 路标1
    }
};

class BPlusTree {
private:
    Node* root;
    int M;
    
    int findChild(Node* node, int key) {
        cout << "    进入 findChild" << endl; // 路标2
        for (int i = 0; i < node->keys.size(); i++) {
            if (key < node->keys[i]) return i;
        }
        return node->keys.size();
    }
    
    void splitLeaf(Node* leaf, int& midKey, Node*& newNode) {
        cout << "  进入 splitLeaf" << endl; // 路标3
        newNode = new Node(true);
        int mid = leaf->keys.size() / 2;
        for (int i = mid; i < leaf->keys.size(); i++) {
            newNode->keys.push_back(leaf->keys[i]);
            newNode->values.push_back(leaf->values[i]);
        }
        leaf->keys.resize(mid);
        leaf->values.resize(mid);
        newNode->next = leaf->next;
        leaf->next = newNode;
        midKey = newNode->keys[0];
    }
    
    void splitInternal(Node* internal, int& midKey, Node*& newNode) {
        cout << "  进入 splitInternal" << endl; // 路标4
        newNode = new Node(false);
        int mid = internal->keys.size() / 2;
        midKey = internal->keys[mid];
        for (int i = mid + 1; i < internal->keys.size(); i++) {
            newNode->keys.push_back(internal->keys[i]);
        }
        for (int i = mid + 1; i < internal->children.size(); i++) {
            newNode->children.push_back(internal->children[i]);
        }
        internal->keys.resize(mid);
        internal->children.resize(mid + 1);
    }
    
    bool insertRec(Node* node, int key, int value, int& promotedKey, Node*& promotedNode) {
    cout << "  进入 insertRec, 当前节点 isLeaf=" << node->isLeaf << endl;
    
    if (node->isLeaf) {
        cout << "    叶子节点，当前 keys 数量: " << node->keys.size() << endl;
        
        // 检查 key 是否已存在
        for (int i = 0; i < node->keys.size(); i++) {
            if (node->keys[i] == key) {
                node->values[i] = value;
                return false;
            }
        }
        
        // 找到插入位置
        int pos = 0;
        while (pos < node->keys.size() && node->keys[pos] < key) {
            pos++;
        }
        
        // 插入 key 和 value
        node->keys.insert(node->keys.begin() + pos, key);
        node->values.insert(node->values.begin() + pos, value);
        
        cout << "    插入完成，keys 数量: " << node->keys.size() << endl;
        
        // 检查是否需要分裂
        if (node->keys.size() >= M) {
            cout << "    触发分裂" << endl;
            splitLeaf(node, promotedKey, promotedNode);
            return true;
        }
        return false;
    } else {
        cout << "    内部节点" << endl;
        int childIdx = findChild(node, key);
        bool needSplit = insertRec(node->children[childIdx], key, value, promotedKey, promotedNode);
        if (!needSplit) return false;
        
        // 子节点分裂了，将提升的键插入当前节点
        int pos = 0;
        while (pos < node->keys.size() && node->keys[pos] < promotedKey) {
            pos++;
        }
        node->keys.insert(node->keys.begin() + pos, promotedKey);
        node->children.insert(node->children.begin() + pos + 1, promotedNode);
        
        if (node->keys.size() >= M) {
            splitInternal(node, promotedKey, promotedNode);
            return true;
        }
        return false;
    }
}
    
    
public:
    BPlusTree(int m = 4) : M(m) {
        cout << "正在创建B+树..." << endl; // 路标10
        root = new Node(true);
        cout << "B+树创建完成" << endl; // 路标11
    }
    
    void insert(int key, int value) {
        cout << "插入 (" << key << ", " << value << ")" << endl; // 路标12
        int promotedKey;
        Node* promotedNode = nullptr;
        bool needSplit = insertRec(root, key, value, promotedKey, promotedNode);
        if (needSplit) {
            cout << "  根节点分裂，创建新根" << endl; // 路标13
            Node* newRoot = new Node(false);
            newRoot->keys.push_back(promotedKey);
            newRoot->children.push_back(root);
            newRoot->children.push_back(promotedNode);
            root = newRoot;
        }
    }
    
    int find(int key) {
        Node* cur = root;
        while (!cur->isLeaf) {
            int childIdx = findChild(cur, key);
            cur = cur->children[childIdx];
        }
        for (int i = 0; i < cur->keys.size(); i++) {
            if (cur->keys[i] == key) return cur->values[i];
        }
        return -1;
    }
    
    void print() {
        cout << "\n========== B+树结构 ==========" << endl;
        printRec(root, 0);
        cout << "================================" << endl;
        cout << "\n所有数据（按key排序）:" << endl;
        Node* leaf = root;
        while (!leaf->isLeaf) leaf = leaf->children[0];
        while (leaf) {
            for (int i = 0; i < leaf->keys.size(); i++) {
                cout << "(" << leaf->keys[i] << "," << leaf->values[i] << ") ";
            }
            leaf = leaf->next;
        }
        cout << endl;
    }
    
private:
    void printRec(Node* node, int depth) {
        for (int i = 0; i < depth; i++) cout << "  ";
        cout << "[";
        for (int k : node->keys) cout << k << " ";
        cout << "]";
        if (node->isLeaf) cout << " (叶子)";
        cout << endl;
        if (!node->isLeaf) {
            for (Node* child : node->children) {
                printRec(child, depth + 1);
            }
        }
    }
};

int main() {
    BPlusTree tree(4);
    
    cout << "=== 开始插入数据 ===" << endl;
    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.insert(30, 300);
    tree.insert(40, 400);
    tree.insert(50, 500);
    
    tree.print();
    return 0;
}