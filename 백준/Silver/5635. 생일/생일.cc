#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using tiiis = tuple<int, int, int, string>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int main() {
    FASTIO;
    int n;
    cin >> n;
    vector<tiiis> v;
    v.reserve(n);
    for (int i = 0; i < n; ++i) {
        string name;
        int dd, mm, yyyy;
        cin >> name >> dd >> mm >> yyyy;
        v.emplace_back(yyyy, mm, dd, name);
    }
    sort(v.begin(), v.end());
    cout << get<3>(v[n - 1]) << endl;
    cout << get<3>(v[0]) << endl;
    return 0;
}