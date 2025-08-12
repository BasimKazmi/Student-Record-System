#include <iostream>
#include <string>
using namespace std;

class Student {
protected:
    int rollNo;
    string name;
    int age;
public:
    Student(int r=0, string n="", int a=0) : rollNo(r), name(n), age(a) {}
    virtual void display() {
        cout << "Roll No: " << rollNo << " | Name: " << name << " | Age: " << age;
    }
    int getRollNo() { return rollNo; }
};

class ScholarshipStudent : public Student {
    double scholarshipAmount;
public:
    ScholarshipStudent(int r=0, string n="", int a=0, double s=0.0)
        : Student(r, n, a), scholarshipAmount(s) {}
    void display() override {
        Student::display();
        cout << " | Scholarship: $" << scholarshipAmount;
    }
};

struct Node {
    Student* data;
    Node* left;
    Node* right;
    Node(Student* s) : data(s), left(nullptr), right(nullptr) {}
};

class BST {
    Node* root;
    Node* insert(Node* node, Student* s) {
        if (!node) return new Node(s);
        if (s->getRollNo() < node->data->getRollNo()) node->left = insert(node->left, s);
        else if (s->getRollNo() > node->data->getRollNo()) node->right = insert(node->right, s);
        return node;
    }
    Node* search(Node* node, int roll) {
        if (!node || node->data->getRollNo() == roll) return node;
        if (roll < node->data->getRollNo()) return search(node->left, roll);
        return search(node->right, roll);
    }
    Node* findMin(Node* node) {
        while (node && node->left) node = node->left;
        return node;
    }
    Node* remove(Node* node, int roll) {
        if (!node) return node;
        if (roll < node->data->getRollNo()) node->left = remove(node->left, roll);
        else if (roll > node->data->getRollNo()) node->right = remove(node->right, roll);
        else {
            if (!node->left) {
                Node* temp = node->right;
                delete node->data;
                delete node;
                return temp;
            } else if (!node->right) {
                Node* temp = node->left;
                delete node->data;
                delete node;
                return temp;
            }
            Node* temp = findMin(node->right);
            delete node->data;
            node->data = temp->data;
            temp->data = nullptr;
            node->right = remove(node->right, node->data->getRollNo());
        }
        return node;
    }
    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        node->data->display();
        cout << endl;
        inorder(node->right);
    }
public:
    BST() : root(nullptr) {}
    void addStudent(Student* s) { root = insert(root, s); }
    Student* findStudent(int roll) {
        Node* res = search(root, roll);
        return res ? res->data : nullptr;
    }
    void deleteStudent(int roll) { root = remove(root, roll); }
    void displayAll() { inorder(root); }
};

class Menu {
    BST bst;
    void addStudentMenu() {
        int roll, age, type;
        string name;
        cout << "Enter Roll No: "; cin >> roll;
        cout << "Enter Name: "; cin.ignore(); getline(cin, name);
        cout << "Enter Age: "; cin >> age;
        cout << "Type 1 for Regular, 2 for Scholarship: "; cin >> type;
        if (type == 1) {
            bst.addStudent(new Student(roll, name, age));
        } else {
            double amount;
            cout << "Enter Scholarship Amount: "; cin >> amount;
            bst.addStudent(new ScholarshipStudent(roll, name, age, amount));
        }
        cout << "Student added.\n";
    }
    void searchStudentMenu() {
        int roll;
        cout << "Enter Roll No to Search: "; cin >> roll;
        Student* s = bst.findStudent(roll);
        if (s) { s->display(); cout << endl; }
        else cout << "Student not found.\n";
    }
    void deleteStudentMenu() {
        int roll;
        cout << "Enter Roll No to Delete: "; cin >> roll;
        bst.deleteStudent(roll);
        cout << "Deleted if existed.\n";
    }
    void displayAllMenu() {
        cout << "\nAll Students (Sorted by Roll No):\n";
        bst.displayAll();
    }
public:
    void run() {
        int choice;
        do {
            cout << "\n--- Student Record System ---\n";
            cout << "1. Add Student\n2. Search Student\n3. Delete Student\n4. Display All Students\n0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
                case 1: addStudentMenu(); break;
                case 2: searchStudentMenu(); break;
                case 3: deleteStudentMenu(); break;
                case 4: displayAllMenu(); break;
                case 0: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    Menu m;
    m.run();
    return 0;
}
