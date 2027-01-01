#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int main() {
    FASTIO;
    while (true) {
        int a, b, c;
        cin >> a >> b >> c;
        if (a == 0 && b == 0 && c == 0) break;
        if (a < b + c && b < a + c && c < a + b) {
            if (a == b && b == c && c == a) cout << "Equilateral" << endl;
            else if (a == b || b == c || c == a) cout << "Isosceles" << endl;
            else cout << "Scalene" << endl;
        } else {
            cout << "Invalid" << endl;
        }
    }
    return 0;
}