#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#ifdef _WIN32
#include <windows.h> 
#else
#include <unistd.h>  
#endif
using namespace std;

void sleep_ms(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


void printArray(const vector<int>& arr) {
    clear_screen();
    int maxVal = *max_element(arr.begin(), arr.end());

    for (int val : arr) {
        int height = (50 * val) / maxVal;
        for (int i = 0; i < height; i++) cout << "#";
        cout << " (" << val << ")" << endl;
    }
    sleep_ms(100); 
}


vector<int> generateRandomList(int n, int minVal, int maxVal) {
    vector<int> arr;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(minVal, maxVal);
    for (int i = 0; i < n; i++) arr.push_back(dist(gen));
    return arr;
}

// Bubble Sort
void bubbleSort(vector<int>& arr, bool asc) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((asc && arr[j] > arr[j + 1]) || (!asc && arr[j] < arr[j + 1]))
                swap(arr[j], arr[j + 1]);
            printArray(arr);
        }
    }
}

// Insertion Sort
void insertionSort(vector<int>& arr, bool asc) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && ((asc && arr[j] > key) || (!asc && arr[j] < key))) {
            arr[j + 1] = arr[j];
            j--;
            printArray(arr);
        }
        arr[j + 1] = key;
        printArray(arr);
    }
}

// Selection Sort
void selectionSort(vector<int>& arr, bool asc) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < n; j++) {
            if ((asc && arr[j] < arr[idx]) || (!asc && arr[j] > arr[idx]))
                idx = j;
        }
        swap(arr[i], arr[idx]);
        printArray(arr);
    }
}

// Merge function for Merge Sort
void merge(vector<int>& arr, int l, int m, int r, bool asc) {
    int n1 = m - l + 1, n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if ((asc && L[i] <= R[j]) || (!asc && L[i] >= R[j])) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
        printArray(arr);
    }
    while (i < n1) { arr[k++] = L[i++]; printArray(arr); }
    while (j < n2) { arr[k++] = R[j++]; printArray(arr); }
}

// Merge Sort
void mergeSort(vector<int>& arr, int l, int r, bool asc) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m, asc);
        mergeSort(arr, m + 1, r, asc);
        merge(arr, l, m, r, asc);
    }
}

// Partition for Quick Sort
int partition(vector<int>& arr, int low, int high, bool asc) {
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++) {
        if ((asc && arr[j] <= pivot) || (!asc && arr[j] >= pivot)) {
            swap(arr[++i], arr[j]);
            printArray(arr);
        }
    }
    swap(arr[i + 1], arr[high]);
    printArray(arr);
    return i + 1;
}

// Quick Sort
void quickSort(vector<int>& arr, int low, int high, bool asc) {
    if (low < high) {
        int pi = partition(arr, low, high, asc);
        quickSort(arr, low, pi - 1, asc);
        quickSort(arr, pi + 1, high, asc);
    }
}

int main() {
    int n = 20, minVal = 1, maxVal = 100;
    bool ascending = true;
    vector<int> arr = generateRandomList(n, minVal, maxVal);

    while (true) {
        clear_screen();
        cout << "==== Sorting Visualizer ====\n";
        cout << "1. Bubble Sort\n";
        cout << "2. Insertion Sort\n";
        cout << "3. Selection Sort\n";
        cout << "4. Merge Sort\n";
        cout << "5. Quick Sort\n";
        cout << "6. Toggle Order (Current: " << (ascending ? "Ascending" : "Descending") << ")\n";
        cout << "7. Generate New List\n";
        cout << "8. Exit\n";
        cout << "===========================\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        if (choice == 8) break;
        else if (choice == 6) ascending = !ascending;
        else if (choice == 7) arr = generateRandomList(n, minVal, maxVal);
        else if (choice >= 1 && choice <= 5) {
            vector<int> temp = arr; 
            if (choice == 1) bubbleSort(temp, ascending);
            else if (choice == 2) insertionSort(temp, ascending);
            else if (choice == 3) selectionSort(temp, ascending);
            else if (choice == 4) mergeSort(temp, 0, temp.size() - 1, ascending);
            else if (choice == 5) quickSort(temp, 0, temp.size() - 1, ascending);
            cout << "\nSorting Complete! Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
    return 0;
}
