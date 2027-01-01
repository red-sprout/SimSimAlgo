#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int main() {
    FASTIO;
    int n, c[200'001];
    deque<int> stk;
    cin >> n;
    for (int i = 1; i < n; ++i) {
        cin >> c[i];
    }
    cout << 1 << " ";
    for (int i = 2; i < n; ++i) {
        int d = c[i] - c[i - 1];
        switch (d) {
            case 2:
                stk.emplace_back(i);
                break;
            case -2:
                cout << i << " " << stk.back() << " ";
                stk.pop_back();
                break;
            default:
                cout << i << " ";
        }
    }
    cout << n << '\n';
    return 0;
}