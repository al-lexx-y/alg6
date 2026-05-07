#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <limits>

using namespace std;

// ============================================================
// CUSTOM CONTAINER: AVL TREE (BST WITH STORED HEIGHT)
// ============================================================
template<typename T>
class AVLTree {
private:
    // Tree node with stored height (DDPv requirement)
    struct Node {
        T key;
        int height;           // subtree height (key requirement)
        Node* left;
        Node* right;
        Node* next;           // for sequence (linked list)
        
        Node(const T& k) : key(k), height(1), left(NULL), right(NULL), next(NULL) {}
    };
    
    Node* root;      // tree root (set)
    Node* head;      // list head (sequence)
    Node* tail;      // list tail
    
    // AVL tree helper functions
    int getHeight(Node* n) const {
        return n ? n->height : 0;
    }
    
    void updateHeight(Node* n) {
        if (n) {
            n->height = 1 + max(getHeight(n->left), getHeight(n->right));
        }
    }
    
    int balanceFactor(Node* n) const {
        return n ? getHeight(n->left) - getHeight(n->right) : 0;
    }
    
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        
        x->right = y;
        y->left = T2;
        
        updateHeight(y);
        updateHeight(x);
        
        return x;
    }
    
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        
        y->left = x;
        x->right = T2;
        
        updateHeight(x);
        updateHeight(y);
        
        return y;
    }
    
    Node* balance(Node* n) {
        if (!n) return n;
        
        updateHeight(n);
        int bf = balanceFactor(n);
        
        // Left heavy
        if (bf > 1) {
            if (balanceFactor(n->left) < 0) {
                n->left = rotateLeft(n->left);
            }
            return rotateRight(n);
        }
        // Right heavy
        if (bf < -1) {
            if (balanceFactor(n->right) > 0) {
                n->right = rotateRight(n->right);
            }
            return rotateLeft(n);
        }
        return n;
    }
    
    Node* insert(Node* n, const T& key, bool updateSeq = true) {
        if (!n) {
            Node* newNode = new Node(key);
            if (updateSeq) {
                // Add to sequence
                if (!head) {
                    head = tail = newNode;
                } else {
                    tail->next = newNode;
                    tail = newNode;
                }
            }
            return newNode;
        }
        
        if (key < n->key) {
            n->left = insert(n->left, key, updateSeq);
        } else if (key > n->key) {
            n->right = insert(n->right, key, updateSeq);
        }
        
        return balance(n);
    }
    
    Node* findMin(Node* n) const {
        return n->left ? findMin(n->left) : n;
    }
    
    Node* remove(Node* n, const T& key) {
        if (!n) return NULL;
        
        if (key < n->key) {
            n->left = remove(n->left, key);
        } else if (key > n->key) {
            n->right = remove(n->right, key);
        } else {
            if (!n->left || !n->right) {
                Node* temp = n->left ? n->left : n->right;
                delete n;
                return temp;
            } else {
                Node* temp = findMin(n->right);
                n->key = temp->key;
                n->right = remove(n->right, temp->key);
            }
        }
        
        return balance(n);
    }
    
    bool contains(Node* n, const T& key) const {
        if (!n) return false;
        if (key < n->key) return contains(n->left, key);
        if (key > n->key) return contains(n->right, key);
        return true;
    }
    
    void inorder(Node* n, vector<T>& result) const {
        if (n) {
            inorder(n->left, result);
            result.push_back(n->key);
            inorder(n->right, result);
        }
    }
    
    void clear(Node* n) {
        if (n) {
            clear(n->left);
            clear(n->right);
            delete n;
        }
    }
    
