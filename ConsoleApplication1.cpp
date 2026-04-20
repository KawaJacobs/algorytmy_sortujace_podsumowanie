#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
using namespace std;
using namespace chrono;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx])
                min_idx = j;
        }
        swap(arr[i], arr[min_idx]);
    }
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void bucketSort(vector<int>& arr) {
    int count[10] = { 0 };

    for (int x : arr)
        count[x]++;

    int index = 0;
    for (int i = 1; i <= 9; i++) {
        while (count[i]--) {
            arr[index++] = i;
        }
    }
}

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int val) {
    if (!root) return new Node(val);
    if (val < root->val)
        root->left = insert(root->left, val);
    else
        root->right = insert(root->right, val);
    return root;
}

void inorder(Node* root, vector<int>& result) {
    if (!root) return;
    inorder(root->left, result);
    result.push_back(root->val);
    inorder(root->right, result);
}

int main() {
    const int N = 100000;

    vector<int> base(N);
    for (int i = 0; i < N; i++) {
        base[i] = rand() % 9 + 1;
    }

    vector<int> arr;

    arr = base;
    auto start = high_resolution_clock::now();
    bubbleSort(arr);
    auto end = high_resolution_clock::now();
    cout << "Bubble Sort: "
        << duration_cast<milliseconds>(end - start).count()
        << " ms\n";

    arr = base;
    start = high_resolution_clock::now();
    selectionSort(arr);
    end = high_resolution_clock::now();
    cout << "Selection Sort: "
        << duration_cast<milliseconds>(end - start).count()
        << " ms\n";

    arr = base;
    start = high_resolution_clock::now();
    quickSort(arr, 0, arr.size() - 1);
    end = high_resolution_clock::now();
    cout << "Quick Sort: "
        << duration_cast<milliseconds>(end - start).count()
        << " ms\n";

    arr = base;
    start = high_resolution_clock::now();
    sort(arr.begin(), arr.end());
    end = high_resolution_clock::now();
    cout << "std::sort: "
        << duration_cast<milliseconds>(end - start).count()
        << " ms\n";

    arr = base;
    start = high_resolution_clock::now();
    bucketSort(arr);
    end = high_resolution_clock::now();
    cout << "Bucket Sort: "
        << duration_cast<milliseconds>(end - start).count()
        << " ms\n";
    
    arr = base;
    start = high_resolution_clock::now();
    Node* root = nullptr;
    for (int x : arr)
        root = insert(root, x);

    vector<int> result;
    inorder(root, result);
    end = high_resolution_clock::now();

    cout << "BST Sort: "
        << duration_cast<milliseconds>(end - start).count()
        << " ms\n";

    return 0;
}