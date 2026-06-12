#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>

using namespace std;

class BST {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;

        Node(int value)
            : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insert(Node* node, int value) {
        if (node == nullptr)
            return new Node(value);

        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);

        return node;
    }

    int height(Node* node) const {
        if (node == nullptr)
            return 0;

        return 1 + max(height(node->left), height(node->right));
    }

    void clear(Node* node) {
        if (node == nullptr)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

    Node* sortedArrayToBST(const vector<int>& arr, int left, int right) {
        if (left > right)
            return nullptr;

        int mid = left + (right - left) / 2;

        Node* node = new Node(arr[mid]);

        node->left = sortedArrayToBST(arr, left, mid - 1);
        node->right = sortedArrayToBST(arr, mid + 1, right);

        return node;
    }

public:
    BST() : root(nullptr) {}

    ~BST() {
        clear();
    }

    void insert(int value) {
        root = insert(root, value);
    }

    int height() const {
        return height(root);
    }

    void clear() {
        clear(root);
        root = nullptr;
    }

    void buildBalanced(const vector<int>& sortedValues) {
        clear();
        root = sortedArrayToBST(sortedValues, 0,
                                static_cast<int>(sortedValues.size()) - 1);
    }

    int searchComparisons(int value) const {
        Node* current = root;
        int comparisons = 0;

        while (current != nullptr) {
            comparisons++;

            if (value == current->data)
                return comparisons;

            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        return comparisons;
    }
};

struct Result {
    string strategy;
    int height;
    double avgComparisons;
};

Result testSortedInsertion(
    int n,
    const vector<int>& searchValues)
{
    BST tree;

    for (int i = 1; i <= n; i++)
        tree.insert(i);

    long long totalComparisons = 0;

    for (int value : searchValues)
        totalComparisons += tree.searchComparisons(value);

    Result r;
    r.strategy = "Sorted Insert";
    r.height = tree.height();
    r.avgComparisons =
        static_cast<double>(totalComparisons) / searchValues.size();

    return r;
}

Result testRandomInsertion(
    int n,
    const vector<int>& searchValues)
{
    BST tree;

    vector<int> values;

    for (int i = 1; i <= n; i++)
        values.push_back(i);

    random_device rd;
    mt19937 gen(rd());

    shuffle(values.begin(), values.end(), gen);

    for (int value : values)
        tree.insert(value);

    long long totalComparisons = 0;

    for (int value : searchValues)
        totalComparisons += tree.searchComparisons(value);

    Result r;
    r.strategy = "Random Insert";
    r.height = tree.height();
    r.avgComparisons =
        static_cast<double>(totalComparisons) / searchValues.size();

    return r;
}

Result testBalancedBST(
    int n,
    const vector<int>& searchValues)
{
    BST tree;

    vector<int> values;

    for (int i = 1; i <= n; i++)
        values.push_back(i);

    tree.buildBalanced(values);

    long long totalComparisons = 0;

    for (int value : searchValues)
        totalComparisons += tree.searchComparisons(value);

    Result r;
    r.strategy = "Balanced BST";
    r.height = tree.height();
    r.avgComparisons =
        static_cast<double>(totalComparisons) / searchValues.size();

    return r;
}

void runExperiment(int n)
{
    cout << "\n====================================================\n";
    cout << "N = " << n << endl;
    cout << "====================================================\n";

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> dist(1, n);

    vector<int> searchValues;

    for (int i = 0; i < 100; i++)
        searchValues.push_back(dist(gen));

    Result sortedResult =
        testSortedInsertion(n, searchValues);

    Result randomResult =
        testRandomInsertion(n, searchValues);

    Result balancedResult =
        testBalancedBST(n, searchValues);

    cout << left
         << setw(20) << "Strategy"
         << setw(15) << "Height"
         << setw(25) << "Avg Comparisons"
         << endl;

    cout << string(60, '-') << endl;

    cout << setw(20) << sortedResult.strategy
         << setw(15) << sortedResult.height
         << setw(25) << fixed << setprecision(2)
         << sortedResult.avgComparisons
         << endl;

    cout << setw(20) << randomResult.strategy
         << setw(15) << randomResult.height
         << setw(25) << fixed << setprecision(2)
         << randomResult.avgComparisons
         << endl;

    cout << setw(20) << balancedResult.strategy
         << setw(15) << balancedResult.height
         << setw(25) << fixed << setprecision(2)
         << balancedResult.avgComparisons
         << endl;
}

int main()
{
    vector<int> testSizes =
    {
        1000,
        5000,
        10000,
        50000
    };

    cout << "BST BALANCE WITNESS\n";

    for (int n : testSizes)
        runExperiment(n);

    cout << "\nEXPLANATION\n";
    cout << "----------\n";
    cout << "Sorted insertion creates a degenerate BST that "
         << "resembles a linked list.\n";

    cout << "Its height grows close to N, causing search "
         << "operations to become O(N).\n";

    cout << "Random insertion usually produces a much shorter "
         << "tree with performance closer to O(log N).\n";

    cout << "A balanced BST guarantees logarithmic height, "
         << "which keeps searches efficient even as the "
         << "number of nodes becomes very large.\n";

    return 0;
}