public:
    // Constructors
    AVLTree() : root(NULL), head(NULL), tail(NULL) {}
    
    ~AVLTree() {
        clear(root);
    }
    
    // Copy constructor
    AVLTree(const AVLTree& other) : root(NULL), head(NULL), tail(NULL) {
        vector<T> elements = other.toVector();
        for (size_t i = 0; i < elements.size(); ++i) {
            insert(elements[i]);
        }
    }
    
    // Assignment operator
    AVLTree& operator=(const AVLTree& other) {
        if (this != &other) {
            clear(root);
            root = head = tail = NULL;
            vector<T> elements = other.toVector();
            for (size_t i = 0; i < elements.size(); ++i) {
                insert(elements[i]);
            }
        }
        return *this;
    }
    
    // Clear all data
    void clearAll() {
        clear(root);
        root = head = tail = NULL;
    }
    
    // ========== SET OPERATIONS ==========
    void insert(const T& key) {
        root = insert(root, key, true);
    }
    
    void remove(const T& key) {
        // Remove from sequence (linked list)
        Node* prev = NULL;
        for (Node* curr = head; curr; prev = curr, curr = curr->next) {
            if (curr->key == key) {
                if (prev) prev->next = curr->next;
                if (curr == head) head = curr->next;
                if (curr == tail) tail = prev;
                break;
            }
        }
        root = remove(root, key);
    }
    
    bool contains(const T& key) const {
        return contains(root, key);
    }
    
    vector<T> toVector() const {
        vector<T> result;
        inorder(root, result);
        return result;
    }
    
    // Get sequence (linked list)
    vector<T> getSequence() const {
        vector<T> result;
        for (Node* curr = head; curr; curr = curr->next) {
            result.push_back(curr->key);
        }
        return result;
    }
    
    size_t size() const {
        return toVector().size();
    }
    
    bool empty() const {
        return root == NULL;
    }
    
    void printSet(const string& name) const {
        vector<T> vec = toVector();
        cout << name << " = { ";
        for (size_t i = 0; i < vec.size(); ++i) {
            cout << vec[i];
            if (i != vec.size() - 1) cout << ", ";
        }
        cout << " }, |" << name << "| = " << vec.size() << endl;
    }
    
    void printSequence(const string& name) const {
        vector<T> seq = getSequence();
        cout << name << " sequence = [ ";
        for (size_t i = 0; i < seq.size(); ++i) {
            cout << seq[i];
            if (i != seq.size() - 1) cout << ", ";
        }
        cout << " ]" << endl;
    }
    
    // ========== SEQUENCE OPERATIONS (according to Table 3.2) ==========
    
    // EXCL - exclude second sequence from the first
    // with strong exception guarantee
    AVLTree<T> excl(const AVLTree<T>& other) const {
        AVLTree<T> result;
        
        try {
            vector<T> thisSeq = this->getSequence();
            vector<T> otherSeq = other.getSequence();
            
            // Find and remove subsequence
            if (otherSeq.size() <= thisSeq.size()) {
                for (size_t i = 0; i <= thisSeq.size() - otherSeq.size(); ++i) {
                    bool found = true;
                    for (size_t j = 0; j < otherSeq.size(); ++j) {
                        if (thisSeq[i + j] != otherSeq[j]) {
                            found = false;
                            break;
                        }
                    }
                    if (found) {
                        thisSeq.erase(thisSeq.begin() + i, thisSeq.begin() + i + otherSeq.size());
                        i--; // Check again at this position
                    }
                }
            }
            
            // Build result (commit only if no exception)
            for (size_t i = 0; i < thisSeq.size(); ++i) {
                result.insert(thisSeq[i]);
            }
        } catch (...) {
            // Rollback: return empty tree
            result = AVLTree<T>();
            throw;
        }
        return result;
    }
    
    // SUBST - insert sequence at specified position p
    // with strong exception guarantee
    AVLTree<T> subst(const AVLTree<T>& other, size_t p) const {
        AVLTree<T> result;
        
        try {
            vector<T> thisSeq = this->getSequence();
            vector<T> otherSeq = other.getSequence();
            
            // Insert at position p
            if (p > thisSeq.size()) p = thisSeq.size();
            thisSeq.insert(thisSeq.begin() + p, otherSeq.begin(), otherSeq.end());
            
            // Build result
            for (size_t i = 0; i < thisSeq.size(); ++i) {
                result.insert(thisSeq[i]);
            }
        } catch (...) {
            result = AVLTree<T>();
            throw;
        }
        return result;
    }
    
    // CHANGE - replace elements starting from position p
    // with strong exception guarantee
    AVLTree<T> change(const AVLTree<T>& other, size_t p) const {
        AVLTree<T> result;
        
        try {
            vector<T> thisSeq = this->getSequence();
            vector<T> otherSeq = other.getSequence();
            
            if (p >= thisSeq.size()) {
                throw out_of_range("CHANGE: position out of range");
            }
            
            // Replace starting from position p
            for (size_t i = 0; i < otherSeq.size() && p + i < thisSeq.size(); ++i) {
                thisSeq[p + i] = otherSeq[i];
            }
            
            for (size_t i = 0; i < thisSeq.size(); ++i) {
                result.insert(thisSeq[i]);
            }
        } catch (...) {
            result = AVLTree<T>();
            throw;
        }
        return result;
    }
};

// ============================================================
// SET OPERATIONS (using STL algorithms)
// ============================================================
template<typename T>
AVLTree<T> setIntersection(const AVLTree<T>& a, const AVLTree<T>& b) {
    AVLTree<T> result;
    vector<T> aVec = a.toVector();
    vector<T> bVec = b.toVector();
    
    vector<T> intersection;
    set_intersection(aVec.begin(), aVec.end(), 
                     bVec.begin(), bVec.end(),
                     back_inserter(intersection));
    
    for (size_t i = 0; i < intersection.size(); ++i) {
        result.insert(intersection[i]);
    }
    return result;
}

