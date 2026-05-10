#include <iostream>
using namespace std;

// Node class for file and directory
class Node {
public:
    string name;
    bool isDirectory;

    Node* left;
    Node* right;

    Node(string n, bool dir) {
        name = n;
        isDirectory = dir;
        left = right = NULL;
    }
};

// Inserting 
Node* insert(Node* root, string name, bool isDir) {


    if (root == NULL) {
        return new Node(name, isDir);
    }

    // Insertion based on alphabetical order
    if (name < root->name) {
        root->left = insert(root->left, name, isDir);
    }
    else if (name > root->name) {
        root->right = insert(root->right, name, isDir);
    }
    else {
        cout << "File or directory already exists\n";
    }

    return root;
}

// Search
bool search(Node* root, string key) {

    if (root == NULL)
        return false;

    if (root->name == key)
        return true;

    if (key < root->name)
        return search(root->left, key);
    else
        return search(root->right, key);
}

// Find minimum  node
Node* findMin(Node* root) {

    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

// Deletion
Node* deleteNode(Node* root, string key) {

    if (root == NULL)
        return NULL;

    // Search in left subtree
    if (key < root->name) {
        root->left = deleteNode(root->left, key);
    }

    // Search in right subtree
    else if (key > root->name) {
        root->right = deleteNode(root->right, key);
    }

    // Node found
    else {

        // Node with one child or no child
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children
        Node* temp = findMin(root->right);
        root->name = temp->name;
        root->isDirectory = temp->isDirectory;

        root->right = deleteNode(root->right, temp->name);
    }

    return root;
}

// Inorder traversal
void inorder(Node* root) {

    if (root == NULL)
        return;

    inorder(root->left);

    if (root->isDirectory)
        cout << "[DIR]  ";
    else
        cout << "[FILE] ";

    cout << root->name << endl;

    inorder(root->right);
}

// Preorder traversal
void preorder(Node* root) {

    if (root == NULL)
        return;

    if (root->isDirectory)
        cout << "[DIR]  ";
    else
        cout << "[FILE] ";

    cout << root->name << endl;

    preorder(root->left);
    preorder(root->right);
}

// Postorder traversal
void postorder(Node* root) {

    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    if (root->isDirectory)
        cout << "[DIR]  ";
    else
        cout << "[FILE] ";

    cout << root->name << endl;
}

// Main function
int main() {

    Node* root = NULL;

    int choice;
    string name;

    do {

        cout << "\n DIRECTORY / FILE MANAGER \n";
        cout << "1. Create File\n";
        cout << "2. Create Directory\n";
        cout << "3. Search File/Directory\n";
        cout << "4. Delete File/Directory\n";
        cout << "5. Inorder Traversal\n";
        cout << "6. Preorder Traversal\n";
        cout << "7. Postorder Traversal\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            cout << "Enter file name: ";
            cin >> name;

            root = insert(root, name, false);
            cout << "File created successfully\n";
            break;

        case 2:
            cout << "Enter directory name: ";
            cin >> name;

            root = insert(root, name, true);
            cout << "Directory created successfully\n";
            break;

        case 3:
            cout << "Enter file/directory name to search: ";
            cin >> name;

            if (search(root, name))
                cout << "Found\n";
            else
                cout << "Not Found\n";

            break;

        case 4:
            cout << "Enter file/directory name to delete: ";
            cin >> name;

            root = deleteNode(root, name);
            cout << "Deleted successfully\n";
            break;

        case 5:
            cout << "\nInorder Traversal:\n";
            inorder(root);
            break;

        case 6:
            cout << "\nPreorder Traversal:\n";
            preorder(root);
            break;

        case 7:
            cout << "\nPostorder Traversal:\n";
            postorder(root);
            break;

        case 8:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice\n";
        }

    } while(choice != 8);

    return 0;
}
