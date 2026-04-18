#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <unordered_set>
#include <cctype>
using namespace std;

// ЧАСТЬ 1
// 1.1а: O(n), 
// 1.1б: O(n²), 
// 1.1в: O(log n)
// 1.2: O(1) < O(log n) < O(n) < O(n log n) < O(n²) < O(2^n)

// ЧАСТЬ 2: МАССИВЫ И СТРОКИ
// Задача 2.1
bool hasDuplicates(const vector<int>& arr) {
    unordered_set<int> seen;
    for (int x : arr) {
        if (seen.count(x)) return true;
        seen.insert(x);
    }
    return false;
}

// Задача 2.2
pair<int,int> twoSum(const vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left < right) {
        int sum = arr[left] + arr[right];
        if (sum == target) return {left, right};
        else if (sum < target) left++;
        else right--;
    }
    return {-1, -1};
}

// Задача 2.3
bool isPalindrome(const string& s) {
    int left = 0, right = s.size() - 1;
    while (left < right) {
        while (left < right && !isalnum(s[left]))  left++;
        while (left < right && !isalnum(s[right])) right--;
        if (tolower(s[left]) != tolower(s[right])) return false;
        left++;
        right--;
    }
    return true;
}

// ЧАСТЬ 3: СОРТИРОВКИ
// Задача 3.1
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// Задача 3.2
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
        else                  temp.push_back(arr[j++]);
    }
    while (i <= mid)  temp.push_back(arr[i++]);
    while (j <= right) temp.push_back(arr[j++]);
    for (int k = 0; k < (int)temp.size(); k++)
        arr[left + k] = temp[k];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// ЧАСТЬ 4: СВЯЗАННЫЕ СПИСКИ
struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

// Задача 4.1
Node* reverseList(Node* head) {
    Node* prev    = nullptr;
    Node* current = head;
    while (current != nullptr) {
        Node* next    = current->next;
        current->next = prev;
        prev          = current;
        current       = next;
    }
    return prev; 
}

Node* makeList(const vector<int>& vals) {
    Node* dummy = new Node(0);
    Node* cur   = dummy;
    for (int v : vals) { cur->next = new Node(v); cur = cur->next; }
    return dummy->next;
}

void printList(Node* head) {
    while (head) { cout << head->val; if (head->next) cout << " -> "; head = head->next; }
    cout << " -> NULL\n";
}

// ЧАСТЬ 5: СТЕК
// Задача 5.1
bool isValid(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if (c == ')' && top != '(') return false;
            if (c == ']' && top != '[') return false;
            if (c == '}' && top != '{') return false;
        }
    }
    return st.empty();
}

// ЧАСТЬ 6: РЕКУРСИЯ
// Задача 6.1
int sumOfDigits(int n) {
    if (n == 0) return 0;
    return (n % 10) + sumOfDigits(n / 10);
}

// Задача 6.2
int fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

//демонстрация всех задач
int main() {
    cout << "=== Часть 2: Массивы и строки ===\n";

    // 2.1
    vector<int> a1 = {1, 2, 3, 4, 2};
    vector<int> a2 = {1, 2, 3, 4, 5};
    cout << "2.1 Дубликаты в {1,2,3,4,2}: " << (hasDuplicates(a1) ? "true" : "false") << "\n";
    cout << "2.1 Дубликаты в {1,2,3,4,5}: " << (hasDuplicates(a2) ? "true" : "false") << "\n";

    // 2.2
    vector<int> sorted = {1, 3, 5, 7, 9, 11};
    auto [i, j] = twoSum(sorted, 12);
    cout << "2.2 target=12: индексы " << i << " и " << j
         << " (числа " << sorted[i] << " и " << sorted[j] << ")\n";

    // 2.3
    cout << "2.3 'A man a plan a canal Panama': " << (isPalindrome("A man a plan a canal Panama") ? "true" : "false") << "\n";
    cout << "2.3 'race a car': " << (isPalindrome("race a car") ? "true" : "false") << "\n";

    cout << "\n=== Часть 3: Сортировки ===\n";

    // 3.1
    vector<int> b1 = {5, 1, 4, 2, 8};
    bubbleSort(b1);
    cout << "3.1 Bubble Sort: ";
    for (int x : b1) cout << x << " "; cout << "\n";

    // 3.2
    vector<int> b2 = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(b2, 0, b2.size() - 1);
    cout << "3.2 Merge Sort:  ";
    for (int x : b2) cout << x << " "; cout << "\n";

    cout << "\n=== Часть 4: Связанный список ===\n";
    Node* list = makeList({1, 2, 3, 4, 5});
    cout << "4.1 До реверса:  "; printList(list);
    list = reverseList(list);
    cout << "4.1 После:       "; printList(list);

    cout << "\n=== Часть 5: Стек ===\n";
    cout << "5.1 \"()\":     " << (isValid("()") ? "true" : "false") << "\n";
    cout << "5.1 \"()[]{}\": " << (isValid("()[]{}") ? "true" : "false") << "\n";
    cout << "5.1 \"(]\":     " << (isValid("(]") ? "true" : "false") << "\n";

    cout << "\n=== Часть 6: Рекурсия ===\n";
    cout << "6.1 sumOfDigits(1234) = " << sumOfDigits(1234) << "\n";
    cout << "6.2 fibonacci(10)     = " << fibonacci(10) << "\n";

    return 0;
}