#include <bits/stdc++.h>
using namespace std;

template <typename T>
void printArray(const vector<T>& arr) {
    for (const T& x : arr) {
        cout << x << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> intArray(n);
    for (int i = 0; i < n; i++) cin >> intArray[i];

    int m;
    cin >> m;
    vector<string> stringArray(m);
    for (int i = 0; i < m; i++) cin >> stringArray[i];

    printArray(intArray);
    printArray(stringArray);

    return 0;
}