template<typename T>
AVLTree<T> setDifference(const AVLTree<T>& a, const AVLTree<T>& b) {
    AVLTree<T> result;
    vector<T> aVec = a.toVector();
    vector<T> bVec = b.toVector();
    
    vector<T> difference;
    set_difference(aVec.begin(), aVec.end(),
                   bVec.begin(), bVec.end(),
                   back_inserter(difference));
    
    for (size_t i = 0; i < difference.size(); ++i) {
        result.insert(difference[i]);
    }
    return result;
}

template<typename T>
AVLTree<T> setSymmetricDifference(const AVLTree<T>& a, const AVLTree<T>& b) {
    AVLTree<T> result;
    vector<T> aVec = a.toVector();
    vector<T> bVec = b.toVector();
    
    vector<T> symDiff;
    set_symmetric_difference(aVec.begin(), aVec.end(),
                             bVec.begin(), bVec.end(),
                             back_inserter(symDiff));
    
    for (size_t i = 0; i < symDiff.size(); ++i) {
        result.insert(symDiff[i]);
    }
    return result;
}

// ============================================================
// FUNCTION TO INITIALIZE DEFAULT SETS (FROM YOUR SPECIFICATION)
// ============================================================
void initializeDefaultSets(AVLTree<int>& A, AVLTree<int>& B, 
                           AVLTree<int>& C, AVLTree<int>& D, 
                           AVLTree<int>& E) {
    // Clear all sets first
    A.clearAll();
    B.clearAll();
    C.clearAll();
    D.clearAll();
    E.clearAll();
    
    // Set A = {2, 5, 8, 12, 15, 18, 23, 31, 37, 42}
    int arrA[] = {2, 5, 8, 12, 15, 18, 23, 31, 37, 42};
    for (int x : arrA) A.insert(x);
    
    // Set B = {3, 8, 12, 18, 25, 31, 42, 48}
    int arrB[] = {3, 8, 12, 18, 25, 31, 42, 48};
    for (int x : arrB) B.insert(x);
    
    // Set C = {1, 4, 8, 11, 18, 22, 31, 37, 44, 49}
    int arrC[] = {1, 4, 8, 11, 18, 22, 31, 37, 44, 49};
    for (int x : arrC) C.insert(x);
    
    // Set D = {5, 9, 12, 18, 27, 31, 38, 42}
    int arrD[] = {5, 9, 12, 18, 27, 31, 38, 42};
    for (int x : arrD) D.insert(x);
    
    // Set E = {2, 7, 11, 15, 19, 23, 28, 33, 37, 41, 45, 50}
    int arrE[] = {2, 7, 11, 15, 19, 23, 28, 33, 37, 41, 45, 50};
    for (int x : arrE) E.insert(x);
}

// ============================================================
// USER INPUT FUNCTIONS
// ============================================================

// Function to read a set from user input
template<typename T>
AVLTree<T> readSetFromUser(const string& setName) {
    AVLTree<T> tree;
    string line;
    
    cout << "Enter elements for set " << setName << " (space-separated, press Enter when done):" << endl;
    cout << "> ";
    getline(cin, line);
    
    istringstream iss(line);
    T value;
    while (iss >> value) {
        tree.insert(value);
    }
    
    return tree;
}

// Function to generate random set
template<typename T>
AVLTree<T> generateRandomSet(const string& setName, int size, int maxValue) {
    AVLTree<T> tree;
    
    for (int i = 0; i < size; ++i) {
        T value = rand() % (maxValue + 1);
        tree.insert(value);
    }
    
    return tree;
}

