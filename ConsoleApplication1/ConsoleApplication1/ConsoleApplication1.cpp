#include <iostream>
#include <string>
using namespace std;


struct ViolationNode {
    string violation;
    ViolationNode* next;
    ViolationNode(const string& v) : violation(v), next(nullptr) {}
};


struct Node {
    int carNumber;
    ViolationNode* violations; 
    Node* left;
    Node* right;

    Node(int num, const string& viol) {
        carNumber = num;
        violations = new ViolationNode(viol);
        left = right = nullptr;
    }
};


class BST {
private:
    Node* root;

    Node* insert(Node* node, int carNumber, const string& viol) {
        if (!node) {
            return new Node(carNumber, viol);
        }
        if (carNumber < node->carNumber) {
            node->left = insert(node->left, carNumber, viol);
        }
        else if (carNumber > node->carNumber) {
            node->right = insert(node->right, carNumber, viol);
        }
        else {
            
            ViolationNode* vNode = node->violations;
            while (vNode->next) vNode = vNode->next;
            vNode->next = new ViolationNode(viol);
        }
        return node;
    }

    void printAll(Node* node) {
        if (!node) return;
        printAll(node->left);
        cout << "Машина № " << node->carNumber << ":\n";
        ViolationNode* vNode = node->violations;
        while (vNode) {
            cout << "   - " << vNode->violation << endl;
            vNode = vNode->next;
        }
        printAll(node->right);
    }

    void printByNumber(Node* node, int carNumber) {
        if (!node) return;
        if (carNumber < node->carNumber) {
            printByNumber(node->left, carNumber);
        }
        else if (carNumber > node->carNumber) {
            printByNumber(node->right, carNumber);
        }
        else {
            cout << "Машина № " << node->carNumber << ":\n";
            ViolationNode* vNode = node->violations;
            while (vNode) {
                cout << "   - " << vNode->violation << endl;
                vNode = vNode->next;
            }
        }
    }

    void printByRange(Node* node, int from, int to) {
        if (!node) return;
        if (node->carNumber > from) printByRange(node->left, from, to);
        if (node->carNumber >= from && node->carNumber <= to) {
            cout << "Машина № " << node->carNumber << ":\n";
            ViolationNode* vNode = node->violations;
            while (vNode) {
                cout << "   - " << vNode->violation << endl;
                vNode = vNode->next;
            }
        }
        if (node->carNumber < to) printByRange(node->right, from, to);
    }

public:
    BST() : root(nullptr) {}

    void insert(int carNumber, const string& viol) {
        root = insert(root, carNumber, viol);
    }

    void printAll() {
        printAll(root);
    }

    void printByNumber(int carNumber) {
        printByNumber(root, carNumber);
    }

    void printByRange(int from, int to) {
        printByRange(root, from, to);
    }
};

int main() {
    BST db;

    db.insert(1234, "Перевищення швидкості");
    db.insert(5678, "Паркування у забороненому місці");
    db.insert(1234, "Проїзд на червоне світло");
    db.insert(4321, "Відсутність страховки");

    cout << "\n--- Повна база ---\n";
    db.printAll();

    cout << "\n--- Дані по машині №1234 ---\n";
    db.printByNumber(1234);

    cout << "\n--- Дані по діапазону [2000; 6000] ---\n";
    db.printByRange(2000, 6000);

    return 0;
}
