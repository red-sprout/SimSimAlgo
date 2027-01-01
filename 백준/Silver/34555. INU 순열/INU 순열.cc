#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pil = pair<int, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int main() {
    FASTIO;
    int n;
    cin >> n;
    vector<int> a(n);
    int num = n;
    bool plus = false;
    a[n - 1] = num;
    for (int i = n - 2; i >= 0; --i) {
        num = num + (plus ? i + 1 : -i - 1);
        a[i] = num;
        plus = !plus;
    }
    for (auto &i : a) cout << i << " ";
    cout << endl;
    return 0;
}