// Function to display menu and get user choice
int showMainMenu() {
    int choice;
    cout << "\n========================================" << endl;
    cout << "MAIN MENU" << endl;
    cout << "========================================" << endl;
    cout << "1. Use default sets (from assignment)" << endl;
    cout << "2. Enter sets manually" << endl;
    cout << "3. Generate random sets" << endl;
    cout << "4. Modify existing sets" << endl;
    cout << "5. Evaluate expression (A & B) \\ (C & D) ^ E" << endl;
    cout << "6. Demonstrate EXCL, SUBST, CHANGE operations" << endl;
    cout << "7. Display all current sets" << endl;
    cout << "0. Exit" << endl;
    cout << "========================================" << endl;
    cout << "Choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// Function to modify a specific set
template<typename T>
void modifySet(AVLTree<T>& set, const string& setName) {
    cout << "\nModifying set " << setName << endl;
    cout << "Current set: ";
    set.printSet(setName);
    
    int action;
    cout << "1. Add element" << endl;
    cout << "2. Remove element" << endl;
    cout << "3. Replace entire set" << endl;
    cout << "Choice: ";
    cin >> action;
    cin.ignore();
    
    if (action == 1) {
        T value;
        cout << "Enter element to add: ";
        cin >> value;
        cin.ignore();
        set.insert(value);
        cout << "Element " << value << " added." << endl;
    } else if (action == 2) {
        T value;
        cout << "Enter element to remove: ";
        cin >> value;
        cin.ignore();
        set.remove(value);
        cout << "Element " << value << " removed." << endl;
    } else if (action == 3) {
        set = readSetFromUser<T>(setName);
    }
    
    cout << "Set " << setName << " after modification: ";
    set.printSet(setName);
}

// ============================================================
// MAIN FUNCTION
// ============================================================
int main() {
    srand(time(NULL));
    
    cout << "========================================" << endl;
    cout << "LABORATORY WORK" << endl;
    cout << "Topic: Sets and Sequences" << endl;
    cout << "Variant: (A & B) \\ (C & D) ^ E" << endl;
    cout << "Container: AVL Tree (BST with height)" << endl;
    cout << "========================================\n" << endl;
    
    // Initialize empty sets
    AVLTree<int> A, B, C, D, E;
    
    bool setsInitialized = false;
    int choice;
    
    do {
        choice = showMainMenu();
        
        switch (choice) {
            case 1: {
                // Use default sets from assignment
                cout << "\nUsing default sets from assignment...\n" << endl;
                
                initializeDefaultSets(A, B, C, D, E);
                
                setsInitialized = true;
                
                cout << "Default sets loaded:\n" << endl;
                A.printSet("A");
                A.printSequence("A");
                B.printSet("B");
                B.printSequence("B");
                C.printSet("C");
                C.printSequence("C");
                D.printSet("D");
                D.printSequence("D");
                E.printSet("E");
                E.printSequence("E");
                break;
            }
            
            case 2: {
                // Manual input
                cout << "\n=== MANUAL SET INPUT ===\n" << endl;
                
                cout << "Enter set A:\n";
                A = readSetFromUser<int>("A");
                cout << "Enter set B:\n";
                B = readSetFromUser<int>("B");
                cout << "Enter set C:\n";
                C = readSetFromUser<int>("C");
                cout << "Enter set D:\n";
                D = readSetFromUser<int>("D");
                cout << "Enter set E:\n";
                E = readSetFromUser<int>("E");
                
                setsInitialized = true;
                
                cout << "\nSets entered successfully:\n" << endl;
                A.printSet("A");
                A.printSequence("A");
                B.printSet("B");
                B.printSequence("B");
                C.printSet("C");
                C.printSequence("C");
                D.printSet("D");
                D.printSequence("D");
                E.printSet("E");
                E.printSequence("E");
                break;
            }
            
            case 3: {
                // Generate random sets
                int size, maxVal;
                
                cout << "\n=== RANDOM SET GENERATION ===\n" << endl;
                cout << "Enter maximum value (0-N): ";
                cin >> maxVal;
                cin.ignore();
                
                cout << "Enter size for set A: ";
                cin >> size;
                cin.ignore();
                A = generateRandomSet<int>("A", size, maxVal);
                
                cout << "Enter size for set B: ";
                cin >> size;
                cin.ignore();
                B = generateRandomSet<int>("B", size, maxVal);
                
                cout << "Enter size for set C: ";
                cin >> size;
                cin.ignore();
                C = generateRandomSet<int>("C", size, maxVal);
                
                cout << "Enter size for set D: ";
                cin >> size;
                cin.ignore();
                D = generateRandomSet<int>("D", size, maxVal);
                
                cout << "Enter size for set E: ";
                cin >> size;
                cin.ignore();
                E = generateRandomSet<int>("E", size, maxVal);
                
                setsInitialized = true;
                
                cout << "\nRandom sets generated:\n" << endl;
                A.printSet("A");
                A.printSequence("A");
                B.printSet("B");
                B.printSequence("B");
                C.printSet("C");
                C.printSequence("C");
                D.printSet("D");
                D.printSequence("D");
                E.printSet("E");
                E.printSequence("E");
                break;
            }
            
            case 4: {
                // Modify existing sets
                if (!setsInitialized) {
                    cout << "\nNo sets initialized. Please initialize sets first (options 1-3).\n" << endl;
                    break;
                }
                
                char setChoice;
                cout << "\nWhich set to modify (A, B, C, D, E): ";
                cin >> setChoice;
                cin.ignore();
                
                switch (toupper(setChoice)) {
                    case 'A': modifySet(A, "A"); break;
                    case 'B': modifySet(B, "B"); break;
                    case 'C': modifySet(C, "C"); break;
                    case 'D': modifySet(D, "D"); break;
                    case 'E': modifySet(E, "E"); break;
                    default: cout << "Invalid set name!" << endl;
                }
                break;
            }
            
            case 5: {
                // Evaluate expression
                if (!setsInitialized) {
                    cout << "\nNo sets initialized. Please initialize sets first (options 1-3).\n" << endl;
                    break;
                }
                
                cout << "\n========================================" << endl;
                cout << "EVALUATING EXPRESSION: F = (A & B) \\ (C & D) ^ E" << endl;
                cout << "========================================\n" << endl;
                
                // Step 1: A & B
                cout << "Step 1: A & B (intersection)" << endl;
                AVLTree<int> step1 = setIntersection(A, B);
                step1.printSet("Step1");
                step1.printSequence("Step1");
                cout << "Cardinality = " << step1.size() << "\n" << endl;
                
                // Step 2: C & D
                cout << "Step 2: C & D (intersection)" << endl;
                AVLTree<int> step2 = setIntersection(C, D);
                step2.printSet("Step2");
                step2.printSequence("Step2");
                cout << "Cardinality = " << step2.size() << "\n" << endl;
                
                // Step 3: (A & B) \ (C & D)
                cout << "Step 3: (A & B) \\ (C & D) (difference)" << endl;
                AVLTree<int> step3 = setDifference(step1, step2);
                step3.printSet("Step3");
                step3.printSequence("Step3");
                cout << "Cardinality = " << step3.size() << "\n" << endl;
                
                // Step 4: ((A & B) \ (C & D)) ^ E
                cout << "Step 4: ((A & B) \\ (C & D)) ^ E (symmetric difference)" << endl;
                AVLTree<int> result = setSymmetricDifference(step3, E);
                result.printSet("Result F");
                result.printSequence("Result F");
                cout << "Cardinality = " << result.size() << "\n" << endl;
                break;
            }
            
            case 6: {
                // Demonstrate EXCL, SUBST, CHANGE
                if (!setsInitialized) {
                    cout << "\nNo sets initialized. Please initialize sets first (options 1-3).\n" << endl;
                    break;
                }
                
                cout << "\n========================================" << endl;
                cout << "DEMONSTRATION OF SEQUENCE OPERATIONS" << endl;
                cout << "EXCL, SUBST, CHANGE (according to Table 3.2)" << endl;
                cout << "========================================\n" << endl;
                
                // Use sets X and Y from A and B for demonstration
                AVLTree<int> X = A;
                AVLTree<int> Y = B;
                
                cout << "Using sets A and B for demonstration:" << endl;
                X.printSequence("X (from A)");
                Y.printSequence("Y (from B)");
                
                // 1. EXCL
                cout << "\n1. EXCL (exclude Y from X):" << endl;
                try {
                    AVLTree<int> exclResult = X.excl(Y);
                    exclResult.printSequence("X.EXCL(Y)");
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                
                // 2. SUBST
                cout << "\n2. SUBST (insert Y into X at position 3):" << endl;
                try {
                    AVLTree<int> substResult = X.subst(Y, 3);
                    substResult.printSequence("X.SUBST(Y, 3)");
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                
                // 3. CHANGE
                cout << "\n3. CHANGE (replace in X with Y starting from position 2):" << endl;
                try {
                    AVLTree<int> changeResult = X.change(Y, 2);
                    changeResult.printSequence("X.CHANGE(Y, 2)");
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                break;
            }
            
            case 7: {
                // Display all current sets
                if (!setsInitialized) {
                    cout << "\nNo sets initialized. Please initialize sets first (options 1-3).\n" << endl;
                    break;
                }
                
                cout << "\n--- CURRENT SETS ---" << endl;
                A.printSet("A");
                A.printSequence("A");
                B.printSet("B");
                B.printSequence("B");
                C.printSet("C");
                C.printSequence("C");
                D.printSet("D");
                D.printSequence("D");
                E.printSet("E");
                E.printSequence("E");
                cout << "--------------------" << endl;
                break;
            }
            
            case 0: {
                cout << "\nExiting program. Goodbye!" << endl;
                break;
            }
            
            default: {
                cout << "\nInvalid choice! Please try again." << endl;
                break;
            }
        }
        
    } while (choice != 0);
    
    return 0;
}
